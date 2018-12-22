#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 3C was violated
bool execute_test_3C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_C) {
      return true;
    }
  }

  return false;
}

TEST(ThreeCTest, SimpleCorrect) {
  std::string filepath = "./3C_testfile_0.c";

  EXPECT_FALSE(execute_test_3C(filepath));
}

TEST(ThreeCTest, ComplexCorrect) {
  std::string filepath = "./3C_testfile_1.c";

  EXPECT_FALSE(execute_test_3C(filepath));
}

TEST(ThreeCTest, SemiColonIncorrect) {
  std::string filepath = "./3C_testfile_2.c";
  
  EXPECT_TRUE(execute_test_3C(filepath));
}

TEST(ThreeCTest, CommaIncorrect) {
  std::string filepath = "./3C_testfile_3.c";

  EXPECT_TRUE(execute_test_3C(filepath));
}

TEST(ThreeCTest, CommaExpressionIncorrect) {
  std::string filepath = "./3C_testfile_4.c";

  EXPECT_TRUE(execute_test_3C(filepath));
}

}  // namespace
