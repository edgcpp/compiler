// Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
// Exceptions.
// See https://edgcpp.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

// A runtime smoke test of Boost libraries built with cpfe (see build-boost),
// itself built with cpfe.  It throws an exception from inside a library, and
// runs code from several libraries that are not header-only.  Define
// SMOKE_SKIP_JSON to leave out Boost.JSON.

#include <boost/filesystem.hpp>
#ifndef SMOKE_SKIP_JSON
#include <boost/json.hpp>
#endif /* !SMOKE_SKIP_JSON */
#include <boost/regex.hpp>
#include <boost/program_options.hpp>
#include <boost/date_time/gregorian/gregorian.hpp>
#include <boost/url.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/serialization/vector.hpp>
#include <iostream>
#include <sstream>

namespace fs = boost::filesystem;
namespace po = boost::program_options;

int main(int argc, char **argv) {
  int failures = 0;
  auto check = [&](bool ok, const char *what) {
    std::cout << (ok ? "ok   " : "FAIL ") << what << "\n";
    if (!ok) ++failures;
  };

  fs::path p = fs::temp_directory_path() /
               fs::unique_path("edg_boost_smoke-%%%%-%%%%");
  bool created = fs::create_directory(p);
  check(created && fs::is_directory(p), "filesystem create_directory");
  if (created) {
    fs::remove_all(p);
  }
  try {
    fs::file_size("/definitely/not/here");
    check(false, "filesystem throws filesystem_error");
  } catch (fs::filesystem_error const &e) {
    check(true, "filesystem throws filesystem_error");
  }

#ifndef SMOKE_SKIP_JSON
  boost::json::value v = boost::json::parse(R"({"a":[1,2,3],"b":"x"})");
  check(v.at("a").as_array().size() == 3 && v.at("b").as_string() == "x",
        "json parse");
  check(boost::json::serialize(v) == R"({"a":[1,2,3],"b":"x"})",
        "json serialize");
#endif /* !SMOKE_SKIP_JSON */

  boost::regex re("(\\d+)-(\\d+)");
  boost::smatch m;
  std::string s = "abc 12-345 def";
  check(boost::regex_search(s, m, re) && m[2] == "345", "regex search");

  po::options_description desc("opts");
  desc.add_options()("n", po::value<int>()->default_value(7), "n");
  po::variables_map vm;
  const char *av[] = {"prog", "--n=42"};
  po::store(po::parse_command_line(2, av, desc), vm);
  check(vm["n"].as<int>() == 42, "program_options parse");

  boost::gregorian::date d(2026, 10, 9);
  check(boost::gregorian::to_iso_extended_string(d) == "2026-10-09" &&
        d.day_of_week() == boost::date_time::Friday, "date_time");

  auto u = boost::urls::parse_uri("https://example.com:8080/a/b?x=1#f");
  check(u && u->host() == "example.com" && u->port_number() == 8080,
        "url parse_uri");

  std::stringstream ss;
  {
    std::vector<int> out{1, 2, 3};
    boost::archive::text_oarchive oa(ss);
    oa << out;
  }
  std::vector<int> in;
  {
    boost::archive::text_iarchive ia(ss);
    ia >> in;
  }
  check(in == std::vector<int>({1, 2, 3}), "serialization round trip");

  std::cout << (failures ? "SMOKE FAILED" : "SMOKE PASSED") << "\n";
  return failures != 0;
}
