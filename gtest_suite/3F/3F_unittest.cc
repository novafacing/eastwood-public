#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 3F was violated
bool execute_test_3F(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_F) {
      return true;
    }
  }

  return false;
}

TEST(ThreeFTest, SingleCorrect) {
  std::string filepath = "./3F_testfile_0.c";

  EXPECT_FALSE(execute_test_3F(filepath));
}

TEST(ThreeFTest, MultipleCorrect) {
  std::string filepath = "./3F_testfile_1.c";

  EXPECT_FALSE(execute_test_3F(filepath));
}

TEST(ThreeFTest, SingleIncorrect) {
  std::string filepath = "./3F_testfile_2.c";
  
  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, MultipleIncorrect) {
  std::string filepath = "./3F_testfile_3.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, MixedIncorrect) {
  std::string filepath = "./3F_testfile_4.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, ComplexCorrect) {
  std::string filepath = "./3F_testfile_5.c";

  EXPECT_FALSE(execute_test_3F(filepath));
}

TEST(ThreeFTest, ArrayIncorrect) {
  std::string filepath = "./3F_testfile_6.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, FuncCallArgsIncorrect) {
  std::string filepath = "./3F_testfile_7.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, FuncCallNoArgsIncorrect) {
  std::string filepath = "./3F_testfile_8.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, StructDotIncorrect) {
  std::string filepath = "./3F_testfile_9.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, StructArrowIncorrect) {
  std::string filepath = "./3F_testfile_10.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, PlusPlusIncorrect) {
  std::string filepath = "./3F_testfile_11.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

TEST(ThreeFTest, MinusMinusIncorrect) {
  std::string filepath = "./3F_testfile_12.c";

  EXPECT_TRUE(execute_test_3F(filepath));
}

}  // namespace
