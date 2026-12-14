#pragma once

#ifdef WIN32
    #define NOMINMAX
    #include <ShlObj.h>
    #include <windows.h>
#endif // WIN32

#if !defined(__PRETTY_FUNCTION__) && !defined(__GNUC__)
    #define __PRETTY_FUNCTION__ __FUNCSIG__
#endif

#include <vector>
#include <string>
#include <string_view>

namespace osfs {

std::string              WideToUTF8(std::wstring_view const &wstr);
std::vector<std::string> argv(int argc);
std::string              getenv(std::string const &envvar);
std::wstring             UTF8ToWide(std::string_view const &str);

/**
 @brief A struct of L"name" and L"*.type1;*.type2".

 I will have to replace this with something custom in case I want to cover Linux
 in the future.
*/
typedef _COMDLG_FILTERSPEC OpenFileFilter;

std::string ShowOpenFileDialogue(char const           *title,
                                 OpenFileFilter const *filter,
                                 unsigned int          filter_size,
                                 bool                  folders = false);
std::string ShowSaveFileDialogue(char const           *title,
                                 char const           *file_name,
                                 OpenFileFilter const *filter,
                                 unsigned int          filter_size);

bool OverrideCmdFont(std::string_view const &face_name = "Consolas",
                     short                   size_y = 16,
                     short                   size_x = 0,
                     bool                    semibold = true);
std::string GetWinAPIErrorString(DWORD err_code);
bool FontCrashTest();
} // namespace osfs