#line 2 "magnum_opus.cpp"

/*
C++ UTF-8 magnum opus

A set of platform-dependant (mostly windows) functions to receive and send UTF-8
(char, not char8_t) encoded strings to and from the system.
*/

#include <cstdio>
#include <memory>
#ifdef _WIN32
#define NOMINMAX
#include "minidebug.h"
#include <windows.h>
#include <winnt.h>

#endif

#include <clocale>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <print>
#include <vector>

void WindowsUtf8Fix() {
  // This makes most of ansi <-> utf-16 use UTF-8, but this only works when the
  // modern ucrt is used. For Windows 7 it must be compiled statically.
  std::setlocale(LC_CTYPE, ".UTF8");
  SetConsoleOutputCP(CP_UTF8);
}

std::vector<std::string> WindowsGetArgvVec(int argc) {
  LPWSTR cmd_line_w = GetCommandLineW();
  LPWSTR *argvw = CommandLineToArgvW(cmd_line_w, &argc);
  auto u8loc = _create_locale(LC_CTYPE, ".UTF8");
  std::vector<std::string> argvu{(size_t)argc};
  for (int i = 0; i < argc; i++) {
    size_t utfarg_size{0}; // = wcstombs(NULL, argvw[i], 0);
    _wcstombs_s_l(&utfarg_size, nullptr, 0, argvw[i], 0, u8loc);
    argvu[i].resize(utfarg_size);
    _wcstombs_s_l(nullptr, argvu[i].data(), utfarg_size, argvw[i], utfarg_size,
                  u8loc);
  }
  _free_locale(u8loc);
  LocalFree(argvw);
  return argvu;
}

char **WindowsGetArgv(int argc) {
  LPWSTR cmd_line_w = GetCommandLineW(); // Should not be free-ed.
  LPWSTR *argvw = CommandLineToArgvW(cmd_line_w, &argc); // LocalFree
  auto u8loc = _create_locale(LC_CTYPE, ".UTF8");        // _free_locale
  char **argvu = new char *[argc]{};
  for (int i = 0; i < argc; i++) {
    size_t utfarg_size{0};
    _wcstombs_s_l(&utfarg_size, nullptr, 0, argvw[i], 0, u8loc);
    argvu[i] = new char[utfarg_size + 1]{};
    _wcstombs_s_l(nullptr, argvu[i], utfarg_size, argvw[i], utfarg_size, u8loc);
    miniprintvalloc("{}, {}\n", argvu[i], i);
  }
  _free_locale(u8loc);
  LocalFree(argvw);
  return argvu;
}

inline void WindowsFreeArgv(int argc, char **argv) {
  for (int i = 0; i < argc; i++)
    delete[] argv[i];
  delete[] argv;
}

void PrintArgs(int argc, const std::vector<std::string> &argv) {
  for (int i = 0; i < argc; i++) {
    std::println("argv[{}] = \'{}\' ({} B)", i, argv[i], argv[i].size());
  }
}

void PrintArgs(int argc, char **argv) {
  for (int i = 0; i < argc; i++) {
    std::println("argv[{}] cstr = \'{}\' ({} B w/o null)", i, argv[i],
                 std::strlen(argv[i]));
  }
}

int main(int argc, char **) {
  try {
    WindowsUtf8Fix();
    std::println("{}", "Starting.");
    auto argv = WindowsGetArgvVec(argc);
    auto argvc = WindowsGetArgv(argc);
    std::println("{}", "Кириллица.");
    PrintArgs(argc, argv);
    PrintArgs(argc, argvc);
    std::println("{}", "Enter to exit.");
    auto c = std::getchar();
    WindowsFreeArgv(argc, argvc);
  } catch (const std::exception &e) {
    std::println("Error: {}", e.what());
  }
  return 0;
}