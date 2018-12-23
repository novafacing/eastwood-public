#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 11A was violated
bool execute_test_11A(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_11_A) {
      return true;
    }
  }

  return false;
}

TEST(ElevenATest, SimpleCorrect) {
  std::string filepath = "./11A_testfile_0.c";

  EXPECT_FALSE(execute_test_11A(filepath));
}

TEST(ElevenATest, SimpleIncorrect) {
  std::string filepath = "./11A_testfile_1.c";

  EXPECT_TRUE(execute_test_11A(filepath));
}

TEST(ElevenATest, MixedSpaceTab) {
  std::string filepath = "./11A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_11A(filepath));
}

}  // namespace
