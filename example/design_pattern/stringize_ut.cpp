#include <sstream>
#include <exception>

#include "gtest_wrapper.h"
#include "suppress_warning.h"

#include "stringize.h"

TEST(Stringize, whare)
{
    // @@@ sample begin 0:0

    std::stringstream oss;
    auto line_no = __LINE__ + 2;  // テスト対象のWHEREが書かれている行は、この行の2行下

    char const whare[]{WHERE};
    oss << __FILE__ ":" << line_no;

    ASSERT_EQ(oss.str(), whare);
    // @@@ sample end
}

SUPPRESS_WARN_BEGIN;
SUPPRESS_WARN_GCC_NOT_EFF_CPP;
// @@@ sample begin 1:0

class LocException : public std::exception {
public:
    LocException(char const* whare) noexcept : whare_{whare} {}
    LocException(LocException&) = delete;

    char const* what() const noexcept override { return whare_; }

private:
    char const* whare_;
};
// @@@ sample end
SUPPRESS_WARN_END; 

TEST(Stringize, with_exception)
{
    // @@@ sample begin 1:1

    auto line_no = __LINE__ + 2;  // テスト対象のWHEREが書かれている行(throwした行)は、この行の2行下
    try {
        throw LocException{WHERE};
    }
    catch(LocException const& ex) {
        // こちらを通らないと誰もエクセプションをキャッチしていないことになるので、テストは失敗する
        std::stringstream oss;
        oss << __FILE__ ":" << line_no;

        ASSERT_EQ(oss.str(), ex.what());
    }
    // @@@ sample end
}

