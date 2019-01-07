#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 8D was violated
bool execute_test_8D(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_8_D) {
      return true;
    }
  }

  return false;
}

TEST(EightDTest, SimpleCorrect) {
  std::string filepath = "./8D_testfile_0.c";

  EXPECT_FALSE(execute_test_8D(filepath));
}

TEST(EightDTest, ComplexCorrect) {
  std::string filepath = "./8D_testfile_1.c";

  EXPECT_FALSE(execute_test_8D(filepath));
}

TEST(EightDTest, HasDotSlash) {
  std::string filepath = "./8D_testfile_2.c";
  
  EXPECT_TRUE(execute_test_8D(filepath));
}

TEST(EightDTest, HasDotDotSlash) {
  std::string filepath = "./8D_testfile_3.c";

  EXPECT_TRUE(execute_test_8D(filepath));
}

TEST(EightDTest, HasBoth) {
  std::string filepath = "./8D_testfile_4.c";

  EXPECT_TRUE(execute_test_8D(filepath));
}
}  // namespace
