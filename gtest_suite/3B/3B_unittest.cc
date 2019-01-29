#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 3B was violated
bool execute_test_3B(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_B) {
      return true;
    }
  }

  return false;
}

TEST(ThreeBTest, SimpleCorrect) {
  std::string filepath = "./3B_testfile_0.c";

  EXPECT_FALSE(execute_test_3B(filepath));
}

TEST(ThreeBTest, ComplexCorrect) {
  std::string filepath = "./3B_testfile_1.c";

  EXPECT_FALSE(execute_test_3B(filepath));
}

TEST(ThreeBTest, PlusIncorrect) {
  std::string filepath = "./3B_testfile_2.c";
  
  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeBTest, MinusIncorrect) {
  std::string filepath = "./3B_testfile_3.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeBTest, TimesIncorrect) {
  std::string filepath = "./3B_testfile_4.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeBTest, DivideIncorrect) {
  std::string filepath = "./3B_testfile_5.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeBTest, LogicalIncorrect) {
  std::string filepath = "./3B_testfile_6.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeBTest, MixedIncorrect) {
  std::string filepath = "./3B_testfile_7.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeFTest, ArrayIncorrect) {
  std::string filepath = "./3B_testfile_8.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeFTest, StructDotIncorrect) {
  std::string filepath = "./3B_testfile_9.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeFTest, StructArrowIncorrect) {
  std::string filepath = "./3B_testfile_10.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeFTest, PlusPlusIncorrect) {
  std::string filepath = "./3B_testfile_11.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

TEST(ThreeFTest, MinusMinusIncorrect) {
  std::string filepath = "./3B_testfile_12.c";

  EXPECT_TRUE(execute_test_3B(filepath));
}

}  // namespace
