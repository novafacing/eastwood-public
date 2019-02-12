#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 9B was violated
bool execute_test_9B(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_9_B) {
      return true;
    }
  }

  return false;
}

TEST(NineBTest, SimpleCorrect) {
  std::string filepath = "./9B_testfile_0.c";

  EXPECT_FALSE(execute_test_9B(filepath));
}

TEST(NineBTest, ComplexCorrect) {
  std::string filepath = "./9B_testfile_1.c";

  EXPECT_FALSE(execute_test_9B(filepath));
}

#ifndef ONLY_PASSING
TEST(NineBTest, OpenedNotClosed) {
  std::string filepath = "./9B_testfile_2.c";
  
  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(NineBTest, OpenedClosedNotNulled) {
  std::string filepath = "./9B_testfile_3.c";

  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(NineBTest, OnlyClosedInIfFalse) {
  std::string filepath = "./9B_testfile_4.c";

  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(NineBTest, OnlyNulledInIfFalse) {
  std::string filepath = "./9B_testfile_5.c";

  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(NineBTest, OnlyOneClosed) {
  std::string filepath = "./9B_testfile_6.c";

  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(NineBTest, OnlyOneNulled) {
  std::string filepath = "./9B_testfile_7.c";

  EXPECT_TRUE(execute_test_9B(filepath));
}
#endif

}  // namespace
