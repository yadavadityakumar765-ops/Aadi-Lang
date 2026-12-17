#pragma once
#include "parser.hpp"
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
struct Check {
  map<string, Node *> functions;
  vector<map<string, Node *>> scopes{{}};
  int serial = 0, loops = 0;
  string ret;
  Node &lookup(string s) {
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
      if (it->count(s))
        return *it->at(s);
    fail("undefined variable " + s);
  }
  void bind(Node &n) {
    require(!n.type.starts_with("void"), "invalid variable type");
    require(scopes.back().emplace(n.s, &n).second, "duplicate " + n.s);
    n.s = (scopes.size() == 1 ? "g" : "l") + to_string(serial++) + "." + n.s;
  }
  void body(Node &n) {
    scopes.emplace_back();
    check(n);
    scopes.pop_back();
  }
  bool returns(Node &n) {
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
      auto t = check(a[0], n.type);
      if (n.type.empty())
        n.type = t;
      require(n.type == t, "expected " + n.type + ", got " + t);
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
      require(!ret.empty() && ret == (a.empty() ? "void" : check(a[0])),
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
        require(t == u && t != "void");
      }
      require(!t.empty(), "empty array needs type");
      return t + "[]";
    } else if (o == "call") {
      vector<string> types;
      for (auto &c : a) {
        auto t = check(c);
        require(t != "void");
        types.push_back(t);
      }
      if (!functions.count(s))
        return nativeType(s, types);
      auto &f = *functions[s];
      require(s != "main", "main runs automatically");
      require(types.size() + 1 == f.a.size(), "argument count");
      for (size_t i = 0; i < types.size(); i++)
        require(types[i] == f.a[i].type);
      return f.type;
    } else {
      if (o == "set") {
        require(a[0].op == "get" || a[0].op == "index", "invalid target");
        if (a[0].op == "get")
          require(lookup(a[0].s).op != "const", "constant assignment");
      }
      auto x = check(a[0]);
      require(x != "void");
      if (o == "un") {
        require(s == "!" ? x == "bool" : s == "~" ? x == "int" : numeric(x));
        return x;
      }
      if (o == "index") {
        require(check(a[1]) == "int");
        n.type = x;
        return x == "string" ? "string" : element(x);
      }
      if (o == "set" && (s == "++" || s == "--") && x == "float")
        a[1].s = "1.0";
      require(check(a[1], x) == x);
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
    for (auto &f : root.a)
      if (f.op == "fn")
        require(functions.emplace(f.s, &f).second, "duplicate function");
    for (auto &n : root.a)
      if (n.op != "fn")
        check(n);
    for (auto &[name, f] : functions) {
      pos = f->p;
      ret = f->type;
      require(!ret.starts_with("void["));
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
