# Google Test Suite Tutorial

GoogleTests is an open source testing software which can test C/C++ code. A *test suite* can contain one or many tests. Each test suite can contain statements which determine the expected outcome of the test, and are represented as macros such as `ASSERT_*` and `EXPECT_*`

A *test program* can contain multiple test suites. 

## Assertions
The macro `ASSERT_*` can result in *success, nonfatal failure, or fatal failure*. When there is a fatal failure, the current function aborts. 

`EXPECT_*` versions generate *nonfatal failure*, that do not abort the current function. This is usually preferred as there may be more than one error inside of a function.

When using `ASSERT_*`, it may be the case the function exits without safely exiting the function, so this may cause leaks which may or may not need to be handled by the user. 

To provide a custom failure message to the macro, use the `<<` operator or a sequence of such operators. 
Ex. `EXPECT_EQ(x[i], y[i]) << "vectors x and y differ at index" << i; `

## Creating Tests
1. Use the `TEST()` macro to define and name a test function
2. Use the various GoogleTests assertions to check values (along with any other C++ statements if desired)
3. If any assertion in the test failed (fatally or non-fatally), or if the test crashes, the entire test fails

Ex. 
```cpp
TEST(TestSuiteName, TestName) {
    ...test body ...
}
```
The first argument is the name of the test suite, second argument is the test's name within the test suite. They should not contain any (`_`). The *full_name* of the test contains both the test suite name and the test name. 


Logically related tests should be in the same test suite, so the first argument in the `TEST()` should have the same name. 

## Test Fixtures: Same data configurationf for Multiple Tests
Test fixtures allow the user to reuse the same configuration of objects for serveral different tests. 

1. Derive a class from `testing::Test`, start body with `protected:` so we can access members of the fixuter from subclasses
2. Inside of the class, declare any objects that the user plans to use
3. write a default constructor or `SetUp()` function to prepare teh objects for each test (use `override` to ensure correct spelling of `SetUp()`)
4. Write a destructor or `TearDown()` function to release resources allocated in `SetUp()`
5. define subroutines for tests to share

When using the test fixture `TEST_F()` instead of `TEST()`, it allows you to access objects and subroutines in the test fixture. GoogleTest always deletes a test fixture before it creates the next one. 

## Invoking the tests
`TEST()` and `TEST_F()` implicitly register their tests with GoogleTest, so, we do not have to re-list all the defined tests in order to run them. 

To run the tests, use the macro `RUN_ALL_TESTS()`, which returns `0` if tests are successful and `1` otherwise. 

When this macro is used:
1. Saves the state of all the google test flags
2. Creates a test fixture object for the first test
3. Initializes it via `SetUp()`
4. Runs the test on the fixture objects
5. Cleans up the fixture via `TearDown()`
6. Deletes the fixture
7. Restores the state of all GoogleTest flags
8. Repeats the proccess for the next unit test, until all tests have ran

The main() function MUST return the value of RUN_ALL_TESTS() as the return value of the `RUN_ALL_TESTS()` must be checked or compiler error will occur. 

## Writing the `main()` function
The main concern about writing the main function is the `return` must be the `RUN_ALL_TEST()`, and `testing::InitGoogleTest(&argc, argv);` function parses teh command line for GoogleTest flags, and removes all recognized flags. 



