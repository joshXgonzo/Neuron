# Types, Initialization, and Auto

**Reading: A Tour of C++ (ch. 1.4); Effective Modern C++ (Item 5 and 7)**

## A Tour of C++ Chapter 1.4

### Types

C++ is alike to C in that it contains both many of the standard types as well as arithmetic, comparison, and logical operators in both languages. The length of each type can be found using the `sizeof()` function, as with C. C++ also performs the type conversions between the basic types so they can be used freely, and are usually converted to use the highest precision of its operands.

### Initalization

There are a variety of notation to intialize an object in C++:

```cpp
double d1 = 2.3;
double d2 {2.3}; // '=' is optional with braces
double d3 = {2.3}; 

complex<double> z = 1; // complex number with double-precision floating-point scalars 
```

If unsure which one to use, the braces notation is widely used. Conversions that lose information are allowed and implicitly applied for C compatitbility reasons.

**NEW:** the `auto` keyword
When initializing a variable, we can use the keyword `auto` and its type will be deduced by the initalizer:

```c++
auto b = true;  // a bool
auto ch = 'x';  // a char
auto bb {true}; // a bool
```

When to use `auto`:

- definition is in a large scope where we want to make the type visible to readers of the code
- want to be explicit about a variable's range or precision (double rather than float)

This is important for generic programming where exact type of an object can be hard for the programmer to know and the type names be quite long...

## Effective Modern C++: Items 5 and 7

### Item 05: `auto`

- use of `auto`: it errors out on uninitialization as its type is deduced by its initializer
- it can represent types only known to the compiler (type deduction)

## Item 07: Initalization

In C++ the initializers `()` and `{}` have different meanings. For basic types, the braces syntax is "academic", but for user defined types, there is no **assignment** taking place.

```cpp
Widget w1; // calls default constructor
Widget w2 = w1; // not an assignment, calls copy ctor
w1 = w2; // an assignment; calls copy operator=
```

The **braced initialization** should, in theory, express everything and can be used anywhere. 

To initialize a vector:
`std:vector<int> v{1, 3, 5}; // v's initial content is 1, 3, 5`

Braces can also be used to specify default initialization values for non-static data members:

```cpp
class Widget {
  private:
    int x{0}; // x's default value is 0
    int y = 0; // y's default value is zero
    int z(0); // ERROR!
};
```

- Uncopyable objects (std::atomics), may be initialized using braces or parentheses, but not using the "=" syntax.

- With braced initialization, implicit narrowing conversions throw an error by the compiler.

- Immunity to C++'s *most vexing parse*
  - anyting which can be parsed as a declaration should be interpreted as a declaration
  - When you want to default construct an object, but instead end up declaring a function instead
Ex:

```cpp
// To call a constructor with args:
Widget w1(10); // call widget ctor with arg 10

// If you try to call a Widget constructor with zero args:
Widget w2(); // you just declared a function!

// You can't declare a function with {}, so using braces fixes this problem entirely:
Widget w3{}; // calls ctor with zero args
```

**Downsides to using braced initialization**:

- braced initializers + constructor overload resolution = mess
- `auto` keyword: type deduction changes type versus other variables using the same initalizer
- For contructor calls, parentheses and braces have the same meaning as long as `std::initalizer_list` parameters are not involved
  - If they are involved, then using braces here will have the constructor take the `std::initalizer_lists`
  