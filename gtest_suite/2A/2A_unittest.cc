#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_2A(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_2_A) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(TwoATest, SimpleCorrect) {
  std::string filepath = "./2A_testfile_0.c";

  EXPECT_FALSE(execute_test_2A(filepath));
}

TEST(TwoATest, ComplexCorrect) {
  std::string filepath = "./2A_testfile_1.c";

  EXPECT_FALSE(execute_test_2A(filepath));
}

TEST(TwoATest, SimpleIncorrect) {
  std::string filepath = "./2A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_2A(filepath));
}

TEST(TwoATest, ComplexIncorrect) {
  std::string filepath = "./2A_testfile_3.c";

  EXPECT_TRUE(execute_test_2A(filepath));
}

TEST(TwoATest, StructCorrect) {
  std::string filepath = "./2A_testfile_4.c";

  EXPECT_FALSE(execute_test_2A(filepath));
}

TEST(TwoATest, StructIncorrect) {
  std::string filepath = "./2A_testfile_5.c";

  EXPECT_TRUE(execute_test_2A(filepath));
}


}  // namespace
