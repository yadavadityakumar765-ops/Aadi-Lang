#pragma once
#include "check.hpp"
namespace aadi {
using I = int64_t;
struct Value;
using List = vector<Value>;
using Array = shared_ptr<List>;
struct Value : variant<monostate, I, double, bool, string, Array> {
  using variant::variant;
};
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
  case 5: {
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
      bytes += sizeof(List) + a->size() * sizeof(Value);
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
    budget(sizeof(List) + a.size() * sizeof(Value));
    objects.push_back(make_shared<List>(std::move(a)));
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
Value at(Value x, Value i) {
  if (x.index() == 4) {
    auto &s = get<string>(x);
    return string(1, s[indexOf(i, s.size())]);
  }
  auto a = get<Array>(x);
  return a->at(indexOf(i, a->size()));
}
Value native(Heap &h, string f, List a) {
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
