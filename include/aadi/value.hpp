#pragma once
#include "check.hpp"
#include "files.hpp"
#include <nlohmann/json.hpp>
namespace aadi {
using I = int64_t;
struct Value;
using List = vector<Value>;
struct Storage;
using Array = shared_ptr<Storage>;
using Json = nlohmann::json;
using JsonPtr = shared_ptr<const Json>;
struct Value : variant<monostate, I, double, bool, string, Array, JsonPtr> {
  using variant::variant;
};
struct Storage : List {
  string tag;
  map<string, size_t> keys;
  explicit Storage(List values) : List(std::move(values)) {}
};
string dispatch(const string &name, const List &args) {
  if (name.starts_with("!"))
    return "@" + name.substr(1);
  if (!name.starts_with("@"))
    return name;
  auto obj = get<Array>(args.at(0));
  return "@" + obj->tag + name.substr(name.find('.'));
}
I integer(const Value &v) { return get<I>(v); }
double number(const Value &v) {
  return v.index() == 1 ? integer(v) : get<double>(v);
}
bool truth(const Value &v) { return get<bool>(v); }
string str(const Value &v, int depth = 0) {
  require(depth <= 256, "array nesting limit");
  switch (v.index()) {
  case 1:
    return to_string(integer(v));
  case 2: {
    ostringstream out;
    out << setprecision(15) << number(v);
    return out.str();
  }
  case 3:
    return truth(v) ? "true" : "false";
  case 4:
    return get<string>(v);
  case 6:
    return get<JsonPtr>(v)->dump();
  case 5: {
    auto obj = get<Array>(v);
    if (obj->tag == "$dict") {
      string out = "{";
      for (auto &[key, i] : obj->keys) {
        if (out.size() > 1)
          out += ", ";
        out += key + ": " + str(obj->at(i), depth + 1);
        require(out.size() <= 16777216, "output limit");
      }
      return out + "}";
    }
    if (!obj->tag.empty())
      return "<" + obj->tag + ">";
    string s = "[";
    for (auto &x : *get<Array>(v)) {
      if (s.size() > 1)
        s += ", ";
      s += str(x, depth + 1);
      require(s.size() <= 16777216, "output limit");
    }
    return s + "]";
  }
  default:
    return "void";
  }
}
struct Heap {
  Files files;
  // At runtime teardown the registry may still own self-referential objects.
  void release() {
    for (auto &obj : objects)
      obj->clear();
    objects.clear();
  }
  ~Heap() { release(); }
  Heap() = default;
  Heap(Heap &&) = default;
  Heap &operator=(Heap &&other) {
    release();
    objects = std::move(other.objects);
    reclaimed = other.reclaimed;
    collections = other.collections;
    limit = other.limit;
    threshold = other.threshold;
    return *this;
  }
  vector<Array> objects;
  size_t reclaimed = 0, collections = 0, limit = 64 << 20, threshold = 64;
  void collect() {
    // Count incoming heap edges. Additional owners are live roots in frames or
    // temporaries.
    unordered_map<List *, long> incoming;
    for (auto &a : objects)
      for (auto &x : *a)
        if (x.index() == 5)
          incoming[get<Array>(x).get()]++;
    unordered_set<List *> live;
    vector<List *> work;
    for (auto &a : objects)
      if (a.use_count() > 1 + incoming[a.get()])
        work.push_back(a.get());
    while (!work.empty()) {
      auto p = work.back();
      work.pop_back();
      if (!live.insert(p).second)
        continue;
      for (auto &x : *p)
        if (x.index() == 5)
          work.push_back(get<Array>(x).get());
    }
    for (auto &a : objects)
      if (!live.contains(a.get()))
        a->clear();
    reclaimed +=
        erase_if(objects, [&](auto &a) { return !live.contains(a.get()); });
    collections++;
    threshold = 64 + objects.size() * 2;
  }
  size_t bytesUsed(size_t extra = 0) const {
    size_t bytes = extra;
    for (auto &a : objects)
      bytes += sizeof(Storage) + a->size() * sizeof(Value);
    return bytes;
  }
  void budget(size_t extra) {
    if (bytesUsed(extra) > limit)
      collect();
    require(bytesUsed(extra) <= limit, "array memory limit");
  }
  Value alloc(List a) {
    if (objects.size() >= threshold)
      collect();
    budget(sizeof(Storage) + a.size() * sizeof(Value));
    objects.push_back(make_shared<Storage>(std::move(a)));
    return objects.back();
  }
};
Value literal(string s) {
  if (s == "true" || s == "false")
    return s == "true";
  if (s.at(0) == '"') {
    string r;
    for (size_t i = 1; i + 1 < s.size(); i++) {
      char c = s[i];
      if (c == '\\') {
        c = s.at(++i);
        if (c == 'n')
          c = '\n';
        else if (c == 't')
          c = '\t';
        else if (c == 'r')
          c = '\r';
        else
          require(c == '"' || c == '\\', "bad escape");
      }
      r += c;
    }
    return r;
  }
  if (s.find('.') != string::npos)
    return stod(s);
  return I(stoll(s));
}
Value binary(string s, const Value &a, const Value &b) {
  require(a.index() == b.index());
  if (a.index() == 6 && (s == "==" || s == "!="))
    return (*get<JsonPtr>(a) == *get<JsonPtr>(b)) == (s == "==");
  if (s == "==")
    return a == b;
  if (s == "!=")
    return a != b;
  if (s == "<")
    return a < b;
  if (s == ">")
    return a > b;
  if (s == "<=")
    return a <= b;
  if (s == ">=")
    return a >= b;
  if (s == "+" && a.index() == 4) {
    require(get<string>(a).size() + get<string>(b).size() <= 16777216,
            "string size limit");
    return str(a) + str(b);
  }
  if (a.index() == 2) {
    double x = number(a), y = number(b);
    if (s == "+")
      return x + y;
    if (s == "-")
      return x - y;
    if (s == "*")
      return x * y;
    require(y != 0, "division by zero");
    return x / y;
  }
  I x = integer(a), y = integer(b), z = 0;
  bool overflow = false;
  if (s == "+")
    overflow = __builtin_add_overflow(x, y, &z);
  else if (s == "-")
    overflow = __builtin_sub_overflow(x, y, &z);
  else if (s == "*")
    overflow = __builtin_mul_overflow(x, y, &z);
  else if (s == "/" || s == "%") {
    require(y != 0, "division by zero");
    require(x != INT64_MIN || y != -1, "overflow");
    return s == "/" ? x / y : x % y;
  } else if (s == "&")
    return x & y;
  else if (s == "|")
    return x | y;
  else if (s == "^")
    return x ^ y;
  else {
    require(y >= 0 && y < 64, "invalid shift");
    return s == "<<" ? x << y : x >> y;
  }
  require(!overflow, "integer overflow");
  return z;
}
Value unary(string s, Value x) {
  if (s == "!")
    return !truth(x);
  if (s == "~")
    return ~integer(x);
  if (x.index() == 2)
    return -number(x);
  return binary("-", I(0), x);
}
size_t indexOf(Value i, size_t len) {
  auto j = integer(i);
  require(j >= 0 && size_t(j) < len, "index out of bounds");
  return j;
}
Value &target(Heap &h, Array a, Value index) {
  if (a->tag != "$dict")
    return a->at(indexOf(index, a->size()));
  auto key = get<string>(index);
  if (!a->keys.contains(key)) {
    h.budget(sizeof(Value));
    a->keys.emplace(key, a->size());
    a->emplace_back();
  }
  return a->at(a->keys.at(key));
}
Value at(Value x, Value i, bool writing = false) {
  if (x.index() == 4) {
    auto &s = get<string>(x);
    return string(1, s[indexOf(i, s.size())]);
  }
  auto a = get<Array>(x);
  if (a->tag == "$dict") {
    auto key = get<string>(i);
    if (!a->keys.contains(key)) {
      if (writing)
        return {};
      fail("missing key " + key);
    }
    return a->at(a->keys.at(key));
  }
  Value result = a->at(indexOf(i, a->size()));
  require(writing || result.index() != 0, "uninitialized field");
  return result;
}
Json encodeJson(const Value &v, size_t &remaining, int depth = 0) {
  if (depth > 64 || !remaining--)
    throw Raised("JSON nesting or size limit");
  switch (v.index()) {
  case 1:
    return integer(v);
  case 2:
    if (!isfinite(number(v)))
      throw Raised("nonfinite JSON number");
    return number(v);
  case 3:
    return truth(v);
  case 4:
    return get<string>(v);
  case 6:
    return *get<JsonPtr>(v);
  case 5: {
    auto obj = get<Array>(v);
    if (obj->tag == "$dict") {
      auto data = Json::object();
      for (auto &[key, i] : obj->keys)
        data[key] = encodeJson(obj->at(i), remaining, depth + 1);
      return data;
    }
    if (!obj->tag.empty())
      throw Raised("convert class instances to dictionaries first");
    auto data = Json::array();
    for (auto &x : *obj)
      data.push_back(encodeJson(x, remaining, depth + 1));
    return data;
  }
  default:
    throw Raised("invalid JSON value");
  }
}
Value jsonNative(const string &f, const List &a) {
  try {
    if (f == "jsonParse") {
      const auto &text = get<string>(a.at(0));
      if (text.size() > 8 * 1024 * 1024)
        throw Raised("JSON size limit");
      return JsonPtr(make_shared<Json>(
          Json::parse(text, [](int depth, Json::parse_event_t, Json &) {
            if (depth > 64)
              throw Raised("JSON nesting limit");
            return true;
          })));
    }
    if (f == "jsonStringify") {
      size_t remaining = 1000000;
      return encodeJson(a.at(0), remaining).dump();
    }
    auto owner = get<JsonPtr>(a.at(0));
    const auto &j = *owner;
    if (f == "jsonGet") {
      auto &key = a.at(1);
      const auto &child = key.index() == 1 ? j.at(size_t(integer(key)))
                                           : j.at(get<string>(key));
      return JsonPtr(owner, &child);
    }
    if (f == "jsonText")
      return j.get<string>();
    if (f == "jsonNumber")
      return j.get<double>();
    if (f == "jsonBool")
      return j.get<bool>();
    if (f == "jsonSize" && (j.is_array() || j.is_object()))
      return I(j.size());
    if (f == "jsonKind")
      return string(j.type_name());
    throw Raised("invalid JSON operation");
  } catch (const Json::exception &) {
    throw Raised("invalid JSON, key or value type");
  }
}
Value native(Heap &h, string f, List a) {
  if (f.starts_with("json"))
    return jsonNative(f, a);
  if (f == "readFile")
    return h.files.read(get<string>(a.at(0)));
  if (f == "fileExists") {
    error_code ec;
    return fs::exists(h.files.resolve(get<string>(a.at(0))), ec);
  }
  if (f == "writeFile" || f == "appendFile") {
    h.files.write(get<string>(a.at(0)), get<string>(a.at(1)),
                  f == "appendFile");
    return {};
  }
  if (f == "$empty")
    return {};
  if (f.starts_with("$object.")) {
    auto obj = get<Array>(h.alloc(std::move(a)));
    obj->tag = f.substr(8);
    return obj;
  }
  if (f == "$dict") {
    auto d = get<Array>(h.alloc({}));
    d->tag = "$dict";
    for (size_t i = 0; i < a.size(); i += 2)
      target(h, d, a[i]) = a.at(i + 1);
    return d;
  }
  if (f.starts_with("$")) {
    auto d = get<Array>(a.at(0));
    if (f == "$len")
      return I(d->size());
    if (f == "$keys") {
      List keys;
      for (auto &[k, _] : d->keys)
        keys.emplace_back(k);
      return h.alloc(std::move(keys));
    }
    auto key = get<string>(a.at(1));
    if (f == "$has")
      return d->keys.contains(key);
    require(f == "$remove", "invalid intrinsic");
    if (!d->keys.contains(key))
      return false;
    size_t offset = d->keys.at(key);
    d->erase(d->begin() + offset);
    d->keys.erase(key);
    for (auto &[_, i] : d->keys)
      if (i > offset)
        --i;
    return true;
  }
  if (f == "print" || f == "println") {
    for (size_t i = 0; i < a.size(); i++)
      cout << (i ? " " : "") << str(a[i]);
    cout << "\n";
    return {};
  }
  if (f == "clock")
    return chrono::duration<double>(
               chrono::steady_clock::now().time_since_epoch())
        .count();
  if (f == "input") {
    string s;
    getline(cin, s);
    return s;
  }
  auto &x = a.at(0);
  if (f == "isLeapYear" || f == "daysInMonth") {
    I y = integer(x);
    bool leap = y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
    if (f == "isLeapYear")
      return leap;
    I m = integer(a.at(1));
    require(m >= 1 && m <= 12, "invalid month");
    constexpr int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return I(days[m] + (m == 2 && leap));
  }
  if (f == "clamp") {
    if (x.index() == 1) {
      I lo = integer(a.at(1)), hi = integer(a.at(2));
      require(lo <= hi, "invalid clamp bounds");
      return std::clamp(integer(x), lo, hi);
    }
    double lo = number(a.at(1)), hi = number(a.at(2));
    require(lo <= hi, "invalid clamp bounds");
    return std::clamp(number(x), lo, hi);
  }
  if (f == "sin" || f == "cos" || f == "log" || f == "exp") {
    double d = number(x);
    double v = f == "sin"   ? sin(d)
               : f == "cos" ? cos(d)
               : f == "exp" ? exp(d)
                            : log(d);
    require(isfinite(v), "invalid math result");
    return v;
  }
  if (f == "assert") {
    require(truth(x), "assertion failed");
    return {};
  }
  if (f == "toString")
    return str(x);
  if (f == "len")
    return I(x.index() == 4 ? get<string>(x).size() : get<Array>(x)->size());
  if (x.index() == 5) {
    auto b = get<Array>(x);
    if (f == "push") {
      h.budget(sizeof(Value));
      b->push_back(a.at(1));
    } else if (f == "pop") {
      require(!b->empty(), "empty array");
      Value r = b->back();
      b->pop_back();
      return r;
    } else if (f == "sort") {
      for (auto &v : *b)
        require(v.index() != 2 || isfinite(number(v)), "nonfinite sort key");
      sort(b->begin(), b->end());
    } else
      reverse(b->begin(), b->end());
    return {};
  }
  if (f == "toBool") {
    if (x.index() == 4) {
      require(str(x) == "true" || str(x) == "false", "invalid boolean");
      return str(x) == "true";
    }
    return x.index() == 3 ? truth(x) : number(x) != 0;
  }
  if (f == "toInt" || f == "toFloat") {
    if (x.index() == 3)
      x = I(truth(x));
    if (x.index() == 4) {
      size_t i = 0;
      string s = str(x);
      if (f == "toInt")
        x = I(stoll(s, &i));
      else
        x = stod(s, &i);
      require(i == s.size(), "invalid number");
    }
    if (f == "toFloat")
      return number(x);
    if (x.index() == 1)
      return x;
    double d = number(x);
    require(d >= -0x1p63 && d < 0x1p63, "out of range");
    return I(d);
  }
  if (x.index() == 4) {
    string s = str(x);
    if (f == "trim") {
      auto i = s.find_first_not_of(" \t\n\r");
      return i == string::npos
                 ? string()
                 : s.substr(i, s.find_last_not_of(" \t\n\r") - i + 1);
    }
    if (f == "upper" || f == "lower") {
      for (char &c : s)
        c = f == "upper" ? toupper((unsigned char)c)
                         : tolower((unsigned char)c);
      return s;
    }
    if (f == "substring") {
      require(integer(a.at(2)) >= 0);
      return s.substr(integer(a.at(1)), integer(a.at(2)));
    }
    string sep = str(a.at(1));
    if (f == "startsWith")
      return s.starts_with(sep);
    if (f == "endsWith")
      return s.ends_with(sep);
    if (f == "indexOf") {
      auto i = s.find(sep);
      return i == string::npos ? I(-1) : I(i);
    }
    if (f == "contains")
      return s.find(sep) != string::npos;
    require(!sep.empty(), "empty separator");
    List out;
    size_t i = 0, j;
    while ((j = s.find(sep, i)) != string::npos) {
      out.emplace_back(s.substr(i, j - i));
      i = j + sep.size();
    }
    out.emplace_back(s.substr(i));
    return h.alloc(std::move(out));
  }
  double d = number(x);
  if (f == "abs")
    return d < 0 ? unary("-", x) : x;
  if (f == "floor")
    return floor(d);
  if (f == "ceil")
    return ceil(d);
  if (f == "round")
    return round(d);
  if (f == "sqrt") {
    require(d >= 0, "negative root");
    return sqrt(d);
  }
  if (f == "pow") {
    auto r = pow(d, number(a.at(1)));
    require(isfinite(r), "invalid power");
    return r;
  }
  if (f == "min")
    return min(x, a.at(1));
  return max(x, a.at(1));
}
struct Runtime {
  Heap heap;
  map<string, Value> globals;
  using Frame = map<string, Value>;
  I steps = 10000000;
  int depth = 0, maxDepth = 128;
  void tick(int p) {
    phase = "E0401 runtime";
    pos = p;
    require(--steps >= 0, "step limit");
  }
  Value &slot(Frame &frame, string s) {
    auto &vars = s.at(0) == 'g' ? globals : frame;
    require(vars.contains(s), "uninitialized " + s);
    return vars.at(s);
  }
  void define(Frame &frame, string s, Value x) {
    (s.at(0) == 'g' ? globals : frame)[s] = x;
  }
};
} // namespace aadi
