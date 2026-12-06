#!/usr/bin/env bash

# This script is a greeter, with a default name and length check!

greeter() {
  printf 'Hello! %s\n' "$1"
}

main() {
  # Create a local variable, have the default be Joshua, else pick the first arg 
  # and set it to the name variable
  local name=${1:-Joshua}

  # the '#' symbol is used to get the length of the variable `name`
  if ((${#name} < 3)); then
    # If not greater than length 3, print to where stdout is 
    printf "Name must be atleast 3 characters long. \n" >&2
    return 1
  fi

  greeter "$name"
}

main "$@"