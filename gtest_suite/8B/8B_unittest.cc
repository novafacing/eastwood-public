#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 8B was violated
bool execute_test_8B(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_B) {
      return true;
    }
  }

  return false;
}

TEST(EightBTest, SimpleCorrect) {
  std::string filepath = "./8B_testfile_0.h";

  EXPECT_FALSE(execute_test_8B(filepath));
}

TEST(EightBTest, ComplexCorrect) {
  std::string filepath = "./8B_testfile_1.h";

  EXPECT_FALSE(execute_test_8B(filepath));
}

TEST(EightBTest, Incorrect) {
  std::string filepath = "./8B_testfile_2.h";
  
  EXPECT_TRUE(execute_test_8B(filepath));
}

TEST(EightBTest, ComplexIncorrect) {
  std::string filepath = "./8B_testfile_3.h";

  EXPECT_TRUE(execute_test_8B(filepath));
}
}  // namespace
