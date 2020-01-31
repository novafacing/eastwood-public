#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 11C was violated
bool execute_test_11C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_11_C) {
      return true;
    }
  }

  return false;
}

TEST(ElevenCTest, SimpleCorrect) {
  std::string filepath = "./11C_testfile_0.c";

  EXPECT_FALSE(execute_test_11C(filepath));
}

TEST(ElevenCTest, ComplexCorrect) {
  std::string filepath = "./11C_testfile_1.c";

  EXPECT_FALSE(execute_test_11C(filepath));
}

TEST(ElevenCTest, InitializerIncorrect) {
  std::string filepath = "./11C_testfile_2.c";
  
  EXPECT_TRUE(execute_test_11C(filepath));
}

TEST(ElevenCTest, AssignmentIncorrect) {
  std::string filepath = "./11C_testfile_3.c";

  EXPECT_TRUE(execute_test_11C(filepath));
}

TEST(ElevenCTest, IfIncorrect) {
  std::string filepath = "./11C_testfile_4.c";

  EXPECT_TRUE(execute_test_11C(filepath));
}

TEST(ElevenCTest, WhileIncorrect) {
  std::string filepath = "./11C_testfile_5.c";

  EXPECT_TRUE(execute_test_11C(filepath));
}
}  // namespace
