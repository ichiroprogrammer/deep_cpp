#include <exception>
#include <sstream>
#include <string_view>

#include "gtest_wrapper.h"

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

// @@@ sample begin 1:0

class LocException : public std::exception {
public:
    explicit LocException(char const* whare) noexcept : where_{whare} {}

    char const* what() const noexcept override { return where_.data(); }

private:
    std::string_view const where_;
};
// @@@ sample end

TEST(Stringize, with_exception)
{
    // @@@ sample begin 1:1

    auto line_no = __LINE__ + 2;  // テスト対象のWHEREが書かれている行(throwした行)は、この行の2行下
    try {
        throw LocException{WHERE};
    }
    catch (LocException const& ex) {
        // こちらを通らないと誰もエクセプションをキャッチしていないことになるので、テストは失敗する
        std::stringstream oss;
        oss << __FILE__ ":" << line_no;

        ASSERT_EQ(oss.str(), ex.what());
    }
    // @@@ sample end
}
