#pragma once
#include "classes.hpp"
namespace aadi {
bool numeric(string t) { return t == "int" || t == "float"; }
string element(string t) {
  if (!t.ends_with("[]"))
    fail("expected array");
  return t.substr(0, t.size() - 2);
}
void require(bool b, string s = "type mismatch") {
  if (!b)
    fail(s);
}
string nativeType(string f, vector<string> a) {
  if (f == "jsonParse") {
    require(a == vector<string>{"string"});
    return "json";
  }
  if (f == "jsonStringify") {
    require(a.size() == 1);
    return "string";
  }
  if (f == "jsonGet") {
    require(a.size() == 2 && a[0] == "json" &&
            (a[1] == "string" || a[1] == "int"));
    return "json";
  }
  if (f == "jsonText" || f == "jsonKind" || f == "jsonNumber" ||
      f == "jsonBool" || f == "jsonSize") {
    require(a == vector<string>{"json"});
    if (f == "jsonNumber")
      return "float";
    if (f == "jsonBool")
      return "bool";
    if (f == "jsonSize")
      return "int";
    return "string";
  }
  if (!a.empty() && a[0] == "json")
    require(f == "print" || f == "println" || f == "toString",
            "unsupported JSON operation");
  if (f == "readFile" || f == "fileExists") {
    require(a == vector<string>{"string"});
    return f == "readFile" ? "string" : "bool";
  }
  if (f == "writeFile" || f == "appendFile") {
    require(a == vector<string>{"string", "string"});
    return "void";
  }
  size_t k = a.size();
  string x = k ? a[0] : "void";
  if (f == "print" || f == "println")
    return "void";
  if (f == "input" || f == "clock") {
    require(!k);
    return f == "clock" ? "float" : "string";
  }
  require(k > 0, "missing argument");
  if (f == "push") {
    require(k == 2 && element(x) == a[1]);
    return "void";
  }
  if (f == "min" || f == "max" || f == "pow") {
    require(k == 2 && numeric(x) && x == a[1]);
    return f == "pow" ? "float" : x;
  }
  if (f == "isLeapYear") {
    require(a == vector<string>{"int"});
    return "bool";
  }
  if (f == "daysInMonth") {
    require(a == vector<string>{"int", "int"});
    return "int";
  }
  if (f == "clamp") {
    require(k == 3 && numeric(x) && x == a[1] && x == a[2]);
    return x;
  }
  if (f == "startsWith" || f == "endsWith" || f == "indexOf") {
    require(a == vector<string>{"string", "string"});
    return f == "indexOf" ? "int" : "bool";
  }
  if (f == "sin" || f == "cos" || f == "log" || f == "exp") {
    require(k == 1 && numeric(x));
    return "float";
  }
  if (f == "substring") {
    require(a == vector<string>{"string", "int", "int"});
    return "string";
  }
  if (f == "contains" || f == "split") {
    require(a == vector<string>{"string", "string"});
    return f == "split" ? "string[]" : "bool";
  }
  require(k == 1, "invalid argument count");
  if (f == "assert") {
    require(x == "bool");
    return "void";
  }
  if (f == "len") {
    require(x == "string" || x.ends_with("[]"));
    return "int";
  }
  if (f == "reverse" || f == "sort" || f == "pop") {
    auto t = element(x);
    if (f == "sort")
      require(!t.ends_with("[]"));
    return f == "pop" ? t : "void";
  }
  if (f == "upper" || f == "lower" || f == "trim") {
    require(x == "string");
    return x;
  }
  if (f == "abs" || f == "sqrt" || f == "round" || f == "floor" ||
      f == "ceil") {
    require(numeric(x));
    return f == "abs" ? x : "float";
  }
  if (f == "toString")
    return "string";
  require(!x.ends_with("[]"));
  if (f == "toInt")
    return "int";
  if (f == "toFloat")
    return "float";
  if (f == "toBool")
    return "bool";
  fail("unknown function " + f);
}
struct Check : Classes {
  map<string, Node *> functions;
  vector<map<string, Node *>> scopes{{}};
  int serial = 0, loops = 0;
  string ret;
  bool inMethod = false;
  string owner;
  bool constructor = false;
  Node &lookup(string s) {
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
      if (it->count(s))
        return *it->at(s);
    fail("undefined variable " + s);
  }
  void bind(Node &n) {
    require(valid(n.type), "invalid variable type " + n.type);
    require(scopes.back().emplace(n.s, &n).second, "duplicate " + n.s);
    n.s = (scopes.size() == 1 ? "g" : "l") + to_string(serial++) + "." + n.s;
  }
  void body(Node &n) {
    scopes.emplace_back();
    check(n);
    scopes.pop_back();
  }
  bool returns(Node &n) {
    if (n.op == "throw")
      return true;
    if (n.op == "try")
      return returns(n.a[0]) && returns(n.a[1]);
    if (n.op == "return")
      return true;
    if (n.op == "block") {
      for (auto &c : n.a)
        if (returns(c))
          return true;
    }
    return n.op == "if" && n.a.size() == 3 && returns(n.a[1]) &&
           returns(n.a[2]);
  }
  string check(Node &n, string hint = "") {
    pos = n.p;
    auto &a = n.a;
    auto o = n.op, s = n.s;
    if (o == "throw") {
      require(check(a[0]) == "string", "throw expects a string");
      return "void";
    }
    if (o == "try") {
      check(a[0]);
      scopes.emplace_back();
      n.type = "string";
      bind(n);
      check(a[1]);
      scopes.pop_back();
      return "void";
    }
    if (o == "statics") {
      for (auto &field : a)
        check(field);
      n.op = "block";
      return "void";
    }
    if (o == "call" && s == "super" && inMethod) {
      require(constructor, "super() requires a constructor");
      n.op = o = "method";
      n.s = s = "constructor";
      a.insert(a.begin(), Node("get", "super"));
    }
    if (o == "allocate") {
      n.op = "call";
      n.s = "$object." + s;
      return s;
    }
    if (o == "dict") {
      string t = dictionary(hint) ? mapped(hint) : "";
      for (size_t i = 0; i < a.size(); i += 2) {
        require(check(a[i]) == "string", "dictionary keys must be strings");
        auto value = check(a[i + 1], t);
        if (t.empty())
          t = value;
        require(valid(t) && accepts(t, value), "dictionary value mismatch");
      }
      require(valid(t), "empty dictionary needs a value type");
      n.op = "call";
      n.s = "$dict";
      return "dict<" + t + ">";
    }
    if (o == "field" || o == "method") {
      bool parent = a[0].op == "get" && a[0].s == "super" && inMethod;
      bool staticAccess =
          a[0].op == "get" && layouts.contains(a[0].s) &&
          none_of(scopes.begin(), scopes.end(),
                  [&](auto &scope) { return scope.contains(a[0].s); });
      string receiver;
      if (parent) {
        receiver = layouts.at(owner).base;
        require(!receiver.empty(), "no parent class");
        a[0].s = "this";
        check(a[0]);
      } else
        receiver = staticAccess ? a[0].s : check(a[0]);
      require(layouts.contains(receiver), "expected an object");
      auto &l = layouts.at(receiver);
      if (o == "field" && staticAccess) {
        require(l.statics.contains(s), "unknown static field " + s);
        auto &field = l.statics.at(s);
        require(!field.hidden || owner == field.owner, "private field " + s);
        n.op = "get";
        n.s = "#" + field.owner + "." + s;
        a.clear();
        return check(n);
      }
      if (o == "field") {
        for (size_t i = 0; i < l.fields.size(); ++i)
          if (l.fields[i].s == s) {
            require(!l.fields[i].hidden || owner == l.fields[i].owner,
                    "private field " + s);
            n.op = "index";
            n.s = "";
            n.type = receiver;
            a.emplace_back("lit", to_string(i));
            return l.fields[i].type;
          }
        fail("unknown field " + s);
      }
      require(l.methods.contains(s) &&
                  (s != "constructor" || (parent && constructor)),
              "unknown method " + s);
      auto &method = l.methods.at(s);
      require(!method.hidden || owner == method.owner, "private method " + s);
      require(staticAccess == method.shared,
              "static method requires class access and instance method "
              "requires object access");
      require(a.size() == method.a.size(), "method argument count");
      for (size_t i = 1; i < a.size(); ++i)
        require(
            accepts(method.a[i - 1].type, check(a[i], method.a[i - 1].type)),
            "method argument type");
      n.op = "call";
      if (staticAccess)
        a.erase(a.begin());
      n.s = (staticAccess ? "#" : parent ? "!" : "@") + receiver + "." + s;
      return method.type;
    }
    if (o == "lit") {
      if (s[0] == '"')
        return "string";
      if (alpha(s[0]))
        return "bool";
      try {
        if (s.find('.') == string::npos) {
          stoll(s);
          return "int";
        }
        stod(s);
        return "float";
      } catch (const exception &) {
        fail("numeric literal out of range");
      }
    }
    if (o == "get") {
      auto &d = lookup(s);
      n.s = d.s;
      return d.type;
    }
    if (o == "let" || o == "const") {
      require(!inMethod || n.s != "this", "cannot shadow this");
      auto t = check(a[0], n.type);
      if (n.type.empty())
        n.type = t;
      require(accepts(n.type, t), "expected " + n.type + ", got " + t);
      bind(n);
    } else if (o == "block") {
      scopes.emplace_back();
      bool unreachable = false;
      for (auto &c : a) {
        if (unreachable)
          cerr << "Aadi warning[W0301] unreachable statement at byte " << c.p
               << "\n";
        check(c);
        unreachable = unreachable || c.op == "return" || c.op == "break" ||
                      c.op == "continue";
      }
      scopes.pop_back();
    } else if (o == "drop")
      check(a[0]);
    else if (o == "return") {
      require(!ret.empty() &&
                  accepts(ret, (a.empty() ? "void" : check(a[0], ret))),
              "invalid return");
    } else if (o == "break" || o == "continue")
      require(loops > 0, "outside loop");
    else if (o == "if") {
      require(check(a[0]) == "bool");
      body(a[1]);
      if (a.size() == 3)
        body(a[2]);
    } else if (o == "for" || o == "while") {
      scopes.emplace_back();
      bool f = o == "for";
      if (f)
        check(a[0]);
      require(check(a[f]) == "bool");
      if (f)
        check(a[2]);
      loops++;
      body(a.back());
      loops--;
      scopes.pop_back();
    } else if (o == "array") {
      string t = hint.empty() ? "" : element(hint);
      for (auto &c : a) {
        auto u = check(c, t);
        if (t.empty())
          t = u;
        require((hint.empty() ? t == u : accepts(t, u)) && t != "void");
      }
      require(!t.empty(), "empty array needs type");
      return t + "[]";
    } else if (o == "call") {
      vector<string> types;
      for (auto &c : a) {
        string expected;
        if (functions.contains(s) && types.size() + 1 < functions[s]->a.size())
          expected = functions[s]->a[types.size()].type;
        auto t = check(c, expected);
        require(t != "void");
        types.push_back(t);
      }
      if (!functions.count(s)) {
        if (!types.empty() && dictionary(types[0])) {
          if (s == "len" || s == "keys") {
            require(types.size() == 1);
            n.s = "$" + s;
            return s == "len" ? "int" : "string[]";
          }
          if (s == "has" || s == "remove") {
            require(types.size() == 2 && types[1] == "string");
            n.s = "$" + s;
            return "bool";
          }
        }
        if (!types.empty() &&
            (dictionary(types[0]) || layouts.contains(types[0])))
          require(s == "jsonStringify" || s == "print" || s == "println" ||
                      s == "toString",
                  "unsupported operation " + s);
        if (s == "sort" && types.size() == 1 && types[0].ends_with("[]")) {
          auto t = element(types[0]);
          require(t != "json" && !layouts.contains(t) && !dictionary(t),
                  "cannot sort reference values");
        }
        return nativeType(s, types);
      }
      auto &f = *functions[s];
      require(s != "main", "main runs automatically");
      require(types.size() + 1 == f.a.size(), "argument count");
      for (size_t i = 0; i < types.size(); i++)
        require(accepts(f.a[i].type, types[i]));
      return f.type;
    } else {
      if (o == "set") {
        require(a[0].op == "get" || a[0].op == "index" || a[0].op == "field",
                "invalid target");
        if (a[0].op == "get")
          require(
              lookup(a[0].s).op != "const" &&
                  !(a[0].s == "this" && lookup(a[0].s).op == "arg" && inMethod),
              "constant assignment");
      }
      auto x = check(a[0]);
      require(x != "void");
      if (o == "un") {
        require(s == "!" ? x == "bool" : s == "~" ? x == "int" : numeric(x));
        return x;
      }
      if (o == "index") {
        if (dictionary(x)) {
          require(check(a[1]) == "string", "expected string key");
          n.type = x;
          return mapped(x);
        }
        require(check(a[1]) == "int");
        n.type = x;
        return x == "string" ? "string" : element(x);
      }
      if (o == "set" && (s == "++" || s == "--") && x == "float")
        a[1].s = "1.0";
      auto rhs = check(a[1], x);
      require(rhs == x || (s == "=" && accepts(x, rhs)));
      if (o == "set") {
        require(a[0].op != "index" || a[0].type != "string",
                "immutable string");
        if (s == "=")
          return x;
        s = s.substr(0, 1);
      }
      if (s == "==" || s == "!=")
        return "bool";
      if (prec(s) == 8) {
        require(numeric(x) || x == "string");
        return "bool";
      }
      if (s == "&&" || s == "||")
        require(x == "bool");
      else if (s == "+" && x == "string")
        return x;
      else if (prec(s) == 10 || s == "*" || s == "/")
        require(numeric(x));
      else
        require(x == "int");
      return x;
    }
    return "void";
  }
  void run(Node &root) {
    phase = "E0301 semantic";
    lower(root);
    for (auto &f : root.a)
      if (f.op == "fn")
        require(functions.emplace(f.s, &f).second, "duplicate function");
    for (auto &n : root.a)
      if (n.op != "fn")
        check(n);
    for (auto &[name, f] : functions) {
      pos = f->p;
      ret = f->type;
      inMethod = name.starts_with("@");
      owner = f->owner;
      constructor = inMethod && name.ends_with(".constructor");
      require(ret == "void" || valid(ret), "unknown return type " + ret);
      if (name == "main")
        require(ret == "void" && f->a.size() == 1, "expected main() -> void");
      scopes.emplace_back();
      for (auto &p : f->a)
        if (p.op == "arg")
          bind(p);
      auto &b = f->a.back();
      check(b);
      require(ret == "void" || returns(b), "missing return");
      scopes.pop_back();
    }
  }
};
} // namespace aadi
