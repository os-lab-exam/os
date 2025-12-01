#!/bin/bash

echo "Enter a string:"
read s

rev=$(echo "$s" | rev)

if [ "$s" = "$rev" ]; then
    echo "Palindrome"
else
    echo "Not a palindrome"
fi
