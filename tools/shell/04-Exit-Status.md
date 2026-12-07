# Exit Status in Bash

**Reading:**
*BashGuide: Tests and Conditionals (first half)*

## Conditionals

I believe we all know what conditionals are, here though will dictate some bash-specific notes and conditional syntax.

```bash
    if list [ ;|<newline> ] then list ;|<newline>
    [ elif list [ ;|<newline> ] then list ;|<newline> ] ...
    [ else list ;|<newline> ]
    fi
```

The important thing here with bash is that the `if <condition>` must be followed with a semicolon and the word `then`, as well as the if block ends with `fi`

Following the `if` is the command list which is exected by bash, and upon completion bash will hand teh final exit code to the `if` compound to be evaluated. It is relavent to note that only the final exit code after exection of the list of commands is used to determine the branch evaluation.

## Conditional Test Commands

Here, the most common command used as a conditional is the `test` command, also known as the `[` command. They are the same command with a different name, but when you use the latter it must be superseded by  `]`. The `test` command has been depricated by `[[ and ((`. These are just regular ordinary commands, not some special `if` syntax. So, due to them being ordinary commands, it is important to take note how we are passing arguments to the command:

```bash
$ [[ Jack = Jane ]] && echo "Jack is Jane" || echo "Jack is not Jane"
Jack is not Jane
$ [[Jack = Jane ]] && echo "Jack is Jane" || echo "Jack is not Jane"
-bash: [[Jack: command not found
$[[ Jack=Jane ]] && echo "Jack is Jane" || echo "Jack is not Jane"
Jack is Jane
```

## Exit Status `?`

To check the exit status of a command, we use the the special parameter `?`. This gives us the exit code of the last foreground process that terminated. Whenever our script does something that is not desired, it is important that we exit with a non-zero exitcode.

## Control operators `&& and ||`

The first, logical **AND** and the latter logical **OR**

This is used between two commands, and shows whether the second command should be executed based on the exit comamnd of the execution of the first.

```bash
$ mkdir d && cd d
```

OR: Only executes the second command if the first failed.
AND: Only executed the second command if the first succeeded.

`!`: Negates the previous command's exit status.

Ex: We want to remove the file if the goodword is in the file and a bad word is not in a file:
`$ grep -q goodword "$file" && ! grep -q badword "$file" && rm "$file"`
Here, we want the exit status of `! grep -q badword "$file"` to be `0` so it can execute the final `rm`

To group conditionals together, we use curly braces:
`$ grep -q goodword "$file" && ! grep -q badword "$file" && { rm "$file" || echo "Couldn't delete: $file" >&2; } `

We do not have to use grouping in just conditional statements:

```bash 
{
  read firstLine
  read secondLine
  while read otherLine; do 
    something
  done
} < file 

```

Here we have `file` being redirected to a sequence of commands in a group.

```bash
# Check if we can go into appdir. If not, output an error and exit the script
cd "$appdir" || { echo "Please create the appdir and try again" >&2; exit 1; }
```

## `[[` Conditionals

A few features of what the `[[` can do:

- It can do [[pattern matching]]
  `$ [[ "$filename" = "*.png ]] && echo "$filename look like a PNG file"`

- Helps us to deal with parameter expansions

```bash
  $ [[ $me = $you ]] #fine
  $ [[ I am $me = I am $you ]] # not fine!
  -bash: conditional binary operator expected
  -bash: syntax error near 'am'

  # better:
  $ [[ " I am $me" = "I am $you" ]]
  ```

- Here, `$me` and `$you` didn't need quotes since `[[` is a special shell keyword, it parses arguments before they are expanded by Bash and does the expansion itself, taking the results as a single argument, even if it contains whitespace.
- Pattern expansion on the right hand side of a `=` is default

