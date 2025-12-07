## QUICKSTART (Windows, GCC)

Prerequisites:
- Windows with GCC available (e.g., MSYS2 MinGW or similar)
- PowerShell or cmd

### 1) Build
Open your GCC-enabled shell in this folder and run:
```
make
```
This creates the `haval` executable.

If `make` is unavailable, compile directly:
```
gcc -O2 -Wall -o haval haval.c haval_cli.c
```

### 2) Basic usage
```
./haval [-p 3|4|5] [-l 128|160|192|224|256] [file ...]
```
Defaults: `-p 3`, `-l 256`. Without files, reads from stdin.

Examples:
```
echo -n "abc" | ./haval
./haval -p 5 -l 160 file.bin
./haval -l 128 file1.txt file2.txt
```

### 3) Windows-safe string tests (no newline)
PowerShell appends newlines when using simple echo. Use byte-accurate writes:

- Empty string with HAVAL(3,128): expected `C68F39913F901F3DDF44C707357A7D70`
```
type NUL | ./haval -p 3 -l 128  # cmd
```

- Literal "a" with HAVAL(3,160): expected `4DA08F514A7275DBC4CECE4A347385983983A830`
```
powershell -NoProfile -Command "$b=[Text.Encoding]::ASCII.GetBytes('a'); [Console]::OpenStandardOutput().Write($b,0,$b.Length)" | ./haval -p 3 -l 160
```

- Literal "HAVAL" with HAVAL(3,192): expected `8DA26DDAB4317B392B22B638998FE65B0FBE4610D345CF89`
```
powershell -NoProfile -Command "$b=[Text.Encoding]::ASCII.GetBytes('HAVAL'); [Console]::OpenStandardOutput().Write($b,0,$b.Length)" | ./haval -p 3 -l 192
```

You can adapt the same pattern for the other vectors embedded in `haval.c` (see SELF_TESTING section).

### 4) Hash files
```
./haval -p 5 -l 256 somefile.iso
```

### 5) Clean
```
make clean
```


