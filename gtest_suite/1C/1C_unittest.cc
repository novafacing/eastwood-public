#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_1C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_1_C) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(OneCTest, SingleWordCorrectInt) {
  std::string filepath = "./1C_testfile_0.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, SingleWordCorrectString) {
  std::string filepath = "./1C_testfile_1.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, MultipleWordCorrectInt) {
  std::string filepath = "./1C_testfile_2.c";
  
  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, MultipleWordCorrectString) {
  std::string filepath = "./1C_testfile_3.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, ShortestCorrectInt) {
  std::string filepath = "./1C_testfile_8.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, ShortestCorrectString) {
  std::string filepath = "./1C_testfile_9.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneCTest, NoParentheses) {
  std::string filepath = "./1C_testfile_4.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneCTest, NoQuotes) {
  std::string filepath = "./1C_testfile_5.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneCTest, NotAllCaps) {
  std::string filepath = "./1C_testfile_6.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneCTest, QuotesAndParentheses) {
  std::string filepath = "./1C_testfile_7.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneCTest, TooShortInt) {
  std::string filepath = "./1C_testfile_10.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneCTest, TooShortString) {
  std::string filepath = "./1C_testfile_11.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

}  // namespace
