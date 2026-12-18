#pragma once
#include "value.hpp"
namespace aadi {
struct Tree : Runtime {
  map<string, Node *> functions;
  struct Jump {
    string kind;
    Value value;
  };
  Value call(string name, List args) {
    name = dispatch(name, args);
    if (!functions.contains(name))
      return native(heap, name, std::move(args));
    Trace trace(name);
    require(++depth <= maxDepth, "stack overflow");
    Frame frame;
    auto &a = functions[name]->a;
    for (size_t i = 0; i < args.size(); i++)
      frame[a[i].s] = args[i];
    Value v;
    try {
      eval(a.back(), frame);
    } catch (Jump j) {
      v = j.value;
    }
    depth--;
    return v;
  }
  Value eval(Node &n, Frame &f) {
    tick(n.p);
    auto &a = n.a;
    auto &o = n.op;
    auto s = n.s;
    auto e = [&](int i) { return eval(a.at(i), f); };
    if (o == "throw") {
      auto message = get<string>(e(0));
      pos = n.p;
      throw Raised(message);
    }
    if (o == "try") {
      int savedDepth = depth;
      size_t savedFrames = frames.size();
      try {
        e(0);
      } catch (const Raised &error) {
        depth = savedDepth;
        frames.resize(savedFrames);
        define(f, s, error.msg);
        e(1);
      }
      return {};
    }
    if (o == "lit")
      return literal(s);
    if (o == "get")
      return slot(f, s);
    if (o == "call" || o == "array") {
      List args;
      for (auto &c : a)
        args.push_back(eval(c, f));
      pos = n.p;
      return o == "array" ? heap.alloc(std::move(args))
                          : call(s, std::move(args));
    }
    if (o == "un")
      return unary(s, e(0));
    if (o == "bin" || o == "index") {
      auto x = e(0);
      if (s == "&&")
        return truth(x) && truth(e(1));
      if (s == "||")
        return truth(x) || truth(e(1));
      auto y = e(1);
      pos = n.p;
      return o == "index" ? at(x, y) : binary(s, x, y);
    }
    if (o == "set") {
      auto &t = a[0];
      Array arr;
      Value idx, old;
      if (t.op == "index") {
        arr = get<Array>(eval(t.a[0], f));
        idx = eval(t.a[1], f);
      }
      auto target = [&]() -> Value & {
        return arr ? aadi::target(heap, arr, idx) : slot(f, t.s);
      };
      old = arr ? at(arr, idx, s == "=") : target();
      auto y = e(1);
      pos = n.p;
      target() = s == "=" ? y : binary(s.substr(0, 1), old, y);
      return s == "++" || s == "--" ? old : target();
    }
    if (o == "block") {
      for (auto &c : a)
        eval(c, f);
    } else if (o == "drop")
      e(0);
    else if (o == "let" || o == "const")
      define(f, s, e(0));
    else if (o == "if") {
      if (truth(e(0)))
        e(1);
      else if (a.size() == 3)
        e(2);
    } else if (o == "while" || o == "for") {
      bool loop = o == "for";
      if (loop)
        e(0);
      while (truth(e(loop))) {
        try {
          eval(a.back(), f);
        } catch (Jump j) {
          if (j.kind == "break")
            break;
          if (j.kind == "return")
            throw;
        }
        if (loop)
          e(2);
      }
    } else if (o != "fn")
      throw Jump{o, a.empty() ? Value() : e(0)};
    return {};
  }
  void run(Node &root, Check &c) {
    functions = c.functions;
    Frame f;
    eval(root, f);
    if (functions.contains("main"))
      call("main", {});
  }
};
} // namespace aadi
