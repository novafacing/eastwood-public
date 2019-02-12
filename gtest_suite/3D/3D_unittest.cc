#include <string>
#include <vector>

#include "../../linter.hpp"
#include "gtest/gtest.h"

namespace {

// Runs test for a given file and returns if Rule 3D was violated
bool execute_test_3D(std::string filepath) {
  check_for_errors(filepath);

  for(auto& error : error_list) {
    if(error.rule == Rule::R_3_D) {
      return true;
    }
  }

  return false;
}

TEST(ThreeDTest, NoDefines) {
  std::string filepath = "./3D_testfile_0.c";

  EXPECT_FALSE(execute_test_3D(filepath));
}

TEST(ThreeDTest, NoDefinesInFunction) {
  std::string filepath = "./3D_testfile_1.c";

  EXPECT_FALSE(execute_test_3D(filepath));
}

#ifndef ONLY_PASSING
TEST(ThreeDTest, SingleDefineCorrect) {
  std::string filepath = "./3D_testfile_2.c";

  EXPECT_FALSE(execute_test_3D(filepath));
}
#endif

TEST(ThreeDTest, MultipleDefinesCorrect) {
  std::string filepath = "./3D_testfile_3.c";

  EXPECT_FALSE(execute_test_3D(filepath));
}

#ifndef ONLY_PASSING
TEST(ThreeDTest, SingleDefineIncorrect) {
  std::string filepath = "./3D_testfile_4.c";

  EXPECT_TRUE(execute_test_3D(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(ThreeDTest, MultipleDefinesIncorrect) {
  std::string filepath = "./3D_testfile_5.c";

  EXPECT_TRUE(execute_test_3D(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(ThreeDTest, DefinesNotLinedUp) {
  std::string filepath = "./3D_testfile_6.c";

  EXPECT_TRUE(execute_test_3D(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(ThreeDTest, DefinesNoSpaceAbove) {
  std::string filepath = "./3D_testfile_7.c";

  EXPECT_TRUE(execute_test_3D(filepath));
}
#endif

#ifndef ONLY_PASSING
TEST(ThreeDTest, DefinesNoSpaceBelow) {
  std::string filepath = "./3D_testfile_8.c";

  EXPECT_TRUE(execute_test_3D(filepath));
}
#endif

}  // namespace
