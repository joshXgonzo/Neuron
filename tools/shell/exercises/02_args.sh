#!/usr/bin/env bash

#
# This script will print each arguments in brackets!
# Flow:
# if there are any arguements: print out each one in brackets ["arg1"]
# If there are no arguments, print out a usage message:
# Usage: ./02_args [args1] [arg2]...
#

print_usage() {
  echo "Usage: $0 [arg1] [arg2] .. [argN]"
}

print_arguments() {
  for arg in "$@"; do
    echo "[$arg]"
  done
}

main() {
  echo "Arguments passed: $#"
  if [ $# -gt 0 ]; then
    print_arguments "$@"
  else
    print_usage
  fi
}

main "$@"
