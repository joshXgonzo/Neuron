# Brackets and Braces in Bash

**Reading**:
*man bash: CONDITIONAL EXPRESSIONS*

Link: [Conditional Expressions Man Bash](https://www.gnu.org/software/bash/manual/html_node/Bash-Conditional-Expressions.html)

## Conditional Expressions

In as covered in the previous section, conditional expressions are used with the `[[` command and the test and `[` builtin commands. Expressions maybe either **unary** or **binary**, where **unary** is used to check status of files or shell variable while **binary** operators are used for string, numeric, and file attribute comparisons.

## Special Cases

In Bash, filenames are handled specially when they are used in expressions. If the OS provides the special files, Bash uses them; otherwise it emulates them internally with this behavior: If the file argument is in the form: `/dev/fd/N`, then Bash checks file descriptor `N`. If the *file* argument to one of the primaries is one of `/dev/stdin, /dev/stdout, or /dev/stderr`, Bash checks file descriptor `0, 1, 2` respectively.

When using `<, >` operators in a conditional, bash sorts these lexicographically using the current locale.

The rest of the unary and binary oparators can be shown in the HTML link above, but here is quick cheat sheet:

### Unary File Operators

| Operator | True if... |
|----------|------------|
| `-a file` | file exists (prefer `-e`; `-a` is ambiguous with the binary AND in `[`) |
| `-e file` | file exists |
| `-f file` | file exists and is a regular file |
| `-d file` | file exists and is a directory |
| `-L file` / `-h file` | file exists and is a symbolic link |
| `-b file` | file exists and is a block special file |
| `-c file` | file exists and is a character special file |
| `-p file` | file exists and is a named pipe (FIFO) |
| `-S file` | file exists and is a socket |
| `-s file` | file exists and has a size greater than zero |
| `-r file` | file exists and is readable |
| `-w file` | file exists and is writable |
| `-x file` | file exists and is executable (searchable, for directories) |
| `-u file` | file exists and its set-user-id bit is set |
| `-g file` | file exists and its set-group-id bit is set |
| `-k file` | file exists and its sticky bit is set |
| `-O file` | file exists and is owned by the effective user ID |
| `-G file` | file exists and is owned by the effective group ID |
| `-N file` | file exists and has been modified since it was last read |
| `-t fd` | file descriptor `fd` is open and refers to a terminal |

### Unary String / Variable / Option Operators

| Operator | True if... |
|----------|------------|
| `-z string` | length of string is zero |
| `-n string` / `string` | length of string is non-zero |
| `-v varname` | shell variable `varname` is set (has been assigned a value) |
| `-R varname` | shell variable `varname` is set and is a name reference |
| `-o optname` | shell option `optname` is enabled (see `set -o`) |

### Binary File Operators

| Operator | True if... |
|----------|------------|
| `file1 -ef file2` | both refer to the same device and inode (same file, e.g. hard links) |
| `file1 -nt file2` | file1 is newer (mtime) than file2, or file1 exists and file2 doesn't |
| `file1 -ot file2` | file1 is older than file2, or file2 exists and file1 doesn't |

### Binary String Operators

| Operator | True if... |
|----------|------------|
| `s1 == s2` | strings are equal (in `[[ ]]`, right side is a glob pattern unless quoted) |
| `s1 = s2` | strings are equal (POSIX form; use this inside `[ ]`) |
| `s1 != s2` | strings are not equal |
| `s1 < s2` | s1 sorts before s2 lexicographically (escape as `\<` inside `[ ]`) |
| `s1 > s2` | s1 sorts after s2 lexicographically (escape as `\>` inside `[ ]`) |
| `s1 =~ regex` | s1 matches the extended regex (`[[ ]]` only; captures go in `BASH_REMATCH`) |

### Binary Arithmetic Operators

Arguments must be integers (inside `[[ ]]` they are evaluated as arithmetic expressions).

| Operator | Meaning |
|----------|---------|
| `-eq` | equal |
| `-ne` | not equal |
| `-lt` | less than |
| `-le` | less than or equal |
| `-gt` | greater than |
| `-ge` | greater than or equal |

> Tip: for numbers, `(( a < b ))` is usually cleaner than `[[ $a -lt $b ]]`.

### Combining Expressions

| `[[ ]]` | `[ ]` / `test` | Meaning |
|---------|----------------|---------|
| `! expr` | `! expr` | negation |
| `expr1 && expr2` | `expr1 -a expr2` (or `[ e1 ] && [ e2 ]`) | logical AND |
| `expr1 \|\| expr2` | `expr1 -o expr2` (or `[ e1 ] \|\| [ e2 ]`) | logical OR |
| `( expr )` | `\( expr \)` | grouping |

> Prefer `[ e1 ] && [ e2 ]` over `-a` / `-o` inside `[ ]` — POSIX marks `-a` / `-o` as obsolescent because they parse ambiguously.
