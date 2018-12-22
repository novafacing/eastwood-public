#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 4A was violated
bool execute_test_4A(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_4_A) {
      return true;
    }
  }

  return false;
}

TEST(FourATest, SimpleCorrect) {
  std::string filepath = "./4A_testfile_0.c";

  EXPECT_FALSE(execute_test_4A(filepath));
}

TEST(FourATest, ComplexCorrect) {
  std::string filepath = "./4A_testfile_1.c";

  EXPECT_FALSE(execute_test_4A(filepath));
}

TEST(FourATest, NoIndentation) {
  std::string filepath = "./4A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_4A(filepath));
}

TEST(FourATest, FirstBraceOnNextLine) {
  std::string filepath = "./4A_testfile_3.c";

  EXPECT_TRUE(execute_test_4A(filepath));
}

TEST(FourATest, LastBraceOnSameLine) {
  std::string filepath = "./4A_testfile_4.c";

  EXPECT_TRUE(execute_test_4A(filepath));
}

TEST(FourATest, IfNoBrace) {
  std::string filepath = "./4A_testfile_5.c";

  EXPECT_TRUE(execute_test_4A(filepath));
}

TEST(FourATest, ForNoBrace) {
  std::string filepath = "./4A_testfile_6.c";

  EXPECT_TRUE(execute_test_4A(filepath));
}

TEST(FourATest, WhileNoBrace) {
  std::string filepath = "./4A_testfile_7.c";

  EXPECT_TRUE(execute_test_4A(filepath));
}


}  // namespace
