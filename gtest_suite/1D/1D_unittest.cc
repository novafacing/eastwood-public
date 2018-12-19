#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_1D(std::string filepath) {
  check_for_errors("./1D/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_1_D) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(OneDTest, SingleCorrect) {
  std::string filepath = "./1D_testfile_0.c";

  EXPECT_FALSE(execute_test_1D(filepath));
}

TEST(OneDTest, MultipleCorrect) {
  std::string filepath = "./1D_testfile_1.c";

  EXPECT_FALSE(execute_test_1D(filepath));
}

TEST(OneDTest, SingleIncorrect) {
  std::string filepath = "./1D_testfile_2.c";
  
  EXPECT_TRUE(execute_test_1D(filepath));
}

TEST(OneDTest, MultipleIncorrect) {
  std::string filepath = "./1D_testfile_3.c";

  EXPECT_TRUE(execute_test_1D(filepath));
}

TEST(OneDTest, MixedCorrectIncorrect) {
  std::string filepath = "./1D_testfile_4.c";

  EXPECT_TRUE(execute_test_1D(filepath));
}

}  // namespace
