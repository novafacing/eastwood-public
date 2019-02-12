#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_8E(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_E) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(EightETest, SimpleCorrect) {
  std::string filepath = "./8E_testfile_0.c";

  EXPECT_FALSE(execute_test_8E(filepath));
}

TEST(EightETest, FullCorrect) {
  std::string filepath = "./8E_testfile_1.c";

  EXPECT_FALSE(execute_test_8E(filepath));
}

TEST(EightETest, NoStdIncludesCorrect) {
  std::string filepath = "./8E_testfile_2.c";
  
  EXPECT_FALSE(execute_test_8E(filepath));
}

#ifndef ONLY_PASSING
TEST(EightETest, NoNewlinesBetweenGroups) {
  std::string filepath = "./8E_testfile_3.c";

  EXPECT_TRUE(execute_test_8E(filepath));
}
#endif

TEST(EightETest, WrongGroupOrderOne) {
  std::string filepath = "./8E_testfile_4.c";

  EXPECT_TRUE(execute_test_8E(filepath));
}

TEST(EightETest, WrongGroupOrderTwo) {
  std::string filepath = "./8E_testfile_5.c";

  EXPECT_TRUE(execute_test_8E(filepath));
}

TEST(EightETest, QuotedIncludesJoinedAbove) {
  std::string filepath = "./8E_testfile_6.c";

  EXPECT_TRUE(execute_test_8E(filepath));
}

TEST(EightETest, QuotedIncludesJoinedBelow) {
  std::string filepath = "./8E_testfile_7.c";

  EXPECT_TRUE(execute_test_8E(filepath));
}

}  // namespace
