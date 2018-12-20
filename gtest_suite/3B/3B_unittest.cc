#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_3B(std::string filepath) {
  check_for_errors("./3B/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_B) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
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

}  // namespace
