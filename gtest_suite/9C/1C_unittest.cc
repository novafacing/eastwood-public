#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 9C was violated
bool execute_test_9C(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_9_C) {
      return true;
    }
  }

  return false;
}

TEST(NineCTest, SimpleCorrect) {
  std::string filepath = "./9C_testfile_0.c";

  EXPECT_FALSE(execute_test_9C(filepath));
}

TEST(NineCTest, ComplexCorrect) {
  std::string filepath = "./9C_testfile_1.c";

  EXPECT_FALSE(execute_test_9C(filepath));
}

TEST(NineCTest, NoFrees) {
  std::string filepath = "./9C_testfile_2.c";
  
  EXPECT_TRUE(execute_test_9C(filepath));
}

TEST(NineCTest, NoNulls) {
  std::string filepath = "./9C_testfile_3.c";

  EXPECT_TRUE(execute_test_9C(filepath));
}

TEST(NineCTest, SomeFrees) {
  std::string filepath = "./9C_testfile_4.c";

  EXPECT_TRUE(execute_test_9C(filepath));
}

TEST(NineCTest, SomeNulls) {
  std::string filepath = "./9C_testfile_5.c";

  EXPECT_TRUE(execute_test_9C(filepath));
}

}  // namespace
