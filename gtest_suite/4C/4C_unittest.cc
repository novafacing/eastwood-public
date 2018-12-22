#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 4C was violated
bool execute_test_4C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_4_C) {
      return true;
    }
  }

  return false;
}

TEST(FourCTest, Correct) {
  std::string filepath = "./4C_testfile_0.c";

  EXPECT_FALSE(execute_test_4C(filepath));
}

TEST(FourCTest, Incorrect) {
  std::string filepath = "./4C_testfile_1.c";

  EXPECT_FALSE(execute_test_4C(filepath));
}

}  // namespace
