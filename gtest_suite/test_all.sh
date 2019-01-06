#!/bin/zsh

ending='_test'
for dir in */; do
  [ -d "$dir" ] || break

  if [ "$dir" != "gtest_include/" ]; then
    cd $dir
    "./${dir%?}$ending"
    cd ..
    echo "\n"
  fi
done
