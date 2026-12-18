#pragma once
#include "value.hpp"
namespace aadi {
// Parse each dependency once. Offsets in the combined source identify the
// original file even when a diagnostic originates in a nested dependency.
struct Modules {
  map<size_t, string> names;
  set<fs::path> active, done;
  string text;
  fs::path root;
  vector<Token> combined;
  void visit(fs::path path, string input) {
    require(active.size() < 64, "module nesting limit");
    require(active.insert(path).second, "circular import: " + path.string());
    size_t base = text.size();
    require(base + input.size() < 16 * 1024 * 1024, "source graph too large");
    names[base] = path.string();
    text += input + "\n";
    vector<Token> tokens;
    try {
      tokens = lex(input);
    } catch (Error &e) {
      e.pos += base;
      throw;
    }
    for (auto &t : tokens)
      t.p += base;
    size_t i = 0;
    while (tokens[i].s == "import" && tokens[i + 1].s.starts_with("\"")) {
      pos = tokens[i].p;
      require(tokens[i + 2].s == ";", "expected ; after import");
      string relative = get<string>(literal(tokens[i + 1].s));
      fs::path local(relative);
      require(!local.is_absolute() && !local.has_root_name() &&
                  local.extension() == ".aadi",
              "expected relative .aadi import");
      error_code ec;
      auto child = fs::canonical(path.parent_path() / local, ec);
      auto rel = child.lexically_relative(root);
      require(!ec && !rel.empty() && *rel.begin() != ".." &&
                  fs::is_regular_file(child, ec),
              "missing or external module: " + relative);
      if (!done.contains(child)) {
        require(fs::file_size(child, ec) <= 16 * 1024 * 1024,
                "module too large");
        ifstream stream(child, ios::binary);
        require(bool(stream), "cannot open module " + relative);
        visit(child, string(istreambuf_iterator<char>(stream), {}));
      }
      i += 3;
    }
    combined.insert(combined.end(), tokens.begin() + i, tokens.end() - 1);
    active.erase(path);
    done.insert(path);
  }
  vector<Token> load(string name, const string &input) {
    auto path = fs::canonical(name);
    root = path.parent_path();
    visit(path, input);
    names[0] = name;
    combined.push_back({"", int(input.size())});
    return std::move(combined);
  }
};
} // namespace aadi
