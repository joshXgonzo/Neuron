#!/usr/bin/env bash

# This exercise is going to check if a HOST reports reachable or not,
# with the correct exit code

print_usage() {
	echo "Usage: $0 [arg] [arg2] ... [argN]" >&2
	exit 1
}

check_args() {
	if [[ $# -eq 0 ]]; then
		print_usage
	fi
}

main() {
	check_args "$@"

	for arg in "$@"; do
		if ping -c 1 -q "$arg" 2>&1 >/dev/null; then
			printf '%s is reachable\n' "$arg"
		else
			printf '%s is unreachable\n' "$arg" >&2
			return 1
		fi
	done
}

main "$@"
