#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 5C was violated
bool execute_test_5C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_5_C) {
      return true;
    }
  }

  return false;
}

TEST(FiveCTest, SimpleCorrect) {
  std::string filepath = "./5C_testfile_0.c";

  EXPECT_FALSE(execute_test_5C(filepath));
}

TEST(FiveCTest, ComplexCorrect) {
  std::string filepath = "./5C_testfile_1.c";

  EXPECT_FALSE(execute_test_5C(filepath));
}

#ifndef ONLY_PASSING
TEST(FiveCTest, NoBlankLineAbove) {
  std::string filepath = "./5C_testfile_2.c";
  
  EXPECT_TRUE(execute_test_5C(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(FiveCTest, NoBlankLineBelow) {
  std::string filepath = "./5C_testfile_3.c";

  EXPECT_TRUE(execute_test_5C(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(FiveCTest, NoBlankLineAboveOrBelow) {
  std::string filepath = "./5C_testfile_4.c";

  EXPECT_TRUE(execute_test_5C(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(FiveCTest, NotLinedUp) {
  std::string filepath = "./5C_testfile_5.c";

  EXPECT_TRUE(execute_test_5C(filepath));
}
#endif
}  // namespace
