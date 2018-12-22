#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 5E was violated
bool execute_test_5E(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_5_E) {
      return true;
    }
  }

  return false;
}

TEST(FiveETest, Correct) {
  std::string filepath = "./5E_testfile_0.c";

  EXPECT_FALSE(execute_test_5E(filepath));
}

TEST(FiveETest, NoSpaceAboveOrBelow) {
  std::string filepath = "./5E_testfile_1.c";

  EXPECT_TRUE(execute_test_5E(filepath));
}

TEST(FiveETest, NoSpaceAbove) {
  std::string filepath = "./5E_testfile_2.c";
  
  EXPECT_TRUE(execute_test_5E(filepath));
}

TEST(FiveETest, NoSpaceBelow) {
  std::string filepath = "./5E_testfile_3.c";

  EXPECT_TRUE(execute_test_5E(filepath));
}

}  // namespace
