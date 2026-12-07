// Exercise 03: port a C #define table to constexpr, and show what the compiler
// now catches.
//
// Build commands:
//   g++ -std=c++20 -E -P uart.cpp | tail -n 12      # preprocess only: see the
//                                                   # text the compiler gets
//   g++ -std=c++20 -Wall -Wextra -pedantic-errors -fsyntax-only uart.cpp
//                                                   # type-check only, no output
//                                                   # file; silence = success
//   g++ -std=c++20 -Wall -Wextra -pedantic-errors uart.cpp -o uart
//                                                   # compile + link (default)
//
// Stages: preprocess -> compile -> assemble -> link. #define is handled
// entirely in the preprocess stage, so the compiler never sees a macro name,
// only the text it was replaced with.

#include "uart.h"    // C original: #define table (.h = C or C/C++ shared)
#include "uart.hpp"  // C++ port: constexpr in namespace uart (.hpp = C++ only)
// Including both works because the C++ names are kBase, kTimeoutUs, ...
// inside namespace uart. If they were still ALL_CAPS (UART_BASE), the macros
// from uart.h would rewrite them as text and break the declarations.
// (Core Guidelines ES.9: reserve ALL_CAPS for macros.)

int main() {
  // --- Macro versions: text is pasted, so precedence can go wrong ---------

  // Preprocessor output: 1000000 / 1000 * 1000  ->  1,000,000 (meant 1).
  // Compiles with no warning: the compiler only sees valid arithmetic.
  int a = 1000000 / UART_TIMEOUT_US;

  // TX_RDY is parenthesized in uart.h: (1 << 5) * 4 = 128, correct.
  // RX_RDY is not: 1 << 0 * 4  ->  1 << 0  ->  1 (meant 4).
  int b = UART_STATUS_TX_RDY * 4;

  // clk isn't parenthesized in the macro:
  //   clk + off / (16 * 9600)   (meant (clk + off) / (16 * 9600))
  // TODO: clk and off must be declared before this compiles; -E alone doesn't
  // care because the preprocessor knows nothing about variables.
  int c = UART_BAUD_DIVISOR(clk + off, 9600);

  // --- constexpr version: a value, not text ------------------------------
  // kTimeoutUs is evaluated once at its declaration, so this is always
  // 1000000 / 1000000 = 1. The fix comes from using a real variable/function
  // instead of text (a plain const would also fix precedence); constexpr adds
  // the compile-time guarantee that static_assert, array sizes, and ROM data
  // need.
  int d = 1000000 / uart::kTimeoutUs;
  return 0;
}

// static_assert is a declaration, not a statement, so it's legal at file
// scope (plain code isn't, same as C). It is checked at compile time and
// generates no machine code. A passing static_assert prints NOTHING.
static_assert(1000000 / uart::kTimeoutUs == 1);

// constexpr lets the build verify the configuration: a 16550 divisor must fit
// in 16 bits (DLL/DLM registers). A macro can't promise compile-time
// evaluation, so it can't give this guarantee.
static_assert(uart::baud_divisor(48'000'000, 115200) <= 0xFFFF);

// TODO: add the macro version to see the compiler catch the bug:
//   static_assert(1000000 / UART_TIMEOUT_US == 1);   // fails: expands to
//                                                     // 1000000/1000*1000
//
// Global initializers:
//   constexpr int x = f();  // compile time, stored in the binary, no startup code
//   int y = rand();         // C++ only: dynamic init, runs BEFORE main() via
//                           // .init_array. Order across .cpp files is
//                           // unspecified, and in freestanding firmware (EDK2)
//                           // nothing may run it at all.
//   constinit int z = 0;    // C++20: mutable, but must be initialized at
//                           // compile time.
