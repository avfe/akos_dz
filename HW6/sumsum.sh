#!/bin/sh

sum()
{
    result=0

    for value in "$@"; do
        result=$(expr "$result" + "$value" 2>/dev/null) || return 0
    done

    return "$result"
}

IFS= read -r first_line
IFS= read -r second_line

sum $first_line 2>/dev/null
first_sum=$?

sum $second_line 2>/dev/null
second_sum=$?

if [ "$first_sum" -eq "$second_sum" ]; then
    printf "Equal\n"
else
    printf "Not equal\n"
fi
