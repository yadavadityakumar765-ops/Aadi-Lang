#pragma once
#include "value.hpp"
namespace aadi {
enum Op {
  Lit,
  Load,
  Define,
  Set,
  ArraySet,
  Index,
  PeekIndex,
  Unary,
  Binary,
  Call,
  Make,
  Pop,
  Jump,
  False,
  And,
  Or,
  Return,
  Nil,
  Protect,
  Raise
};
const vector<string> names = {
    "LIT",   "LOAD",   "DEFINE", "SET",   "STORE_INDEX", "INDEX", "PEEK_INDEX",
    "UNARY", "BINARY", "CALL",   "ARRAY", "POP",         "JUMP",  "FALSE",
    "AND",   "OR",     "RETURN", "NIL",   "TRY",         "THROW"};
struct Ins {
  int op, arg, p;
  string s;
};
struct Code {
  vector<string> params;
  vector<Ins> ops;
};
using Program = map<string, Code>;
struct Compiler {
  Code c;
  vector<int> breaks, continues;
  int level = 0;
  map<string, string> constants;
  int here() { return int(c.ops.size()); }
  void patch(int i) { c.ops.at(i).arg = here(); }
  void emit(Node &n) {
    auto &a = n.a;
    auto s = n.s, o = n.op;
    auto put = [&](int op, string t = "", int arg = 0) {
      c.ops.push_back({op, arg, n.p, t});
      return here() - 1;
    };
    if (o == "fn")
      return;
    if (o == "throw") {
      emit(a[0]);
      put(Raise);
      return;
    }
    if (o == "try") {
      int handler = put(Protect, s);
      emit(a[0]);
      int end = put(Jump);
      patch(handler);
      emit(a[1]);
      patch(end);
      return;
    }
    if (o == "lit")
      put(Lit, s);
    else if (o == "get") {
      if (constants.contains(s))
        put(Lit, constants.at(s));
      else
        put(Load, s);
    } else if (o == "block") {
      for (auto &x : a) {
        emit(x);
        if (level >= 2 &&
            (x.op == "return" || x.op == "break" || x.op == "continue"))
          break;
      }
    } else if (o == "if") {
      if (level >= 2 && a[0].op == "lit") {
        if (a[0].s == "true")
          emit(a[1]);
        else if (a.size() == 3)
          emit(a[2]);
        return;
      }
      emit(a[0]);
      int no = put(False);
      emit(a[1]);
      if (a.size() == 3) {
        int end = put(Jump);
        patch(no);
        emit(a[2]);
        patch(end);
      } else
        patch(no);
    } else if (o == "while" || o == "for") {
      auto b = std::move(breaks), d = std::move(continues);
      breaks.clear();
      continues.clear();
      bool f = o == "for";
      if (f)
        emit(a[0]);
      int start = here();
      emit(a[f]);
      int end = put(False);
      emit(a.back());
      for (int i : continues)
        patch(i);
      if (f)
        emit(a[2]);
      put(Jump, "", start);
      patch(end);
      for (int i : breaks)
        patch(i);
      breaks = std::move(b);
      continues = std::move(d);
    } else if (o == "break")
      breaks.push_back(put(Jump));
    else if (o == "continue")
      continues.push_back(put(Jump));
    else if (o == "set") {
      auto &t = a[0];
      if (t.op == "index") {
        emit(t.a[0]);
        emit(t.a[1]);
        put(PeekIndex, s);
      } else
        emit(t);
      emit(a[1]);
      put(t.op == "index" ? ArraySet : Set,
          s + (t.op == "get" ? ":" + t.s : ""));
    } else if (o == "bin" && (s == "&&" || s == "||")) {
      emit(a[0]);
      int i = put(s == "&&" ? And : Or);
      emit(a[1]);
      patch(i);
    } else {
      // The type checker guarantees integer operands for these identities.
      if (level >= 2 && o == "bin" && a[1].op == "lit" &&
          ((a[1].s == "0" && (s == "+" || s == "-")) ||
           (a[1].s == "1" && s == "*"))) {
        emit(a[0]);
        return;
      }
      if (level >= 2 && o == "const" && a[0].op == "lit")
        constants[s] = a[0].s;
      if (level && o == "bin" && a[0].op == "lit" && a[1].op == "lit" &&
          isdigit(a[0].s[0]) && isdigit(a[1].s[0])) {
        try {
          auto r = binary(s, literal(a[0].s), literal(a[1].s));
          if (r.index() == 1 || r.index() == 3) {
            put(Lit, str(r));
            return;
          }
        } catch (Error &) {
        }
      }
      for (auto &x : a)
        emit(x);
      if (o == "return") {
        if (a.empty())
          put(Nil);
        put(Return);
      } else if (o == "call" || o == "array")
        put(o == "call" ? Call : Make, s, a.size());
      else if (o == "drop") {
        // Only a single immediate expression can be removed without retargeting
        // jumps.
        if (level >= 2 && a[0].op == "lit" && c.ops.back().op == Lit)
          c.ops.pop_back();
        else
          put(Pop);
      } else if (o == "let" || o == "const")
        put(Define, s);
      else
        put(o == "index" ? Index : o == "un" ? Unary : Binary, s);
    }
  }
  Program build(Node &root, Check &check) {
    Program p;
    for (auto &[name, f] : check.functions) {
      c = {};
      for (auto &arg : f->a)
        if (arg.op == "arg")
          c.params.push_back(arg.s);
      emit(f->a.back());
      c.ops.push_back({Nil, 0, 0, {}});
      c.ops.push_back({Return, 0, 0, {}});
      p[name] = std::move(c);
    }
    c = {};
    emit(root);
    if (p.contains("main")) {
      c.ops.push_back({Call, 0, 0, "main"});
      c.ops.push_back({Pop, 0, 0, {}});
    }
    p["$"] = std::move(c);
    return p;
  }
};
void disassemble(const Program &p) {
  for (auto &[name, c] : p) {
    cout << name << ":\n";
    int i = 0;
    for (auto &x : c.ops)
      cout << i++ << " " << names.at(x.op) << " " << x.s << " " << x.arg
           << "\n";
  }
}
void save(ostream &out, const Program &p) {
  auto word = [&](unsigned x) {
    for (int i = 0; i < 4; i++)
      out.put(char(x >> (8 * i)));
  };
  auto stringOut = [&](string s) {
    word(s.size());
    out << s;
  };
  out << "AADI";
  word(3);
  map<string, int> pool;
  for (auto &[_, c] : p)
    for (auto &x : c.ops)
      if (x.op == Lit)
        pool.emplace(x.s, 0);
  word(pool.size());
  int index = 0;
  for (auto &[text, id] : pool) {
    id = index++;
    stringOut(text);
  }
  word(p.size());
  for (auto &[name, c] : p) {
    stringOut(name);
    word(c.params.size());
    for (auto &s : c.params)
      stringOut(s);
    word(c.ops.size());
    for (auto &x : c.ops) {
      out.put(x.op);
      word(x.arg);
      word(x.p);
      if (x.op == Lit)
        word(pool.at(x.s));
      else
        stringOut(x.s);
    }
  }
  out.flush();
  require(bool(out), "bytecode write failed");
}
// Verify stack height along every reachable edge, including short-circuit
// joins.
void verify(const Program &program) {
  for (auto &[name, code] : program) {
    int end = code.ops.size();
    vector<int> heights(end + 1, -1), pending;
    auto visit = [&](int pc, int height) {
      require(pc >= 0 && pc <= end && height >= 0 && height <= 65536,
              "invalid stack or jump");
      if (heights[pc] == -1) {
        heights[pc] = height;
        pending.push_back(pc);
      } else
        require(heights[pc] == height, "inconsistent stack at branch");
    };
    visit(0, 0);
    while (!pending.empty()) {
      int pc = pending.back();
      pending.pop_back();
      int h = heights[pc];
      if (pc == end) {
        require(name == "$" && h == 0, "invalid function exit");
        continue;
      }
      const auto &x = code.ops[pc];
      int take = 0, give = 1;
      switch (x.op) {
      case Lit:
        literal(x.s);
        break;
      case Nil:
        break;
      case Load:
        require(!x.s.empty(), "missing variable");
        break;
      case Define:
      case Pop:
        take = 1;
        give = 0;
        break;
      case Set:
      case Index:
      case Binary:
        take = 2;
        break;
      case ArraySet:
        take = 4;
        break;
      case PeekIndex:
        take = 2;
        give = 3;
        break;
      case Unary:
        take = 1;
        break;
      case Make:
      case Call:
        take = x.arg;
        if (x.op == Call && program.contains(x.s))
          require(program.at(x.s).params.size() == size_t(take),
                  "bad call arity");
        break;
      case Raise:
        require(h == 1, "invalid throw");
        continue;
      case Protect:
        require(x.arg > pc && !x.s.empty(), "invalid handler");
        visit(x.arg, h);
        give = 0;
        break;
      case Jump:
        visit(x.arg, h);
        continue;
      case False:
        visit(x.arg, h - 1);
        take = 1;
        give = 0;
        break;
      case Or:
      case And:
        visit(x.arg, h);
        take = 1;
        give = 0;
        break;
      case Return:
        require(h == 1 && name != "$", "invalid return");
        continue;
      default:
        fail("invalid opcode");
      }
      require(h >= take, "bytecode stack underflow");
      visit(pc + 1, h - take + give);
    }
  }
}

Program load(istream &in) {
  phase = "E0501 bytecode";
  auto byte = [&]() {
    int x = in.get();
    require(x >= 0, "truncated bytecode");
    return x;
  };
  auto word = [&]() {
    unsigned x = 0;
    for (int i = 0; i < 4; i++)
      x |= unsigned(byte()) << (8 * i);
    require(x <= 16777216, "invalid bytecode field");
    return int(x);
  };
  auto read = [&]() {
    string s(word(), 0);
    in.read(s.data(), s.size());
    require(bool(in), "truncated string");
    return s;
  };
  require(byte() == 65 && byte() == 65 && byte() == 68 && byte() == 73,
          "bad Aadi bytecode");
  int version = word();
  require(version == 2 || version == 3, "unsupported bytecode version");
  vector<string> pool;
  for (int i = word(); i; i--)
    pool.push_back(read());
  Program p;
  for (int k = word(); k; k--) {
    auto name = read();
    require(!p.contains(name), "duplicate function");
    auto &c = p[name];
    for (int i = word(); i; i--)
      c.params.push_back(read());
    int count = word();
    for (int i = 0; i < count; i++) {
      int op = byte(), arg = word(), line = word();
      require(op <= (version == 2 ? Nil : Raise) &&
                  (!(op >= Jump && op <= Or) || arg <= count),
              "bad instruction");
      auto text = op == Lit ? pool.at(word()) : read();
      c.ops.push_back({op, arg, line, text});
    }
  }
  require(p.contains("$") && in.peek() == EOF, "invalid bytecode");
  verify(p);
  return p;
}
struct VM : Runtime {
  bool trace = false;
  void (*pauseAt)(int, const string &, const Frame &, const Frame &) = nullptr;
  Value run(Program &p, string name = "$", List args = {}) {
    Trace frameName(name);
    require(++depth <= maxDepth + 1, "stack overflow");
    auto &c = p.at(name);
    require(args.size() == c.params.size(), "bad call");
    Frame f;
    for (size_t i = 0; i < args.size(); i++)
      f[c.params[i]] = args[i];
    // A protected region ends at its catch target. A branch out of that
    // region (including break/continue) discards the handler automatically.
    struct Handler {
      size_t start, end, height, frameCount;
      int depth;
      string key;
    };
    vector<Handler> handlers;
    List stack;
    auto pop = [&]() {
      require(!stack.empty(), "stack underflow");
      auto x = std::move(stack.back());
      stack.pop_back();
      return x;
    };
    for (size_t pc = 0; pc < c.ops.size();) {
      while (!handlers.empty() &&
             (pc < handlers.back().start || pc >= handlers.back().end))
        handlers.pop_back();
      auto &[op, k, line, s] = c.ops[pc++];
      tick(line);
      if (pauseAt)
        pauseAt(line, name, f, globals);
      if (trace)
        cerr << name << " " << pc - 1 << " " << names[op]
             << " stack=" << stack.size() << "\n";
      try {
        switch (op) {
        case Protect:
          handlers.push_back(
              {pc, size_t(k), stack.size(), frames.size(), depth, s});
          break;
        case Raise:
          throw Raised(get<string>(pop()));
        case Lit:
          stack.push_back(literal(s));
          break;
        case Nil:
          stack.emplace_back();
          break;
        case Load:
          stack.push_back(slot(f, s));
          break;
        case Define:
          define(f, s, pop());
          break;
        case Pop:
          pop();
          break;
        case Set:
        case ArraySet: {
          auto y = pop(), old = pop();
          auto sign = s.substr(0, s.find(':'));
          auto r = sign == "=" ? y : binary(sign.substr(0, 1), old, y);
          if (op == Set)
            slot(f, s.substr(sign.size() + 1)) = r;
          else {
            auto idx = pop();
            auto a = get<Array>(pop());
            target(heap, a, idx) = r;
          }
          stack.push_back(sign == "++" || sign == "--" ? old : r);
          break;
        }
        case Index:
        case PeekIndex: {
          auto i = pop(), a = pop();
          if (op == PeekIndex) {
            stack.push_back(a);
            stack.push_back(i);
          }
          stack.push_back(at(a, i, op == PeekIndex && s == "="));
          break;
        }
        case Unary:
          stack.push_back(unary(s, pop()));
          break;
        case Binary: {
          auto y = pop();
          stack.push_back(binary(s, pop(), y));
          break;
        }
        case Jump:
          pc = k;
          break;
        case False:
          if (!truth(pop()))
            pc = k;
          break;
        case And:
        case Or: {
          bool b = truth(pop());
          if (b == (op == Or)) {
            pc = k;
            stack.emplace_back(b);
          }
          break;
        }
        case Call:
        case Make: {
          require(size_t(k) <= stack.size(), "missing operands");
          List a(stack.end() - k, stack.end());
          stack.resize(stack.size() - k);
          auto callee = op == Call ? dispatch(s, a) : s;
          stack.push_back(op == Make           ? heap.alloc(std::move(a))
                          : p.contains(callee) ? run(p, callee, std::move(a))
                                               : native(heap, s, std::move(a)));
          break;
        }
        case Return:
          depth--;
          return pop();
        }
      } catch (const Raised &error) {
        if (handlers.empty())
          throw;
        auto h = handlers.back();
        handlers.pop_back();
        frames.resize(h.frameCount);
        depth = h.depth;
        stack.resize(h.height);
        define(f, h.key, error.msg);
        pc = h.end;
      }
    }
    depth--;
    return {};
  }
};
} // namespace aadi
