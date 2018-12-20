#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 1A was violated
bool execute_test_3A(std::string filepath) {
  check_for_errors("./3A/" + filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_A) {
      return true;  // Indicates that error 1C was detected
    }
  }

  return false;     // Indicates that error 1C was not detected
}

TEST(ThreeATest, SimpleCorrect) {
  std::string filepath = "./3A_testfile_0.c";

  EXPECT_FALSE(execute_test_3A(filepath));
}

TEST(ThreeATest, ComplexCorrect) {
  std::string filepath = "./3A_testfile_1.c";

  EXPECT_FALSE(execute_test_3A(filepath));
}

TEST(ThreeATest, IfIncorrect) {
  std::string filepath = "./3A_testfile_2.c";
  
  EXPECT_TRUE(execute_test_3A(filepath));
}

TEST(ThreeATest, WhileIncorrect) {
  std::string filepath = "./3A_testfile_3.c";

  EXPECT_TRUE(execute_test_3A(filepath));
}

TEST(ThreeATest, DoWhileIncorrect) {
  std::string filepath = "./3A_testfile_4.c";

  EXPECT_TRUE(execute_test_3A(filepath));
}

TEST(ThreeATest, MixedIncorrect) {
  std::string filepath = "./3A_testfile_5.c";

  EXPECT_TRUE(execute_test_3A(filepath));
}

}  // namespace
