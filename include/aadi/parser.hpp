#pragma once
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>
namespace aadi {
using namespace std;
struct Error {
  int pos;
  string msg;
};
int pos;
string phase = "E0001 CLI";
vector<string> frames;
struct Trace {
  Trace(string name) { frames.push_back(name); }
  ~Trace() {
    if (!uncaught_exceptions())
      frames.pop_back();
  }
};
[[noreturn]] void fail(string m) { throw Error{pos, m}; }
enum class Kind {
  Identifier,
  Keyword,
  Integer,
  Float,
  String,
  Boolean,
  Operator,
  Delimiter,
  End
};
const vector<string> labels = {"identifier", "keyword",   "integer",
                               "float",      "string",    "boolean",
                               "operator",   "delimiter", "eof"};
struct Token {
  string s;
  int p;
  Kind kind = Kind::End;
  int line = 1, column = 1;
};
bool alpha(char c) { return isalpha((unsigned char)c) || c == '_'; }
vector<string> groups = {
    "",      "= += -= *= /= %=", "||",    "&&",  "|",    "^", "&",
    "== !=", "< > <= >=",        "<< >>", "+ -", "* / %"};
int prec(string s) {
  for (int i = 1; i < (int)groups.size(); i++)
    if ((" " + groups[i] + " ").find(" " + s + " ") != string::npos)
      return i;
  return 0;
}
vector<Token> lex(string s) {
  phase = "E0101 lexer";
  vector<Token> v;
  int line = 1, column = 1, previous = 0;
  auto add = [&](string text, int start, Kind kind) {
    while (previous < start) {
      if (s[previous++] == '\n') {
        line++;
        column = 1;
      } else
        column++;
    }
    v.push_back({text, start, kind, line, column});
  };
  for (int i = 0; i < (int)s.size();) {
    pos = i;
    char c = s[i++];
    if (isspace((unsigned char)c))
      continue;
    if (c == '/' && s[i] == '/') {
      while (i < (int)s.size() && s[i] != '\n')
        i++;
      continue;
    }
    if (c == '/' && s[i] == '*') {
      auto e = s.find("*/", i + 1);
      if (e == string::npos)
        fail("unfinished comment");
      i = e + 2;
      continue;
    }
    if (alpha(c)) {
      while (alpha(s[i]) || isdigit((unsigned char)s[i]))
        i++;
    } else if (isdigit((unsigned char)c)) {
      while (isdigit((unsigned char)s[i]))
        i++;
      if (s[i] == '.') {
        i++;
        while (isdigit((unsigned char)s[i]))
          i++;
      }
    } else if (c == '"') {
      while (i < (int)s.size() && s[i] != '"') {
        if (s[i] == '\n' || s[i] == '\r' || s[i] == '\t')
          fail("escape control characters in strings");
        if (s[i++] == '\\') {
          if (i >= (int)s.size() ||
              string("nrt\"\\").find(s[i]) == string::npos)
            fail("invalid escape");
          i++;
        }
      }
      if (i >= (int)s.size())
        fail("unfinished string");
      i++;
    } else {
      string pair = s.substr(pos, 2);
      if (prec(pair) || pair == "->" || pair == "++" || pair == "--")
        i = pos + pair.size();
      else if (string("(){}[];,:.!~").find(c) == string::npos &&
               !prec(string(1, c)))
        fail("unexpected character");
    }
    string text = s.substr(pos, i - pos);
    Kind k = Kind::Operator;
    if (text == "true" || text == "false")
      k = Kind::Boolean;
    else if (alpha(c))
      k = string(" import try catch throw super private static class extends "
                 "new this let const fn "
                 "if else return for "
                 "while break continue int "
                 "float bool void string ")
                      .find(" " + text + " ") == string::npos
              ? Kind::Identifier
              : Kind::Keyword;
    else if (c == '"')
      k = Kind::String;
    else if (isdigit((unsigned char)c))
      k = text.find('.') == string::npos ? Kind::Integer : Kind::Float;
    else if (string("(){}[];,:").find(c) != string::npos)
      k = Kind::Delimiter;
    add(text, pos, k);
  }
  add("", s.size(), Kind::End);
  return v;
}
struct Node {
  string op, s;
  vector<Node> a;
  int p;
  string type, owner;
  bool hidden = false, shared = false;
  Node(string op = "", string s = "", vector<Node> a = {})
      : op(op), s(s), a(std::move(a)), p(pos) {}
};
struct Parser {
  vector<Token> v;
  size_t i = 0;
  int depth = 0;
  struct Guard {
    int &d;
    Guard(int &d) : d(d) {
      if (++d > 256)
        fail("nesting limit");
    }
    ~Guard() { --d; }
  };
  string peek() {
    pos = v.at(i).p;
    return v[i].s;
  }
  string take() {
    auto t = peek();
    if (t.empty())
      fail("unexpected end");
    i++;
    return t;
  }
  bool eat(string s) {
    if (peek() != s)
      return false;
    i++;
    return true;
  }
  void need(string s) {
    if (!eat(s))
      fail("expected " + s);
  }
  string id() {
    auto s = take();
    if (!alpha(s[0]) ||
        string(
            " let const if else for while break continue fn return true false ")
                .find(" " + s + " ") != string::npos)
      fail("expected identifier");
    return s;
  }
  string type(int nesting = 0) {
    if (nesting > 128)
      fail("type nesting limit");
    string t = id();
    if (t == "dict" && eat("<")) {
      t += "<" + type(nesting + 1) + ">";
      // A closing angle bracket can share a token with another bracket or
      // assignment.
      if (peek() == ">>" || peek() == ">=") {
        v[i].s.erase(0, 1);
        ++v[i].p;
        ++v[i].column;
      } else
        need(">");
    }
    while (eat("[")) {
      need("]");
      t += "[]";
    }
    return t;
  }
  void arguments(Node &n) {
    need("(");
    if (!eat(")")) {
      do
        n.a.push_back(expr());
      while (eat(","));
      need(")");
    }
  }
  Node expr(int minp = 1) {
    Guard g(depth);
    auto s = peek();
    Node n("lit", s);
    if (peek() == "new" && alpha(v.at(i + 1).s[0]) && eat("new")) {
      n.op = "call";
      n.s = "$new." + id();
      arguments(n);
    } else if (eat("{")) {
      n.op = "dict";
      if (!eat("}")) {
        do {
          n.a.push_back(expr());
          need(":");
          n.a.push_back(expr());
        } while (eat(","));
        need("}");
      }
    } else if (eat("(")) {
      n = expr();
      need(")");
    } else if (eat("!") || eat("-") || eat("~")) {
      if (s == "-" && peek() == "9223372036854775808") {
        take();
        n.s = "-9223372036854775808";
      } else {
        n.op = "un";
        n.a = {expr(12)};
      }
    } else if ((alpha(s[0]) && s != "true" && s != "false") || s == "[") {
      bool arr = eat("[");
      if (!arr)
        id();
      n.op = "get";
      if (arr || eat("(")) {
        n.op = arr ? "array" : "call";
        string end = arr ? "]" : ")";
        if (!eat(end)) {
          do
            n.a.push_back(expr());
          while (eat(","));
          need(end);
        }
      }
    } else {
      if (!isdigit((unsigned char)s[0]) && s[0] != '"' && s != "true" &&
          s != "false")
        fail("expected expression");
      take();
    }
    int chain = 0;
    while (true) {
      if (++chain > 256)
        fail("expression too long");
      s = peek();
      if (eat(".")) {
        auto name = id();
        Node member(peek() == "(" ? "method" : "field", name);
        member.a.push_back(std::move(n));
        if (member.op == "method")
          arguments(member);
        n = std::move(member);
      } else if (eat("[")) {
        n = Node("index", "", {n, expr()});
        need("]");
      } else if (eat("++") || eat("--"))
        n = Node("set", s, {n, Node("lit", "1")});
      else if (int p = prec(s); p >= minp) {
        take();
        Node b(p == 1 ? "set" : "bin", s);
        b.a.push_back(std::move(n));
        b.a.push_back(expr(p + (p != 1)));
        n = std::move(b);
      } else
        return n;
    }
  }
  Node simple() {
    string s = peek();
    if (eat("let") || eat("const")) {
      Node n(s, id());
      if (eat(":"))
        n.type = type();
      need("=");
      n.a = {expr()};
      return n;
    }
    return Node("drop", "", {expr()});
  }
  Node stmt() {
    Guard g(depth);
    auto s = peek();
    Node n(s);
    if (eat("try")) {
      if (peek() != "{")
        fail("expected try block");
      n.a.push_back(stmt());
      need("catch");
      need("(");
      n.s = id();
      need(")");
      if (peek() != "{")
        fail("expected catch block");
      n.a.push_back(stmt());
    } else if (eat("throw")) {
      n.a.push_back(expr());
      need(";");
    } else if (eat("{")) {
      n.op = "block";
      while (!eat("}"))
        n.a.push_back(stmt());
    } else if (eat("if") || eat("while")) {
      need("(");
      n.a = {expr()};
      need(")");
      n.a.push_back(stmt());
      if (s == "if" && eat("else"))
        n.a.push_back(stmt());
    } else if (eat("for")) {
      need("(");
      n.a = {simple()};
      need(";");
      n.a.push_back(expr());
      need(";");
      n.a.emplace_back("drop", "", vector<Node>{expr()});
      need(")");
      n.a.push_back(stmt());
    } else {
      if (eat("return")) {
        if (peek() != ";")
          n.a = {expr()};
      } else if (!eat("break") && !eat("continue"))
        n = simple();
      need(";");
    }
    return n;
  }
  Node function(bool method) {
    Node f("fn", id());
    need("(");
    if (!eat(")")) {
      do {
        Node arg("arg", id());
        need(":");
        arg.type = type();
        f.a.push_back(arg);
      } while (eat(","));
      need(")");
    }
    if (method && f.s == "constructor" && peek() == "{")
      f.type = "void";
    else {
      need("->");
      f.type = type();
    }
    if (peek() != "{")
      fail("expected function body");
    f.a.push_back(stmt());
    return f;
  }
  Node program(vector<Error> *issues = nullptr) {
    phase = "E0201 parser";
    Node root("block");
    while (!peek().empty()) {
      auto start = i;
      try {
        if (peek() == "class" && alpha(v.at(i + 1).s[0]) && eat("class")) {
          Node c("class", id());
          if (eat("extends"))
            c.type = id();
          need("{");
          while (!eat("}")) {
            bool hidden = eat("private"), shared = eat("static");
            if (eat("let")) {
              Node field("field", id());
              need(":");
              field.type = type();
              if (shared) {
                need("=");
                field.a.push_back(expr());
              }
              need(";");
              c.a.push_back(std::move(field));
            } else {
              need("fn");
              c.a.push_back(function(true));
            }
            auto &member = c.a.back();
            member.hidden = hidden;
            member.shared = shared;
            member.owner = c.s;
          }
          root.a.push_back(std::move(c));
        } else if (eat("fn"))
          root.a.push_back(function(false));
        else
          root.a.push_back(stmt());
      } catch (const Error &e) {
        if (!issues)
          throw;
        issues->push_back(e);
        if (issues->size() == 20)
          break;
        // Resume after a statement boundary, or at a fresh top-level
        // declaration.
        if (i == start)
          take();
        while (!peek().empty()) {
          if (eat(";") || eat("}"))
            break;
          if (peek() == "fn" || peek() == "let" || peek() == "const")
            break;
          take();
        }
      }
    }
    return root;
  }
};
} // namespace aadi
