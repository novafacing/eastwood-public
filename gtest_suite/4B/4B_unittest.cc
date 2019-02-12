#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 4B was violated
bool execute_test_4B(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_4_B) {
      return true;
    }
  }

  return false;
}

TEST(FourBTest, SimpleCorrect) {
  std::string filepath = "./4B_testfile_0.c";

  EXPECT_FALSE(execute_test_4B(filepath));
}

TEST(FourBTest, ComplexCorrect) {
  std::string filepath = "./4B_testfile_1.c";

  EXPECT_FALSE(execute_test_4B(filepath));
}

#ifndef ONLY_PASSING
TEST(FourBTest, NotLinedUp) {
  std::string filepath = "./4B_testfile_2.c";
  
  EXPECT_TRUE(execute_test_4B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(FourBTest, UnnecessaryLineBreak) {
  std::string filepath = "./4B_testfile_3.c";

  EXPECT_TRUE(execute_test_4B(filepath));
}
#endif

}  // namespace
