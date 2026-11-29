# Commands and arguments

## Spaces

In Bash, arugment spacing is critical as it can be the difference between you deleting a whole directory of files
or something of the like *unintentionally*.

In a command, the general practice is a follows:
`$ <command> <arg1> <arg2>`
The first being a command, then the next are arguments passed into that command.

For arguments which are **contain spaces** it is critical that we wrap it in quotations to ensure that the argument is regarded as one whole arguement versus separate words.

For example:

```bash
$ echo " This     is     a   test"`
This    is   a    test
```

`echo` here prints its argumenets to standard output, in this case the terminal. Spacing is replicated exactly from the argument passed into echo.

An example from BashGuide on a mistake for not quoting the argument that contains spaces:

```bash
$ ls                                          # There are two files in the current directory.
The secret voice in your head.mp3  secret
$ rm The secret voice in your head.mp3        # Executes rm with 6 arguments; not 1!
rm: cannot remove `The': No such file or directory
rm: cannot remove `voice': No such file or directory
rm: cannot remove `in': No such file or directory
rm: cannot remove `your': No such file or directory
rm: cannot remove `head.mp3': No such file or directory
$ ls                                          # List files in the current directory: It is still there.
The secret voice in your head.mp3             # But your file 'secret' is now gone!
```

In this case, without quoting "The secret voice in your head.mp3" `rm` regarded each word in the file to be separate, thus deleting `secret`, which was not intentional.

Instead, we should have used:
`$ rm "The secret voice in your head.mp3"`

Spacing is vital in all cases, another example:

```bash
$ [-f file ]
```

The command here is the `[-f`, with the argument being `file]` which is used for conditional statements in Bash.

The correct command separates all aruments with its white space.

## Strings

Almost all things in Bash are strings! **strings** are simply a sequence of characters that should be taken as one unit. A command is taken in as a string, and future reading shows how we can split these strings into substrings to gather useful information (string/command parsing)

## Types of Commands

There are different types of commands that Bash understands: aliases, functions, builtins, keywords, and executables.

### Aliases

An alias in bash is only used for shortening a string (one command). This cannot execute multiple commands at one time , for which we use functions.

Instead of typing the command: `$ nmap -Pn -A -osscan-limit 192.168.0.1`
We can create an alias:
`$ alias nmapp="-Pn -A -osscan-limit"`
Then use the alias: `$ nmapp 192.168.0.1`

When wanting this shortcut like behavior, the better methodology are to use functions.

### Functions

Funtions are more powerful than aliases in that they can take in arguments, create variables, and be used in scripts. We will go more in depth on functions later in this guide.

### Built-ins

Bash already contains many functions already built-in, for example , `cd`, `ls`, `pwd`. These do not need to have explicit functions definitions defined by the user for use.

### Keywords

Bash keywords are similar to built-ins in that they already come with Bash, without any explicit user work to be done. The main difference lies in the way they are used in Bash syntax, as they are parsed differently compared to functions.

Ex.

```bash
$ [ a < b] # This is using '<' operator as a redirection symbol due to `[` being a  bash builtin
$ [[ a < b ]] # Treats `<` as an a less than symbol due to `[[` being a bash keyword
```

### Executables

Executables are often referred to as external commands or applications defined by a user or other program. This is done through setting a bash variable in `PATH`. Whenever a command is envoked without a file path, Bash searches through the directories in the `PATH` variable searhing for the executable to run.

### Scripts

Bash scripts are a sequence of commands which are executed one after another. There exists commands that exist asyncrhonously, which will be discussed in a later chapter. It is quite simple to create a script. Simply make a file, and put the **interpreter directive** on the first line. This line usually comes in one of two forms when using bash: 

```bash
#!/bin/bash
#! /usr/bin/env bash
```

The `#!` tells the kernel reading the script that the interpreter is to be defined following this symbol. The first line tells the kernel to explicitly use Bash as the interpreter, while the second uses `env` to read through the `PATH` variable for an executable with the argument following the command, which in this case it is `bash`.

There is a disction between `sh` and `bash`, as they are not the same. Bash is a `sh` compatible shell, meaning it can execute most of the `sh` scripts and carry mostly the same syntax, while the opposite is not true. For this it is misleading that we add a `.sh` file extension as the we are really writing a `Bash` script, not a `sh` script.

The next thing to do is make the script into an executable. We can do this by:

```bash
$ chmod +x myscript # Makes the script file recognized as being executable 
$ ./myscript # Executes the script with a path (not using the `PATH` variable)
```

We can also pass options into the line where we defined the interpreter for various different functionalities:

```bash
#!/usr/bin/env bash -x # Adding the '-x' here enables debugging 
```
