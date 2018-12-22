#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 6 was violated
bool execute_test_6(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_6) {
      return true;
    }
  }

  return false;
}

TEST(SixTest, NoParensNeededCorrect) {
  std::string filepath = "./6_testfile_0.c";

  EXPECT_FALSE(execute_test_6(filepath));
}

TEST(SixTest, MultipleSubexpressionsCorrect) {
  std::string filepath = "./6_testfile_1.c";

  EXPECT_FALSE(execute_test_6(filepath));
}

TEST(SixTest, MultipleSubexpressionsNoParens) {
  std::string filepath = "./6_testfile_2.c";
  
  EXPECT_TRUE(execute_test_6(filepath));
}

TEST(SixTest, MultipleSubexpressionsSomeParens) {
  std::string filepath = "./6_testfile_3.c";

  EXPECT_TRUE(execute_test_6(filepath));
}

TEST(SixTest, IfIncorrect) {
  std::string filepath = "./6_testfile_4.c";

  EXPECT_TRUE(execute_test_6(filepath));
}

TEST(SixTest, WhileIncorrect) {
  std::string filepath = "./6_testfile_5.c";

  EXPECT_TRUE(execute_test_6(filepath));
}

TEST(SixTest, DoWhileIncorrect) {
  std::string filepath = "./6_testfile_6.c";

  EXPECT_TRUE(execute_test_6(filepath));
}

}  // namespace
