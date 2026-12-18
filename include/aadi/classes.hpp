#pragma once
#include "parser.hpp"
namespace aadi {
bool dictionary(const string &t) {
  return t.starts_with("dict<") && t.ends_with(">");
}
string mapped(const string &t) { return t.substr(5, t.size() - 6); }

// Flatten base fields first. Each concrete class receives a full method table,
// so dispatch needs only the runtime class name and the method suffix.
struct Classes {
  struct Layout {
    string base;
    vector<Node> fields;
    map<string, Node> statics;
    map<string, Node> methods;
    map<string, string> owners;
  };
  map<string, Layout> layouts;
  map<string, Node> declarations;
  set<string> building;
  bool valid(string t) {
    while (t.ends_with("[]"))
      t.resize(t.size() - 2);
    if (dictionary(t))
      return valid(mapped(t));
    return t == "json" || t == "int" || t == "float" || t == "string" ||
           t == "bool" || declarations.contains(t);
  }
  bool accepts(const string &expected, string actual) {
    while (actual != expected && layouts.contains(actual))
      actual = layouts.at(actual).base;
    return actual == expected;
  }
  Layout &resolve(const string &name) {
    if (layouts.contains(name))
      return layouts.at(name);
    if (!declarations.contains(name))
      fail("unknown base " + name);
    if (building.size() >= 128)
      fail("inheritance depth limit");
    if (!building.insert(name).second)
      fail("inheritance cycle at " + name);
    auto &c = declarations.at(name);
    pos = c.p;
    Layout layout;
    if (!c.type.empty())
      layout = resolve(c.type);
    layout.base = c.type;
    set<string> own;
    for (auto &m : c.a) {
      pos = m.p;
      if (!own.insert(m.s).second)
        fail("duplicate member " + m.s);
      for (auto &field : layout.fields)
        if (field.s == m.s)
          fail("field already defined: " + m.s);
      if (layout.statics.contains(m.s))
        fail("duplicate static field " + m.s);
      if (m.op == "field") {
        if (!valid(m.type) || layout.methods.contains(m.s) ||
            m.s == "constructor")
          fail("invalid field " + m.s);
        if (m.shared)
          layout.statics[m.s] = m;
        else
          layout.fields.push_back(m);
      } else {
        if (m.s == "constructor") {
          if (m.hidden || m.shared)
            fail("constructor cannot be private or static");
          if (m.type != "void")
            fail("constructor must return void");
        } else if (layout.methods.contains(m.s)) {
          auto &old = layout.methods.at(m.s);
          if (old.hidden || m.hidden || m.shared != old.shared)
            fail("incompatible member visibility or dispatch");
          if (m.type != old.type || m.a.size() != old.a.size())
            fail("incompatible override " + m.s);
          for (size_t i = 0; i + 1 < m.a.size(); ++i)
            if (m.a[i].type != old.a[i].type)
              fail("incompatible parameter in " + m.s);
        }
        layout.methods[m.s] = m;
        layout.owners[m.s] = name;
      }
    }
    building.erase(name);
    return layouts.emplace(name, std::move(layout)).first->second;
  }
  void lower(Node &root) {
    for (auto &c : root.a)
      if (c.op == "class") {
        pos = c.p;
        if (valid(c.s) || c.s == "void" || c.s == "dict" ||
            !declarations.emplace(c.s, c).second)
          fail("duplicate or reserved class " + c.s);
      }
    for (auto &[name, _] : declarations)
      resolve(name);
    vector<Node> generated;
    for (auto &[name, l] : layouts) {
      pos = declarations.at(name).p;
      Node factory("fn", "$new." + name);
      factory.type = name;
      Node init("allocate", name);
      for (auto &field : l.fields) {
        string t = field.type;
        if (t == "int" || t == "float" || t == "bool" || t == "string")
          init.a.emplace_back("lit", t == "int"     ? "0"
                                     : t == "float" ? "0.0"
                                     : t == "bool"  ? "false"
                                                    : "\"\"");
        else
          init.a.emplace_back("call", "$empty");
      }
      Node body("block", "", {Node("const", "$instance", {init})});
      for (auto [method, fn] : l.methods) {
        if (fn.shared) {
          fn.s = "#" + name + "." + method;
          generated.push_back(std::move(fn));
          continue;
        }
        fn.s = "@" + name + "." + method;
        if (method == "constructor") {
          Node call("call", fn.s, {Node("get", "$instance")});
          for (size_t i = 0; i + 1 < fn.a.size(); ++i) {
            factory.a.push_back(fn.a[i]);
            call.a.emplace_back("get", fn.a[i].s);
          }
          body.a.emplace_back("drop", "", vector<Node>{call});
        }
        Node receiver("arg", "this");
        // Inherited code keeps its declaring class as the static type of this.
        receiver.type = l.owners.at(method);
        fn.a.insert(fn.a.begin(), receiver);
        generated.push_back(std::move(fn));
      }
      body.a.emplace_back("return", "", vector<Node>{Node("get", "$instance")});
      factory.a.push_back(std::move(body));
      generated.push_back(std::move(factory));
    }
    // Keep script positions stable for incremental REPL evaluation.
    for (auto &n : root.a)
      if (n.op == "class") {
        Node globals("statics");
        for (auto &field : n.a)
          if (field.op == "field" && field.shared) {
            field.op = "let";
            field.s = "#" + n.s + "." + field.s;
            globals.a.push_back(std::move(field));
          }
        n = std::move(globals);
      }
    for (auto &fn : generated)
      root.a.push_back(std::move(fn));
  }
};
} // namespace aadi
