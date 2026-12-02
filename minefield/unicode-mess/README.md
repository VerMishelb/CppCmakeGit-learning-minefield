All tests were made on Windows 10 22H2, Windows 11 24H2 and Windows 7 SP1 with all possible updates installed.
All systems were set up to use Russian language, therefore ANSI Codepage (ACP) is Windows-1251, and the OEM codepage is 866.
The UTF-8 support checkmark that's available in language settings of Windows 10-11 was not enabled (manifest forces exactly that).

- `m` — manifest (see `src/Test.exe.manifest`) with [activeCodePage](https://learn.microsoft.com/en-us/windows/win32/sbscs/application-manifests#activecodepage) set. Makes thread CP (`argv[]`) UTF-8 instead of ACP (1251), but only on Windows 10 1903+.
- `l` — locale: 
```cpp
std::locale::global(std::locale(".utf-8"))
std::setlocale(LC_ALL, ".utf-8") // ↑ This also does ← this behind the scenes:
```
- `s` — `SetConsole[Output]CP`. `SetConsoleCP(GetACP())` turns OEM to ANSI (866 to 1251).

The following is an equivalent of running `chcp 65001` manually in the terminal before running the application:
```cpp
SetConsoleCP(CP_UTF8);
SetConsoleOutputCP(CP_UTF8);
```
Setting console _input_ CP to UTF-8 only works correctly in Windows Terminal (`wt`, the new CMD from Windows Store).

|manifest|setlocale|chcp|Data codepage|ConsoleCP|Win 7                                                                      |Win 10+ cmd           |Win 10+ wt   |
|--------|---------|----|-------------|---------|---------------------------------------------------------------------------|----------------------|-------------|
|❌      |❌      |❌  |UTF-8        |866      |Output is ╤Б╨╗╨╛╨╝╨░╨╜ ╨▓╨╛╤В ╤В╨░╨║                                       |=Win7                  |=Win7        |
|❌      |✔       |❌  |UTF-8        |866      |Only characters from your ANSI codepage are displayed. The rest are '?'s.  |UTF-8 output works.    |=cmd         |
|❌      |❌      |✔   |UTF-8        |65001    |Non-ASCII characters kill cout (badbit). Consolas font is a must (?).      |UTF-8 output works. Input turns into NULLs.   |Input works. |
|❌      |✔       |✔   |UTF-8        |65001    |Non-ASCII characters kill cout (badbit). Consolas font is a must.          |=Win7                  |Input works. |
|✔       |❌      |❌  |UTF-8        |866      |    |`argv` is in UTF-8 instead of 1251. Other than that these are identical to aforementioned tests. |             |
|✔       |✔       |❌  |UTF-8        |866      |                                                                           |                       |             |
|✔       |❌      |✔   |UTF-8        |65001    |                                                                           |                       |Input works. |
|✔       |✔       |✔   |UTF-8        |65001    |                                                                           |                       |Input works. |

**NOTE:**  
Printing (using std::print or fmt::print) 1251/UTF-8 characters while:
1. Using classic CMD;
2. setlocale/chcp is active;
3. Consolas has been set AFTER the app itself was started (by right clicking the title bar after launching it with double-click, or by starting it from a manually launched CMD),

will **crash Visual C++ Runtime** ("Abort has been called" error).
If you wrap that into `try {} catch ()`, the resulting error is `A device attached to the system is not functioning`.
If you use std::cout, you get badbit set instead, which is also not great but at least not it's not runtime-deadly.

A relatively easy way to solve that is either to ask people to set it before proceeding (which is hard to enforce) or by manually overriding the console font with this code:
```cpp
HANDLE hcsb = CreateFileA("CONOUT$", GENERIC_WRITE | GENERIC_READ,
                              FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
CONSOLE_FONT_INFOEX cfi = { sizeof(cfi) };
cfi.nFont = 0;
cfi.dwFontSize.X = 0;
cfi.dwFontSize.Y = 14;
cfi.FontFamily = FF_DONTCARE;
cfi.FontWeight = 700; // 400 regular, 700 Semibold (closer to what 8x12 bitmap is, visually)
memset(cfi.FaceName, 0, sizeof(cfi.FaceName));
wcscpy(cfi.FaceName, L"Consolas");

if (!SetCurrentConsoleFontEx(hcsb, FALSE, &cfi)) {
    miniprintlocln();
    return 1;
}
```

**About std::cout.imbue(std::locale()):**  
Somewhere in the depths of C++ committee, probably around the same room where they came up with unholy `u8string`s, a decision was made that `std::locale` should store the thousands separator as a single `char` or `wchar`, depending on the system.
It doesn't look bad at the first glance, but consider that in my locale, `ru_RU`, the thousands separator is a no-break space (e.g. "65'001" is "65 001" instead). A no-break space is `U+00A0` **in Unicode**. Setting the locale to ".UTF8", however, sets that character to `0xC2`.
Why? Because that's a 2 byte code point! A UTF-8 encoded no-break space is `C2 A0`. It requires two bytes. As the locale thing only uses a single char, **it is impossible to store this using C++ standard library locale facilities.** If anyone can prove me wrong on this one, please do, it'd be very cool to solve this.  
In fact, this locale change was the first thing that caused me a VC++ runtime crash AND a dead cout with badbit set when I tried to print out the current codepage (it was 65�001).

**Why we need setlocale(LC_ALL, ".UTF8") anyway:**  
Since Windows 10 1803, 10.0.17134.0, UCRT supports UTF-8. This means that all C runtime functions can now expect and work with UTF-8. This includes `A` WinAPI functions (e.g. `CreateFileA`), `mbtowcs`, `mkdir` and other cool stuff, and you DON'T need to change ACP to make these work. LC_CTYPE should also work.

# Things to check
* How exactly the behaviour of cout, printf and print differs from each other under all tests and systems.
* What affects A functions. It's probably the manifest but I am not sure whether setlocale would work with statically linked UCRT, Windows 7 and A fuctions.
___
Links:
* [setlocale(LC_ALL, ".UTF8")](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/setlocale-wsetlocale?view=msvc-170)
* [Microsoft encouraging people to use UTF-8 despite them not implementing it for millenia](https://learn.microsoft.com/en-us/windows/apps/design/globalizing/use-utf8-code-page)
* [Manifest, activeCodePage](https://learn.microsoft.com/en-us/windows/win32/sbscs/application-manifests#activecodepage)
