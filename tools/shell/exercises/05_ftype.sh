#!/usr/bin/env bash

#
# This program reports the file type as file, directory, simlink, or missing!
#


print_usage() {
  echo "Usage: $0 <file_to_check>" >&2
  exit 1 
}

check_args() {
  if [[ $# -eq 0 ]]; then 
    print_usage
  fi
}

print_file_type() {
  local path=$1
  if   [[ -L $path ]]; then echo "$path  is a symlink!"
  elif [[ -f $path ]]; then echo "$path is a file!"
  elif [[ -d $path ]]; then echo "$path is a directory!"
  elif [[ -e $path ]]; then echo "$path other (device, fifo, socket...)"
  else 
    echo "$path does not exist" >&2
    return 1
  fi 
}

main() {
  check_args "$@"

  for arg in "$@"; do
    print_file_type "$arg"
  done
  exit 0;
}


main "$@"