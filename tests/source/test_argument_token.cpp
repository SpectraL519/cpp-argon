#include "doctest.h"

#include <argon/argument.hpp>
#include <argon/detail/argument_token.hpp>

using sut_type = argon::detail::argument_token;
using enum sut_type::token_type;
using argon::argument_name;
using argon::optional_argument;

TEST_SUITE_BEGIN("test_argument_token");

namespace {

const std::string token_value_1 = "tok-val-1";
const std::string token_value_2 = "tok-val-2";

} // namespace

TEST_CASE("argument tokens should not be equal if either their types or values do not match") {
    CHECK_NE(
        (sut_type{.type = t_value, .value = token_value_1, .args = {}}),
        (sut_type{.type = t_value, .value = token_value_2, .args = {}})
    );
    CHECK_NE(
        (sut_type{.type = t_value, .value = token_value_1, .args = {}}),
        (sut_type{.type = t_flag_primary, .value = token_value_1, .args = {}})
    );
}

TEST_CASE("argument tokens should be equal if their types and values match") {
    const std::pair<sut_type::token_type, std::string> test_cases[] = {
        {         t_value, token_value_1},
        {  t_flag_primary, token_value_1},
        {t_flag_secondary, token_value_1},
        { t_flag_negative, token_value_1},
        {         t_value, token_value_2},
        {  t_flag_primary, token_value_2},
        {t_flag_secondary, token_value_2},
        { t_flag_negative, token_value_2}
    };

    for (const auto& [token_type, value] : test_cases) {
        CAPTURE(token_type);
        CAPTURE(value);
        CHECK_EQ(
            (sut_type{.type = token_type, .value = value, .args = {}}),
            (sut_type{.type = token_type, .value = value, .args = {}})
        );
    }
}

TEST_CASE("is_flag_token should return true if the token's type is a flag") {
    CHECK(sut_type{.type = t_flag_primary, .value = "", .args = {}}.is_flag_token());
    CHECK(sut_type{.type = t_flag_secondary, .value = "", .args = {}}.is_flag_token());
    CHECK(sut_type{.type = t_flag_compound, .value = "", .args = {}}.is_flag_token());
    CHECK(sut_type{.type = t_flag_negative, .value = "", .args = {}}.is_flag_token());

    CHECK_FALSE(sut_type{.type = t_value, .value = "", .args = {}}.is_flag_token());
}

TEST_CASE(
    "is_valid_flag_token should return true if the token is a flag token and it's args list "
    "is not empty"
) {
    CHECK_FALSE(sut_type{.type = t_value, .value = "", .args = {}}.is_valid_flag_token());

    CHECK_FALSE(sut_type{.type = t_flag_primary, .value = "", .args = {}}.is_valid_flag_token());
    CHECK_FALSE(sut_type{.type = t_flag_secondary, .value = "", .args = {}}.is_valid_flag_token());
    CHECK_FALSE(sut_type{.type = t_flag_negative, .value = "", .args = {}}.is_valid_flag_token());

    auto arg_ptr = std::make_shared<optional_argument<>>(argument_name{"name"});

    CHECK(sut_type{t_flag_primary, "", {arg_ptr}}.is_valid_flag_token());
    CHECK(sut_type{t_flag_secondary, "", {arg_ptr}}.is_valid_flag_token());
    CHECK(sut_type{t_flag_compound, "", {arg_ptr}}.is_valid_flag_token());
    CHECK(sut_type{t_flag_negative, "", {arg_ptr}}.is_valid_flag_token());
}

TEST_SUITE_END(); // test_argument_token
