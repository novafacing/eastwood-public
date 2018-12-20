#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_12B(std::string filepath) {
  check_for_errors("./12B/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_12_B) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(TwelveBTest, SimpleCorrect) {
  std::string filepath = "./12B_testfile_0.c";

  EXPECT_FALSE(execute_test_12B(filepath));
}

TEST(TwelveBTest, GlobalIncorrect) {
  std::string filepath = "./12B_testfile_1.c";

  EXPECT_TRUE(execute_test_12B(filepath));
}

TEST(TwelveBTest, LocalIncorrect) {
  std::string filepath = "./12B_testfile_2.c";
  
  EXPECT_TRUE(execute_test_12B(filepath));
}

TEST(TwelveBTest, MixedIncorrect) {
  std::string filepath = "./12B_testfile_3.c";
  
  EXPECT_TRUE(execute_test_12B(filepath));
}

}  // namespace
