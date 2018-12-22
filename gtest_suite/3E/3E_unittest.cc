#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 3E was violated
bool execute_test_3E(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_E) {
      return true;
    }
  }

  return false;
}

TEST(ThreeETest, SimpleCorrect) {
  std::string filepath = "./3E_testfile_0.c";

  EXPECT_FALSE(execute_test_3E(filepath));
}

TEST(ThreeETest, ComplexCorrect) {
  std::string filepath = "./3E_testfile_1.c";

  EXPECT_FALSE(execute_test_3E(filepath));
}

TEST(ThreeETest, SimpleIncorrect) {
  std::string filepath = "./3E_testfile_2.c";
  
  EXPECT_TRUE(execute_test_3E(filepath));
}

TEST(ThreeETest, IncludeTrailing) {
  std::string filepath = "./3E_testfile_3.c";

  EXPECT_TRUE(execute_test_3E(filepath));
}

TEST(ThreeETest, BlankLinesTrailing) {
  std::string filepath = "./3E_testfile_4.c";

  EXPECT_TRUE(execute_test_3E(filepath));
}

TEST(ThreeETest, CommentsTrailing) {
  std::string filepath = "./3E_testfile_5.c";

  EXPECT_TRUE(execute_test_3E(filepath));
}

}  // namespace
