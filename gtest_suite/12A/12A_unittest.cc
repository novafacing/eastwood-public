#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_12A(std::string filepath) {
  check_for_errors("./12A/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_12_A) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(TwelveATest, SimpleCorrect) {
  std::string filepath = "./12A_testfile_0.c";

  EXPECT_FALSE(execute_test_12A(filepath));
}

TEST(TwelveATest, GlobalIncorrect) {
  std::string filepath = "./12A_testfile_1.c";

  EXPECT_TRUE(execute_test_12A(filepath));
}

TEST(TwelveATest, LocalIncorrect) {
  std::string filepath = "./12A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_12A(filepath));
}

TEST(TwelveATest, MixedIncorrect) {
  std::string filepath = "./12A_testfile_3.c";
  
  EXPECT_TRUE(execute_test_12A(filepath));
}

}  // namespace
