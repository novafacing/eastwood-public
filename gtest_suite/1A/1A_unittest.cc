#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_1A(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_1_A) {
      return true;  // Indicates that error 1A was detected
    }
  }

  return false;     // Indicates that error 1A was not detected
}

// Tests that what we expect to see is flagged as good
TEST(OneATest, SingleWordCorrect) {
  std::string filepath = "./1A_testfile_0.c";

  EXPECT_FALSE(execute_test_1A(filepath));
}

// Tests that what we expect to see is flagged as good
TEST(OneATest, MultipleWordCorrect) {
  std::string filepath = "./1A_testfile_1.c";

  EXPECT_FALSE(execute_test_1A(filepath));
}

// Tests that all caps is flagged as bad
TEST(OneATest, AllCaps) {
  std::string filepath = "./1A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_1A(filepath));
}

// Tests that camelcase is flagged as bad
TEST(OneATest, CamelCase) {
  std::string filepath = "./1A_testfile_3.c";

  EXPECT_TRUE(execute_test_1A(filepath));
}

// Tests that camelcase is flagged as bad
TEST(OneATest, CapitalCase) {
  std::string filepath = "./1A_testfile_4.c";

  EXPECT_TRUE(execute_test_1A(filepath));
}

// Tests that camelcase is flagged as bad
TEST(OneATest, NumbersInName) {
  std::string filepath = "./1A_testfile_5.c";

  EXPECT_TRUE(execute_test_1A(filepath));
}

// Tests that camelcase is flagged as bad
TEST(OneATest, ArrayIncorrect) {
  std::string filepath = "./1A_testfile_6.c";

  EXPECT_TRUE(execute_test_1A(filepath));
}

}  // namespace
