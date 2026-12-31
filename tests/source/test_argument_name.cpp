#include "doctest.h"

#include <argon/argument_name.hpp>

#include <sstream>

using argon::argument_name;

TEST_SUITE_BEGIN("test_argument_name");

namespace {

const std::string primary_1 = "primary_1";
const std::string secondary_1 = "s1";

const argument_name arg_name_primary_1{primary_1};
const argument_name arg_name_secondary_1{"", secondary_1};
const argument_name arg_name_full_1{primary_1, secondary_1};

const std::string primary_2 = "primary_2";
const std::string secondary_2 = "s2";

const argument_name arg_name_primary_2{primary_2};
const argument_name arg_name_secondary_2{"", secondary_2};
const argument_name arg_name_full_2{primary_2, secondary_2};

} // namespace

TEST_CASE("arugment_name construction should throw if both primary and secondary names are null") {
    CHECK_THROWS_WITH_AS(
        (argument_name{"", ""}),
        "An argument name cannot be empty! At least one of primary/secondary must be specified",
        std::logic_error
    );
}

TEST_CASE("argument_name members should be initialzed properly") {
    CHECK_EQ(arg_name_primary_1.primary(), primary_1);
    CHECK(arg_name_primary_1.secondary().empty());

    CHECK(arg_name_secondary_1.primary().empty());
    CHECK_EQ(arg_name_secondary_1.secondary(), secondary_1);

    CHECK_EQ(arg_name_full_1.primary(), primary_1);
    CHECK_EQ(arg_name_full_1.secondary(), secondary_1);
}

TEST_CASE(
    "operator==(argument_name) should return true only if both primary and secondary names "
    "have the same values (or no values)"
) {
    // exact match
    CHECK_EQ(arg_name_primary_1, arg_name_primary_1);
    CHECK_EQ(arg_name_secondary_1, arg_name_secondary_1);
    CHECK_EQ(arg_name_full_1, arg_name_full_1);

    // values of different name members set
    CHECK_NE(arg_name_full_1, arg_name_primary_1);
    CHECK_NE(arg_name_full_1, arg_name_secondary_1);
    CHECK_NE(arg_name_primary_1, arg_name_secondary_1);

    // different values of name members set
    CHECK_NE(arg_name_primary_1, arg_name_primary_2);
    CHECK_NE(arg_name_secondary_1, arg_name_secondary_2);
    CHECK_NE(arg_name_full_1, arg_name_full_2);
}

TEST_CASE("has_primary() should return true only if the primary name is set") {
    CHECK(arg_name_primary_1.has_primary());
    CHECK_FALSE(arg_name_secondary_1.has_primary());
    CHECK(arg_name_full_1.has_primary());
}

TEST_CASE("has_secondary() should return true only if the secondary name is set") {
    CHECK_FALSE(arg_name_primary_1.has_secondary());
    CHECK(arg_name_secondary_1.has_secondary());
    CHECK(arg_name_full_1.has_secondary());
}

TEST_CASE("negative_prefix() should throw if argument has no primary name") {
    argument_name arg_sec_only{"", "s"};
    CHECK_THROWS_AS(arg_sec_only.negative_prefix("no-"), std::logic_error);
}

TEST_CASE("has_negative() and negative_prefix() should correctly reflect the name state") {
    argument_name arg{"prim", "s"};
    CHECK_FALSE(arg.has_negative());
    CHECK(arg.negative_prefix().empty());

    arg.negative_prefix("no-");
    CHECK(arg.has_negative());
    CHECK_EQ(arg.negative_prefix(), "no-");
}

TEST_CASE(
    "match(string_view, any) should return true if the given string matches at least one name"
) {
    // argument_name with primary name only
    CHECK(arg_name_primary_1.match(primary_1));

    // argument_name with secondary name only
    CHECK(arg_name_secondary_1.match(secondary_1));

    // argument_name with both names
    CHECK(arg_name_full_1.match(primary_1));
    CHECK(arg_name_full_1.match(secondary_1));

    // argument_name with negative prefix
    argument_name neg_arg{"prim"};
    neg_arg.negative_prefix("no-");
    CHECK(neg_arg.match("no-prim"));
}

TEST_CASE("match(string_view, any) should return false if the given string dosn't match any name") {
    // argument_name with primary name only
    CHECK_FALSE(arg_name_primary_1.match(primary_2));
    CHECK_FALSE(arg_name_primary_1.match(secondary_2));

    // argument_name with secondary name only
    CHECK_FALSE(arg_name_secondary_1.match(primary_2));
    CHECK_FALSE(arg_name_secondary_1.match(secondary_2));

    // argument_name with both names
    CHECK_FALSE(arg_name_full_1.match(primary_2));
    CHECK_FALSE(arg_name_full_1.match(secondary_2));
}

TEST_CASE(
    "match(string_view, primary) should return true only if the given string matches the "
    "primary name"
) {
    // argument_name with primary name only
    CHECK(arg_name_primary_1.match(primary_1, argument_name::m_primary));
    CHECK_FALSE(arg_name_primary_1.match(secondary_1, argument_name::m_primary));

    // argument_name with secondary name only
    CHECK_FALSE(arg_name_secondary_1.match(primary_1, argument_name::m_primary));
    CHECK_FALSE(arg_name_secondary_1.match(secondary_1, argument_name::m_primary));

    // argument_name with both names
    CHECK(arg_name_full_1.match(primary_1, argument_name::m_primary));
    CHECK_FALSE(arg_name_full_1.match(secondary_1, argument_name::m_primary));
}

TEST_CASE(
    "match(string_view, secondary) should return true only if the given string matches the "
    "secondary name"
) {
    // argument_name with primary name only
    CHECK_FALSE(arg_name_primary_1.match(primary_1, argument_name::m_secondary));
    CHECK_FALSE(arg_name_primary_1.match(secondary_1, argument_name::m_secondary));

    // argument_name with secondary name only
    CHECK_FALSE(arg_name_secondary_1.match(primary_1, argument_name::m_secondary));
    CHECK(arg_name_secondary_1.match(secondary_1, argument_name::m_secondary));

    // argument_name with both names
    CHECK_FALSE(arg_name_full_1.match(primary_1, argument_name::m_secondary));
    CHECK(arg_name_full_1.match(secondary_1, argument_name::m_secondary));
}

TEST_CASE(
    "match(string_view, negative) should return true only if the string matches the negative "
    "name"
) {
    argument_name arg{"prim", "s"};
    arg.negative_prefix("no-");

    CHECK(arg.match("no-prim", argument_name::m_negative));
    CHECK_FALSE(arg.match("prim", argument_name::m_negative));
    CHECK_FALSE(arg.match("no-s", argument_name::m_negative));
}

TEST_CASE(
    "match(argument_name) should return true if either the primary or the secondary name of "
    "the passed argument_name matches at least one name"
) {
    // argument_name with primary name only
    CHECK(arg_name_primary_1.match(arg_name_primary_1));
    CHECK(arg_name_primary_1.match(argument_name{primary_2, primary_1}));

    // argument_name with primary name only
    CHECK(arg_name_secondary_1.match(arg_name_secondary_1));
    CHECK(arg_name_secondary_1.match(argument_name{secondary_1, secondary_2}));

    // argument_name with both names
    CHECK(arg_name_full_1.match(argument_name{primary_1, secondary_2}));
    CHECK(arg_name_full_1.match(argument_name{secondary_1, primary_1}));
    CHECK(arg_name_full_1.match(argument_name{primary_2, primary_1}));
    CHECK(arg_name_full_1.match(argument_name{primary_2, secondary_1}));
}

TEST_CASE(
    "match(argument_name) should return false if neither the primary nor the secondary name "
    "of the passed argument_name matches at least one name"
) {
    CHECK_FALSE(arg_name_primary_1.match(arg_name_full_2));
    CHECK_FALSE(arg_name_secondary_1.match(arg_name_full_2));
    CHECK_FALSE(arg_name_full_1.match(arg_name_full_2));
}

TEST_CASE("operator<< should push correct data to the output stream") {
    std::stringstream ss, expected_ss;

    SUBCASE("argument_name with primary name only") {
        ss << arg_name_primary_1;
        expected_ss << primary_1;
    }

    SUBCASE("argument_name with secondary name only") {
        ss << arg_name_secondary_1;
        expected_ss << secondary_1;
    }

    SUBCASE("argument_name with both names") {
        ss << arg_name_full_1;
        expected_ss << primary_1 << ", " << secondary_1;
    }

    SUBCASE("argument_name with negative prefix") {
        argument_name arg{"prim", "s", '-'};
        arg.negative_prefix("no-");
        ss << arg;
        expected_ss << "--[no-]prim, -s";
    }

    CAPTURE(ss);
    CAPTURE(expected_ss);

    REQUIRE_EQ(ss.str(), expected_ss.str());
}

TEST_SUITE_END(); // test_argument_name
