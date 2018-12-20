#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_8C(std::string filepath) {
  check_for_errors("./8C/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_C) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(EightCTest, SimpleCorrect) {
  std::string filepath = "./8C_testfile_0.c";

  EXPECT_FALSE(execute_test_8C(filepath));
}

TEST(EightCTest, NotCaps) {
  std::string filepath = "./8C_testfile_1.c";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoUnderscores) {
  std::string filepath = "./8C_testfile_2.c";
  
  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoUnderscoreH) {
  std::string filepath = "./8C_testfile_3.c";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, PlainWrongHeaderName) {
  std::string filepath = "./8C_testfile_4.c";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoGuards) {
  std::string filepath = "./8C_testfile_5.c";

  EXPECT_TRUE(execute_test_8C(filepath));
}

}  // namespace
