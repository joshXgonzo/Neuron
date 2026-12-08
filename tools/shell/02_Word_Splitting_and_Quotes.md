# Quotes

Quotes can come in various different shapes and types, but here we will cover the main imporant ones which will be seen day-to-day during our bash scripting endeavour.

## Types of Quotes

- **Single Quotes**: `'...'` removes any special meaning of every character between the quotes (everything becomes a literal string)
- **Double Quotes**: `".."` Every substitution that begins with the dollar sign *$* will be substituted. Backslash escaping is also performed. No wordsplitting or file name expansion is performed
- **Backticks** `...` is the legacy command substitution syntax that was depricated in place of `$(...)`
- **Bashslash** Putting a `\` infront of a special character removes its meaning (doesn't work inside single quotes)
- **$'...'**: Contents are a single word with intepretation of backslash escape sequences
- **$"..."**: Extension copied from ksh93

## Quoting Usage

1. Preserves unescaped metacharacters

- if there exists a metacharacter inside of a word, allow it to printed as a string literal
- The quotes passed in are removed by the shell in the process called "quote removal"

2. Prevent word splitting and globbing

- If there is a string which contains any wildcard characters or whitespace, then using double quotes is vital
- "When in doubt, always quote your parameter expansions"

3. Expand Argument Lists

- Double quoting `$@` or `${array[@]}` has special meanings in Bash
  - `$@`: expands to a list of words, with each positional parameter's value being one word
  - `${array[@]}`: expands to a list of words, one per array element
  - When dealing with positional parameters or with the contents of an array as a list of words, always use the double-quoted syntax
- Double quoting `$*` `${array[*]}` results in one word, with is all the array elements concatenated with the first character of IFS between them.

## When to Quote

Rule of Thumb: Double quote every expansion.

**Omit quotes when**:

1. You are putting quotes on the right hand side of a simple scalar variable assignment
   - Ex. `foo=$bar`

2. The word following a `case` keyword
3. Inside a `[[...]]` construct, except on the right hand side of `=, =~, !=, ==`
