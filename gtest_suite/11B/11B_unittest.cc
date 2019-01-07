#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 11B was violated
bool execute_test_11B(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_11_B) {
      return true;
    }
  }

  return false;
}

TEST(ElevenBTest, SimpleCorrect) {
  std::string filepath = "./11B_testfile_0.c";

  EXPECT_FALSE(execute_test_11B(filepath));
}

TEST(ElevenBTest, ComplexCorrect) {
  std::string filepath = "./11B_testfile_1.c";

  EXPECT_FALSE(execute_test_11B(filepath));
}

TEST(ElevenBTest, InitializerIncorrect) {
  std::string filepath = "./11B_testfile_2.c";
  
  EXPECT_TRUE(execute_test_11B(filepath));
}

TEST(ElevenBTest, AssignmentIncorrect) {
  std::string filepath = "./11B_testfile_3.c";

  EXPECT_TRUE(execute_test_11B(filepath));
}

TEST(ElevenBTest, IfIncorrect) {
  std::string filepath = "./11B_testfile_4.c";

  EXPECT_TRUE(execute_test_11B(filepath));
}

TEST(ElevenBTest, WhileIncorrect) {
  std::string filepath = "./11B_testfile_5.c";

  EXPECT_TRUE(execute_test_11B(filepath));
}
}  // namespace
