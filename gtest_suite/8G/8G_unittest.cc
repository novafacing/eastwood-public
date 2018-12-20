#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_8G(std::string filepath) {
  check_for_errors("./8G/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_G) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(EightGTest, SimpleCorrect) {
  std::string filepath = "./8G_testfile_0.c";

  EXPECT_FALSE(execute_test_8G(filepath));
}

TEST(EightGTest, SimpleIncorrect) {
  std::string filepath = "./8G_testfile_1.c";

  EXPECT_TRUE(execute_test_8G(filepath));
}

TEST(EightGTest, MixedIncorrect) {
  std::string filepath = "./8G_testfile_2.c";
  
  EXPECT_TRUE(execute_test_8G(filepath));
}

}  // namespace
