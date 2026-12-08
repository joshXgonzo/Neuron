# Parameters and Expansion Order

**Reading: 3.5.3 Bash manual: Expansion**

## Shell Parameter Expansion

Shell parameter expansion Bash Guide: [Shell Parameter Expansion](https://www.gnu.org/software/bash/manual/html_node/Shell-Parameter-Expansion.html)

All that is to know about parameter expansion is written in this guide. But, here I will note some tips and good-to-knows for this topic.

- Parameter expansion is most widely used in the expression: `${...}`

### Indirection

If the first character of the parameter starts with a `!`, and parameter is not a nameref, then it introduces **indirection**. Indirection is using the value of a parameter as the name of the variable to be expanded. 

I believe this is best described by example:

```bash
color=red
ref=color

echo $ref # color -> the value of ref
echo ${!ref} # red -> the value of the variable whose name is in ref
```

In this next example, we are picking the key variable at run time. For this, we do not know whether the `key` variable is going to be the referencing `key_prod` or `key_dev`, so we can initialize a variable for the env to update at runtime.

```bash
env="prod"
db_dev="localhost"
db_prod="10.0.0.5"

key="db_$env"     # builds the string "db_prod"
echo ${!key}      # 10.0.0.5
```

### Default and Validations: `${value:-fallback}` and `${value-fallback}` 

- the first uses a fallback if unset or empty
- the second only uses the fallback only if unset

`${value:?message}` fails with a helpful error if unset or empty

### Length and Slices

- `${#value}` gives the string length
- `${value:offset:length}` extracts a substring

### Quote expansions

- Prefer `"${value}"` 