#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 5D was violated
bool execute_test_5D(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_5_D) {
      return true;
    }
  }

  return false;
}

TEST(FiveDTest, Correct) {
  std::string filepath = "./5D_testfile_0.c";

  EXPECT_FALSE(execute_test_5D(filepath));
}

TEST(FiveDTest, WrongName) {
  std::string filepath = "./5D_testfile_1.c";

  EXPECT_TRUE(execute_test_5D(filepath));
}

TEST(FiveDTest, NoParentheses) {
  std::string filepath = "./5D_testfile_2.c";
  
  EXPECT_TRUE(execute_test_5D(filepath));
}

TEST(FiveDTest, NoSpace) {
  std::string filepath = "./5D_testfile_3.c";

  EXPECT_TRUE(execute_test_5D(filepath));
}

TEST(FiveDTest, EmptyComment) {
  std::string filepath = "./5D_testfile_4.c";

  EXPECT_TRUE(execute_test_5D(filepath));
}

TEST(FiveDTest, NoComment) {
  std::string filepath = "./5D_testfile_5.c";

  EXPECT_TRUE(execute_test_5D(filepath));
}

TEST(FiveDTest, OnLineAfterEndingBrace) {
  std::string filepath = "./5D_testfile_6.c";

  EXPECT_TRUE(execute_test_5D(filepath));
}

}  // namespace
