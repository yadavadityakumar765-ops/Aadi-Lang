#pragma once
#include "parser.hpp"
#include <filesystem>
namespace aadi {
namespace fs = std::filesystem;
struct Raised : Error {
  explicit Raised(string message) : Error{aadi::pos, std::move(message)} {}
};
struct Files {
  fs::path directory;
  static constexpr size_t maxBytes = 8 * 1024 * 1024;
  fs::path resolve(const string &name) const {
    if (directory.empty())
      throw Raised("file access requires --data-dir");
    if (name.empty() || name.size() > 200 || name == "." || name == ".." ||
        name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTU"
                               "VWXYZ0123456789._-") != string::npos)
      throw Raised("expected a plain file name");
    auto path = directory / name;
    error_code ec;
    auto st = fs::symlink_status(path, ec);
    if (st.type() != fs::file_type::not_found &&
        (!fs::is_regular_file(st) || fs::hard_link_count(path, ec) != 1 || ec))
      throw Raised("unsafe file target");
    return path;
  }
  string read(const string &name) const {
    auto path = resolve(name);
    error_code ec;
    if (fs::file_size(path, ec) > maxBytes || ec)
      throw Raised("missing or oversized file: " + name);
    ifstream in(path, ios::binary);
    if (!in)
      throw Raised("cannot read " + name);
    string data(istreambuf_iterator<char>(in), {});
    if (in.bad() || data.size() > maxBytes)
      throw Raised("read failed");
    return data;
  }
  void write(const string &name, const string &data, bool append) const {
    auto path = resolve(name);
    error_code ec;
    auto size = append && fs::exists(path, ec) ? fs::file_size(path, ec) : 0;
    if (ec || size > maxBytes || data.size() > maxBytes - size)
      throw Raised("file size limit");
    ofstream out(path, ios::binary | (append ? ios::app : ios::trunc));
    out << data;
    out.close();
    if (!out)
      throw Raised("cannot write " + name);
  }
};
} // namespace aadi
