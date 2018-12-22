#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 7 was violated
bool execute_test_7(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_7) {
      return true;
    }
  }

  return false;
}

TEST(SevenTest, Correct) {
  std::string filepath = "./7_testfile_0.c";

  EXPECT_FALSE(execute_test_7(filepath));
}

TEST(SevenTest, NotAtLeftEdge) {
  std::string filepath = "./7_testfile_1.c";

  EXPECT_TRUE(execute_test_7(filepath));
}

TEST(SevenTest, NoLeftAsterisks) {
  std::string filepath = "./7_testfile_2.c";
  
  EXPECT_TRUE(execute_test_7(filepath));
}

TEST(SevenTest, EndingCommentNotOnOwnLine) {
  std::string filepath = "./7_testfile_3.c";

  EXPECT_TRUE(execute_test_7(filepath));
}

TEST(SevenTest, CommentOnOpeningLineOfComment) {
  std::string filepath = "./7_testfile_4.c";

  EXPECT_TRUE(execute_test_7(filepath));
}

TEST(SevenTest, EmptyCommentBlock) {
  std::string filepath = "./7_testfile_5.c";

  EXPECT_TRUE(execute_test_7(filepath));
}

TEST(SevenTest, NoCommentBlock) {
  std::string filepath = "./7_testfile_6.c";

  EXPECT_TRUE(execute_test_7(filepath));
}

}  // namespace
