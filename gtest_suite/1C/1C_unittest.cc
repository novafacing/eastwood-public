#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_1C(std::string filepath) {
  check_for_errors("./1C/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_1_C) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(OneATest, SingleWordCorrectInt) {
  std::string filepath = "./1C_testfile_0.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneATest, SingleWordCorrectString) {
  std::string filepath = "./1C_testfile_1.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneATest, MultipleWordCorrectInt) {
  std::string filepath = "./1C_testfile_2.c";
  
  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneATest, MultipleWordCorrectString) {
  std::string filepath = "./1C_testfile_3.c";

  EXPECT_FALSE(execute_test_1C(filepath));
}

TEST(OneATest, NoParentheses) {
  std::string filepath = "./1C_testfile_4.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneATest, NoQuotes) {
  std::string filepath = "./1C_testfile_5.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneATest, NotAllCaps) {
  std::string filepath = "./1C_testfile_6.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

TEST(OneATest, QuotesAndParentheses) {
  std::string filepath = "./1C_testfile_7.c";

  EXPECT_TRUE(execute_test_1C(filepath));
}

}  // namespace
