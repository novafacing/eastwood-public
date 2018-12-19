#!/bin/zsh

for i in *_test; do
  [ -f "$i" ] || break
  "./$i"
  echo "\n"
done
