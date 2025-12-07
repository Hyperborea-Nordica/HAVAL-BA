## HAVAL CLI (from Schneier-era C sources)

This repository provides a tiny Windows-friendly command-line utility that computes HAVAL message digests using Paulo Barreto's public-domain C implementation included in Bruce Schneier's "Applied Cryptography"-era code.

Contents:
- `haval.c`, `haval.h`: HAVAL hash function implementation (public domain).
- `haval_cli.c`: Small CLI wrapper to hash stdin or files.
- `Makefile`: Simple build file for GCC (MinGW or POSIX).
- `readme.txt`: Original note from the source drop (if present).

### What is HAVAL?
HAVAL is a one-way hash function with variable output sizes (128/160/192/224/256 bits) and variable passes (3/4/5). It is not encryption and does not support decryption.

### Build
Requires GCC. On Windows, use MinGW or a GCC provided by MSYS2.

```
make
```

This produces the `haval` executable in the same directory.

### Usage
```
haval [-p 3|4|5] [-l 128|160|192|224|256] [file ...]
```
- `-p`: number of passes (default: 3)
- `-l`: digest length in bits (default: 256)
- If no files are provided, data is read from stdin.

Examples:
```
echo -n "abc" | ./haval -p 3 -l 256
./haval -p 5 -l 160 file.bin
./haval -l 128 file1.txt file2.txt
```

### Known test vectors
The original source contains self-tests under `SELF_TESTING`. With the CLI, you can approximate a few by hashing exact byte strings (beware of trailing newlines on Windows shells):

Expected (from `haval.c` comments):
- HAVAL(3,128, "") = C68F39913F901F3DDF44C707357A7D70
- HAVAL(4,128, "") = EE6BBF4D6A46A679B3A856C88538BB98
- HAVAL(5,128, "") = 184B8482A0C050DCA54B59C7F05BF5DD

To reproduce with the CLI, you must feed an empty input (no bytes), which produces the same hash:
```
type NUL | ./haval -p 3 -l 128   # Windows cmd
Get-Content -AsByteStream $null | ./haval -p 3 -l 128  # PowerShell alternative
```

Note: Other vectors in the source include exact strings like "a", "HAVAL", etc. When testing on Windows, ensure no newline is appended; in PowerShell use:
```
pwsh -NoProfile -Command "$s=[System.Text.Encoding]::ASCII.GetBytes('a'); [Console]::OpenStandardOutput().Write($s,0,$s.Length)" | ./haval -p 3 -l 160
```

For a simpler path, see QUICKSTART.md for step-by-step Windows-friendly commands.

### License
`haval.c` and `haval.h` are public domain by Paulo S.L.M. Barreto and include a permissive warranty disclaimer in the header. The `haval_cli.c` wrapper and build files in this repo are released into the public domain as well. If your organization requires a license file, treat this as public domain/CC0.


