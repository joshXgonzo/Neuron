# Scope, Lifetime, and Constants

**Reading:**
*A Tour of C++, Ch. 1.5-1.6*
*C++ Core Guidelines Con. 1-5*

## Scopes

### Local Scope

**Local scope**: A name declared in a function or a lambda that extends from its point of declaration to the end of the block in which its declaration occurs

### Class Scope

**Class scope**: *member name* or class member name, if it is defined in a class, outside any function, lambda, or `enum class`. Its scope is extended from the opening `{` of its enclosing declaration to the end of that declaration

### Namespace Scope

**Namespace scope**: A name is a *namespace member name* if it is defined in a namespace outside any function, lambda, class, or `enum class`. The scope extends from point of declaration to the end of its namespace

- A name not declared in any other construct is a **global name** and is in the **global namespace**

There also exists objects without names, such as temporaries and objects created with `new`

"An object must be constructed (initialized) before it is used and will be destroyed at the end of its scope. For a namespace object, the point of destruction is at the end of the program. For a member, the point of destruction is determined by the point of destruction of the object of witch it is a member. An object created by `new` lives until destroyed by `delete`", *A Tour of C++: Ch. 1.5".

Overall, a few new things here:

1. If an object is created by `new` it is unnamed
2. You can define namespace member names inside of namespaces, which were not in the C standard
3. Names inside classes are reffered to as *member names*
4. Names inside of a Local scope are reffered to as *local names*

## Constants

Like C, there are notions of immutabilty on variables, but through two different methodologies:

### `const`

This is primarily used to specify interfaces so data can be passed by references and pointers with a "promise" that the value will be modified. This is enforced by the compiler and the value of `const` can be calculated at run time

### `constexpr`

"To be evaluated at compile time"
This is used primarily to specify constants, allow replacement of data in ROM, and for performance. The value of `constexpr` *must* be calcuated by the compiler.

For a function to be usable to define an object with `constexpr`, it bust me defined with `constexpr`:

`const expr double square (double x) { return x*x; }`

### `constexpr` on a function

`constexpr int square (int x) { return x * x; }`

Here, it means the function *can* run at compile time, but doesn't *need* to run at compile time. The true action depends on how the function is called: 

```cpp
constexpr int a = square(4); // context requires a constant -> evalued at compile time so the argument MUST be a constant expression

int n = read_port()
int b = square(n); // fine, an ordinary runtime call, same function
```

**If you are using the result where a constant expression is required, every argument must be a constant expression too.**

- initializing a `constexpr` variable, an array bound, a template argument, a `case` label, and `static_assert`

A `constexpr` function can be used for non-constant arguments, but when that is done the result is not a constant expression. This in place to mitigate duplication of essentially the same function, with with and without `constexpr`

These `constexpr` functions can not modify non-local variables, should be short and sweet, and only use information it is passed through its arguments.

`constexpr` is required in these cases:

- array bounds
- case labels
- template value arguements
- constants declared using `constexpr`

## C++ Core Guidelines: Con 1-5

### Con.1: By default, make object immutable

**Why**: immutable objects are better to reason with, so make object only non-`const` when there is a need to change their value. This prevents accidental or hard-to-notice change of value

**Exceptions**: A local variable returned by value and is cheaper to move than copy should not be declared `const` as it can force an unnessary copy.
```cpp
std::vector<int> f(int i) {
  std::vector<int> v{ i, i, i }; // const not needed
  return v;
}
```

Function parameter passed by value are rarely mutated, but also rarely declared `const`. Don't enforce this rule for function parameters

`void g (const int i) { ... } // pedantic`


**Enforcement**: Flag non-`const` variable that are not modified (except for parameters to avoid many false positives and returned local variables)

### Con.2: By default, make member functions `const`

**Why:** Member functions should be marked `const` unless it changes the object's observable state. This gives a more precise statement of design intent, better readability, more errors caught by the compiler, and gives more optimization opportunity.

It is inherently bad to pass a pointer or reference to non-`const`, unless you are explicitly modifying that object. A reader of the code must assume that a function takes takes a "plain" `T*` or `T&` will modify that object reffered to.

**Note**: `const` on a member function means that it will not change the object that the function was called on
**Note**: `mutable` makes an exception for one member. `mutable string string_val;` tells the compiler that this member may be modified even when the object is `const`. This is due to the difference between the **bitwise const** and **logical const**

- Bitwise const: not a single byte of the object changes
- Logical const: the value the caller can observe doesn't change

This is alike to `static` in C, where having a variable insdie a function that caches an expensive result.

**Note:** "constness is not transitive"
A `const` member function can't repoint a pointer member, but it **can** write through it. Essentially this means that const-ness ensures the address doesn't change, but not that it cannot be written to.

**Enforcement:** Flag a member function that is not marked `const`, but that does not perform a non-`const` operation on any data member

### Con.3: By default, pass pointers and references to `const`s

**Reason**: Doing this avoids a function unexpectedly changing the value

**Enforcement:**

- Flag a function that does not modify an object passed by a pointer or reference to non-`const`
- Flag a function that (using a cast) modifies an object passed by a pointer or reference to `const`

### Con.4: Use `const` to define objects with values that do not change after construction

**Reason:** Prevent surprises from unexpectedly changed object values
**Enforcement**: Flag unmodified non-`const` variables

### Con.5: Use `constexpr` for values that can be computed at compile time

**Reason**: Better performance, better compile-time checking, guaranteed compile-time evaluation, no possibility of race conditions

**Enforcement**: Flag `const` definitions with constant expression initializers
