# References and Pointers in C++

**Reading:**
*A Tour of C++: Chapter 1.7*
*Effective Modern C++ Item 8*

## C++ `for` statements

In C++ there are two different methodologies for writing the natorious `for` loop:

```c++
int v[] = { 1 ,2 ,3, 4, 5, 6 };
for (int i = 0 ; i < 5; i ++) {
  // do something
}

for (auto x : v) { // for each x in v
  cout << x << '\n'; // put to cout
}

for (auto x : {10 , 1, 43, 4, 3, 5}) {
  cout << x << '\n';
}

```

If we need to alter the object, we can use the `&` to declare a *reference to* it in a `for` loop:

```c++

for (auto& var : { 1, 3, 5, 6}) {
  var++; // add 1 to each of the elements in the array
}
```

## References in C++

A reference (`&`) is used alike a pointer, but it can be directly used to dereference a pointer. They are also well used to specify a function arguments:

```c++
void sort(vector<double>& v); // sort v (v is a vector of doubles)
```

Here, we can ensure that v is not a copy of the vector, but the actual vector we are wanting to sort. When we do not want to modify an arugment but still don't want a copy, we use a `const` reference:

```cpp
double sum(const vector<double>&) 
```

## The Null Pointer

When a pointer or reference is being used to point to an object, we must ensure it points to something first. For this, we use the `nullptr`. This is shared by all pointer types to ensure that a pointer actually points to something.

```c++
int count_x(const char* p, char x) {
  // count the number of x in p[]
  // p is assumed to point to a zero terminated array of char (or to nothing)
  if (p==nullptr) {
    return 0;
  }
  int count = 0; 
  for (; *p != 0; ++p) {
    if (*p==x) {
      count += 1;
    }
  }
  return count;
}
```

Using `nullptr` removes the confusion between the object that is null or not present is an integer, or a pointer, or other.

In the previous example, since we don't use the initializer of the `for`, we can replace with a simple while loop:

```c++
int count_x(const char* p, char x) {
  if (p==nullptr) {
    return 0;
  }

  while (*p) {
    if (*p == x) {
      count += 1;
    }
    p++;
  }
}
```

There is no notion of a *null reference* here, as references **must** be reffering to valid objects.

## When is a Pointer Still Right?

Basically, use references by default unless you need to use pointers; that is when you want to do the things that are limited when using references:

1. When you want to change the object that the pointer is pointing to
2. When you want to ensure that you can declare a pointer that points to nothing.