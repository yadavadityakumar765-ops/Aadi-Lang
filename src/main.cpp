#include "aadi/code.hpp"
#include "aadi/modules.hpp"
#include "aadi/tree.hpp"
#include <set>
namespace aadi {
string file, source;
Modules modules;
string quote(string s) {
  ostringstream out;
  out << quoted(s);
  return out.str();
}
void pretty(const Node &n, int depth = 0) {
  cout << string(depth * 2, ' ') << n.op;
  if (!n.s.empty())
    cout << " " << n.s;
  if (!n.type.empty())
    cout << " : " << n.type;
  cout << " @" << n.p << "\n";
  for (auto &child : n.a)
    pretty(child, depth + 1);
}
void dump(Node &n, bool dot, int &id) {
  int me = id++;
  if (dot)
    cout << me << " [label=" << quote(n.op + " " + n.s) << "];\n";
  else
    cout << "{\"op\":" << quote(n.op) << ",\"text\":" << quote(n.s)
         << ",\"children\":[";
  for (auto &x : n.a) {
    if (dot)
      cout << me << " -> " << id << ";\n";
    else if (&x != &n.a[0])
      cout << ",";
    dump(x, dot, id);
  }
  if (!dot)
    cout << "]}";
}
void report(Error e) {
  size_t p = min(size_t(e.pos), source.size());
  size_t base = 0;
  string origin = file;
  if (!modules.names.empty()) {
    auto it = prev(modules.names.upper_bound(p));
    base = it->first;
    origin = it->second;
  }
  auto start = source.substr(0, p).rfind('\n') + 1;
  cerr << origin << ":"
       << 1 + count(source.begin() + base, source.begin() + p, '\n') << ":"
       << p - start + 1 << ": Aadi error: [" << phase << "] " << e.msg << "\n";
  for (auto i = frames.rbegin(); i != frames.rend(); ++i)
    cerr << "  in " << *i << "\n";
  frames.clear();
  if (!source.empty())
    cerr << source.substr(start, source.find('\n', start) - start) << "\n"
         << string(p - start, ' ') << "^\n";
}
void repl() {
  file = "<repl>";
  cout << "Aadi Programming Language 1.0.0\n";
  string line, history, pending;
  Tree tree;
  VM vm;
  bool ast = false;
  while (cout << (pending.empty() ? ">>> " : "... "), getline(cin, line)) {
    if (line == ":exit")
      break;
    if (line == ":reset") {
      history.clear();
      pending.clear();
      tree = Tree{};
      vm = VM{};
      continue;
    }
    if (line == ":clear") {
      cout << "\033[2J\033[H";
      continue;
    }
    if (line == ":help") {
      cout << ":exit :clear :reset :variables :functions :tokens :ast "
              ":bytecode :engine ast|vm\n";
      continue;
    }
    if (line.starts_with(":engine")) {
      ast = line.ends_with("ast");
      continue;
    }
    if (line == ":variables") {
      for (auto &[key, x] : tree.globals)
        cout << key.substr(key.find('.') + 1) << " = " << str(x) << "\n";
      continue;
    }
    try {
      pending += line + "\n";
      auto tokens = lex(pending);
      int depth = 0;
      for (auto &t : tokens)
        depth += (t.s == "{") - (t.s == "}");
      if (depth > 0)
        continue;
      string part = std::exchange(pending, "");
      if (tokens.size() == 1)
        continue;
      if (line == ":tokens") {
        for (auto &t : lex(history))
          cout << t.s << " ";
        cout << "\n";
        continue;
      }
      bool command = line.starts_with(":");
      if (command)
        part = "";
      else if (tokens[tokens.size() - 2].s != ";" &&
               tokens[tokens.size() - 2].s != "}")
        part = "print(" + part + ");";
      source = history + part;
      auto n = Parser{lex(source)}.program();
      Check check;
      check.run(n);
      if (command) {
        if (line == ":functions") {
          for (auto &[s, _] : check.functions)
            cout << s << "\n";
        } else if (line == ":ast") {
          int i = 0;
          dump(n, false, i);
          cout << "\n";
        } else if (line == ":bytecode")
          disassemble(Compiler{}.build(n, check));
        else
          cout << "Unknown command\n";
        continue;
      }
      size_t previous = Parser{lex(history)}.program().a.size();
      bool newMain = false;
      for (size_t j = previous; j < n.a.size(); j++)
        if (n.a[j].op == "fn" && n.a[j].s == "main")
          newMain = true;
      if (!newMain)
        check.functions.erase("main");
      for (size_t i = 0; i < previous; i++)
        if (n.a[i].op != "fn")
          n.a[i] = Node("block");
      if (ast) {
        tree.depth = 0;
        tree.steps = 10000000;
        tree.run(n, check);
        vm.globals = tree.globals;
      } else {
        vm.depth = 0;
        vm.steps = 10000000;
        auto p = Compiler{}.build(n, check);
        vm.run(p);
        tree.globals = vm.globals;
      }
      history = source;
    } catch (Error e) {
      pending.clear();
      report(e);
    } catch (exception &) {
      pending.clear();
      cerr << "Aadi error: invalid value\n";
    }
  }
}
// Pause before each VM instruction. Breakpoint line numbers refer to the entry
// file.
void debugPause(int offset, const string &name, const VM::Frame &locals,
                const VM::Frame &globals) {
  static bool stepping = true;
  static set<int> breakpoints;
  static int last = -1;
  size_t pos = min(size_t(offset), source.size());
  auto origin = prev(modules.names.upper_bound(pos));
  if (!stepping && (breakpoints.empty() || origin != modules.names.begin()))
    return;
  int row =
      1 + count(source.begin() + origin->first, source.begin() + pos, '\n');
  if (!stepping && (!breakpoints.contains(row) || last == row)) {
    last = row;
    return;
  }
  last = row;
  cerr << origin->second << ":" << row << " in " << name << "\n";
  string input;
  while (cerr << "(step, break N, clear, list, continue, vars, quit) > " &&
         getline(cin, input)) {
    if (input == "s" || input == "step") {
      stepping = true;
      return;
    }
    if (input == "c" || input == "continue") {
      stepping = false;
      return;
    }
    if (input == "quit" || input == "q")
      fail("debug session stopped");
    if (input == "clear")
      breakpoints.clear();
    else if (input == "list") {
      for (int row : breakpoints)
        cerr << "break " << row << "\n";
    } else if (input == "vars") {
      for (auto vars : {&globals, &locals})
        for (const auto &[key, value] : *vars)
          cerr << key << " = " << str(value) << "\n";
    } else if (input.starts_with("break ")) {
      istringstream args(input.substr(6));
      int n;
      if (args >> n && n > 0)
        breakpoints.insert(n);
      else
        cerr << "Expected a positive line number\n";
    }
  }
  fail("debug input closed");
}
int cli(int argc, char **argv) {
  string cmd = argc > 1 ? argv[1] : "repl";
  bool debug = cmd == "debug";
  if (debug)
    cmd = "run";
  if (cmd == "repl") {
    repl();
    return 0;
  }
  if (cmd == "--version") {
    cout << "Aadi 1.0.0\n";
    return 0;
  }
  if (cmd == "help" || cmd == "--help") {
    cout << "Aadi Programming Language\nEvery great program has a "
            "beginning.\naadi repl | tokens | ast | check | run | debug | "
            "compile | "
            "exec | disassemble | benchmark <file> [-o file.aadiBC] "
            "[--engine=ast|vm] [-O0|-O1|-O2] [--trace] [--gc-stats] "
            "[--max-depth N] [--max-steps N] [--max-memory bytes] "
            "[--data-dir PATH] [--json|--dot]\n";
    return 0;
  }
  require(argc >= 3, "expected file");
  file = argv[2];
  ifstream in(file, ios::binary);
  require(bool(in), "cannot open file");
  Compiler compiler;
  VM vm;
  if (debug)
    vm.pauseAt = debugPause;
  Tree tree;
  bool ast = false, gc = false, dot = false, json = false;
  string out;
  for (int i = 3; i < argc; i++) {
    string opt = argv[i];
    auto arg = [&]() {
      require(++i < argc, "missing option value");
      return string(argv[i]);
    };
    if (opt == "--data-dir") {
      error_code ec;
      auto dir = fs::canonical(arg(), ec);
      require(!ec && fs::is_directory(dir),
              "expected an existing data directory");
      vm.heap.files.directory = tree.heap.files.directory = dir;
    } else if (opt == "--engine=ast")
      ast = true;
    else if (opt == "--engine=vm")
      ast = false;
    else if (opt == "-o")
      out = arg();
    else if (opt == "--trace")
      vm.trace = true;
    else if (opt == "--gc-stats")
      gc = true;
    else if (opt == "--json")
      json = true;
    else if (opt == "--dot")
      dot = true;
    else if (opt == "--max-depth") {
      vm.maxDepth = tree.maxDepth = stoi(arg());
      require(vm.maxDepth > 0 && vm.maxDepth <= 128, "depth must be 1 to 128");
    } else if (opt == "--max-steps") {
      vm.steps = tree.steps = stoll(arg());
      require(vm.steps > 0);
    } else if (opt == "--max-memory")
      vm.heap.limit = tree.heap.limit = stoull(arg());
    else if (opt == "-O0" || opt == "-O1" || opt == "-O2")
      compiler.level = opt.back() - '0';
    else
      require(opt == "--no-color", "unknown option " + opt);
  }
  Program p;
  require(!debug || !ast, "debug requires VM");
  if (cmd == "exec" || (cmd == "disassemble" && file.ends_with(".aadiBC"))) {
    p = load(in);
    if (cmd == "disassemble")
      disassemble(p);
    else
      vm.run(p);
  } else {
    source = string(istreambuf_iterator<char>(in), {});
    vector<Token> tokens;
    try {
      tokens = modules.load(file, source);
    } catch (Error &) {
      source = std::move(modules.text);
      throw;
    }
    source = std::move(modules.text);
    if (cmd == "tokens") {
      for (auto &t : tokens)
        cout << t.p << " " << t.s << " " << labels.at(int(t.kind)) << " "
             << file << ":" << t.line << ":" << t.column << " +" << t.s.size()
             << "\n";
      return 0;
    }
    vector<Error> issues;
    auto n = Parser{tokens}.program(&issues);
    if (!issues.empty()) {
      for (auto &e : issues)
        report(e);
      return 1;
    }
    if (cmd == "ast") {
      if (!dot && !json) {
        pretty(n);
        return 0;
      }
      int i = 0;
      if (dot)
        cout << "digraph Aadi {\n";
      dump(n, dot, i);
      cout << (dot ? "}\n" : "\n");
      return 0;
    }
    Check check;
    check.run(n);
    if (cmd == "check")
      return 0;
    if (cmd == "compile" || cmd == "disassemble" || !ast)
      p = compiler.build(n, check);
    if (cmd == "compile") {
      require(out.ends_with(".aadiBC") && out != file, "use -o output.aadiBC");
      ofstream stream(out, ios::binary);
      save(stream, p);
      return 0;
    }
    if (cmd == "disassemble") {
      disassemble(p);
      return 0;
    }
    require(cmd == "run" || cmd == "benchmark", "unknown command");
    auto start = chrono::steady_clock::now();
    if (ast)
      tree.run(n, check);
    else
      vm.run(p);
    if (cmd == "benchmark")
      cerr << chrono::duration<double, milli>(chrono::steady_clock::now() -
                                              start)
                  .count()
           << " ms\n";
  }
  if (gc) {
    auto &h = ast ? tree.heap : vm.heap;
    h.collect();
    cerr << "collections=" << h.collections << " reclaimed=" << h.reclaimed
         << " bytes=" << h.bytesUsed() << " live=" << h.objects.size() << "\n";
  }
  return 0;
}
} // namespace aadi
int main(int argc, char **argv) {
  try {
    return aadi::cli(argc, argv);
  } catch (aadi::Error e) {
    aadi::report(e);
  } catch (std::exception &) {
    aadi::report({aadi::pos, "invalid value, range or bytecode"});
  }
  return 1;
}
