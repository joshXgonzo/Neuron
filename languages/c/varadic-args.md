## Varadic arguments

# Description
A varadic function is a function which takes a variable number of arguments. In C, this is usually represented through the `...` symbol in a function parameter. 

# Usage
We will describe how to use this varadic functions in C, by inspection of a `printf` implementation. 
`Printf()` must take multiple arguments depending on what is to be displayed and be represented as functions.
For example: 
`printf("%s, welcome! Today's date is: %s, "Bob", date)`

Here, there are two variables which must be passed into `printf()`, so we will use varadic functions in the implementation of printf to do so. 

First, the calling function must initialize the `va_list` variable, which is used by the macros `va_start()` and `va_arg()`, and `va_end()`. This is passed to the macro `va_start()`, which takes the `va_list` as well as `last`, which is the variable that holds the last argument before the argument list, which in this case is `fmt`.

To retrieve the arguments in the list, we use `va_arg()`, that takes the list of arguments as well as their type. Each call to this macro modifies the list so the next call returns the next argument. 

Finally, once all arguments are retrieved, then we use `va_end()` on this. 

```c

#include "debug.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

void print_int (int num) {
  int i = 0;
  char buf[12];
  do {
    buf[i] = num % 10 + '0';
    num /= 10;
    i++;
  } while (num > 0);
  while (i > 0) 
    fputc(buf[--i], stdout);
}

int my_printf (const char* fmt,...) {
  va_list argp;
  va_start(argp, fmt);

  for (int i = 0; fmt[i] != '\0'; i++) {
      if (fmt[i] != '%') {
        continue;
      }
      i++;
    switch (fmt[i]) {
      case '\0':
        break;
      case 'd':
        print_int(va_arg(argp, int));
        printf("This is a integer type!\n");
        break;
      default:
        printf("This is the default case!\n");
      }
  }
  va_end(argp);
  return 0;
}

int main(int argc, char* argv[]) {
  my_printf("%d", 10);
  return 0;
}


  

```

