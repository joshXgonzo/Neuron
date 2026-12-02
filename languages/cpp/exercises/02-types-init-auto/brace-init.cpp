#include <iostream>



/**
 * 
 * This function is going to predict narrowing errors
 * for 6 brace-initalization, then compile to see those 
 * errors
 * 
 * What braces do: They error out narrowing conversions
 * 
 * What is Narrowing? 
 * - Narrowing is when we convert to a type that can't hold
 *   every value of the source type
 * 
 * 
 * Cases:
 * 1. floating --> integer 
 * 2. floating --> smaller floating (OK if value is within a range)
 * 3. integer --> floating (OK is the vlue converts exactly)
 * 4. integer --> integer that can't hold every source value (ok if value fits)
 * 5. pointer --> bool 
 * 
 * How to 
 */
int main () {

  char a = {1.0};

  int num = {1.0};

  char b = {1.23};

  // still narrowing as it converts floating point to an integer
  long c = {1.2};

  // integer to smaller integer
  bool d = {5};

  return 0;
}