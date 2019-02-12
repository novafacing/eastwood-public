#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 8C was violated
bool execute_test_8C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_C) {
      return true;  // Indicates that error 8C was detected
    }
  }

  return false;     // Indicates that error 8C was not detected
}

#ifndef ONLY_PASSING
TEST(EightCTest, SimpleCorrect) {
  std::string filepath = "EightC_testfile_0.h";

  EXPECT_FALSE(execute_test_8C(filepath));
}
#endif

TEST(EightCTest, NotCaps) {
  std::string filepath = "EightC_testfile_1.h";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoUnderscores) {
  std::string filepath = "EightC_testfile_2.h";
  
  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoUnderscoreH) {
  std::string filepath = "EightC_testfile_3.h";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, PlainWrongGuardName) {
  std::string filepath = "EightC_testfile_4.h";

  EXPECT_TRUE(execute_test_8C(filepath));
}

TEST(EightCTest, NoGuards) {
  std::string filepath = "EightC_testfile_5.h";

  EXPECT_TRUE(execute_test_8C(filepath));
}

}  // namespace
