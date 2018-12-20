#!/bin/zsh

ending='_test'
for dir in */; do
  [ -d "$dir" ] || break
  cd $dir
  "./${dir%?}$ending"
  cd ..
  echo "\n"
done
