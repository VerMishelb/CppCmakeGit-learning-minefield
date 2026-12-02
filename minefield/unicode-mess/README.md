- `m` — manifest (see `src/Test.exe.manifest`). Makes thread CP (argv[], WinAPI ...A functions) UTF-8, but only on Windows 10 1903+.
- `l` — locale: <pre><code class="highlight-source-c++">std::locale::global(std::locale(".utf-8"))</code></pre>, also does `std::setlocale(LC_ALL, ".utf-8")`.
- `s` — SetConsole[Output]CP. SetConsoleCP(GetACP()) turns OEM to ANSI (866 to 1251).

The following is an equivalent of running `chcp 65001` manually in the terminal before running the application:
```cpp
SetConsoleCP(CP_UTF8);
SetConsoleOutputCP(CP_UTF8);
```

|manifest|setlocale|chcp|Data codepage|ConsoleCP|Win 7                                                                      |Win 10+ cmd|wt           |
|--------|---------|----|-------------|---------|---------------------------------------------------------------------------|-----------|-------------|
|-       |-        |-   |UTF-8        |866      |c                                                                          |=          |=            |
|-       |+        |-   |UTF-8        |866      |Only characters from your system codepage are displayed. The rest are '?'s.|           |             |
|-       |+        |+   |UTF-8        |65001    |Non-ASCII characters kill cout (badbit). Consolas is a must.               |           |Input works. |
|+       |-        |-   |UTF-8        |866      |c                                                                          |           |             |
|+       |+        |-   |UTF-8        |866      |c                                                                          |           |             |
|+       |+        |+   |UTF-8        |65001    |c                                                                          |           |Input works. |
|+       |-        |+   |UTF-8        |65001    |c                                                                          |           |Input works. |
|-       |-        |+   |UTF-8        |65001    |Non-ASCII characters kill cout (badbit). Consolas is a must (?).           |           |Input works. |