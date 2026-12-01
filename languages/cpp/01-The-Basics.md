# The Basics

This introductory chapter covers key concepts one must know to be successful in writing cpp. This particular documentation will notate *new* things which are different from C which was added to Cpp, effectively skipping over too much review from the book *A Tour of Cpp: Second Edition, "Bjarne Stroustrup"*.

## ISO C++ Standard

The standard defines two kinds of entities: the *core language features* (types), and the *standard library components* (containers).

This language is **statically typed** meaning that the type of every entity must be known to the compiler at its point of use.

## An evolved `Hello World!`

The main differences here from the C's Hello World program is the notion of **name spaces**. Name spaces are a mechanism which C++ uses to denote that "some declarations belong together and that their names shouldn't clash with other names, "*A Tour of Cpp*", Sroustrup. We will be going into this in further detail in future readings.

Other Notes:

- Functions can belong to specific classes, if this is the case, the class also belongs in the function type
  - `char& String::operator[](int index)`
  - This is a member function belonging to the String class
- Function definition can have arguments including the name, or just the type of the argument
  - `void function_1 (double)`
  - `void function_2 (double var)`
- If two functions are declared with the same name, the *compiler* will invoke that which is the most appropriate for the call (generic programming)
  - If the argument in the call is ambiguous to the compiler, the compiler gives an error

`<<`: This is the 'put to' operator

### Initialization

There are multiple ways to initialize objects in C++, but for this reason we will stick to some guidance:

If intializing an object other than the fundamental types, use the syntax:

` <type> <obj_name> = {value}`

