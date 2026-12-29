#include "argument_parser_test_fixture.hpp"
#include "doctest.h"

using namespace argon_testing;

using argon::argument_parser;
using argon::invalid_configuration;

TEST_SUITE_BEGIN("test_argument_parser_cfg");

struct test_argument_parser_cfg : public argument_parser_test_fixture {
    const std::string test_description = "test program description";
    const std::string test_version = "v1.2.3";
};

TEST_CASE("argument_parser() should throw if the name is empty") {
    CHECK_THROWS_WITH_AS(
        argument_parser(""), "The program name cannot be empty!", invalid_configuration
    );
}

TEST_CASE("argument_parser() should throw if the name contains whitespaces") {
    CHECK_THROWS_WITH_AS(
        argument_parser("invalid name"),
        "The program name cannot contain whitespace characters!",
        invalid_configuration
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "argument_parser() should set the name and full name members"
) {
    CHECK_EQ(sut.name(), program_name);
    CHECK_EQ(sut.full_name(), program_name);
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg,
    "subparser's full name should be a concatenation of the parent parser's name and its own name"
) {
    constexpr std::string_view subparser_1_name = "subprogram-1";
    constexpr std::string_view subparser_2_name = "subprogram-2";

    auto& subparser_1 = sut.add_subparser(subparser_1_name);
    CHECK_EQ(subparser_1.name(), subparser_1_name);
    CHECK_EQ(subparser_1.full_name(), std::format("{} {}", sut.name(), subparser_1_name));

    auto& subparser_2 = subparser_1.add_subparser(subparser_2_name);
    CHECK_EQ(subparser_2.name(), subparser_2_name);
    CHECK_EQ(
        subparser_2.full_name(), std::format("{} {}", subparser_1.full_name(), subparser_2_name)
    );
}

// --- version ---

TEST_CASE_FIXTURE(test_argument_parser_cfg, "version() setter should update the version member") {
    CHECK(sut.version().empty()); // default value

    sut.version(test_version);
    CHECK_EQ(sut.version(), test_version);
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg,
    "version() setter should throw if the version string contains control characters"
) {
    const std::string expected_msg =
        "The program version cannot contain control characters (line breaks, tabs, etc.)!";

    CHECK_THROWS_WITH_AS(sut.version("1.0\nAlpha"), expected_msg.c_str(), invalid_configuration);
    CHECK_THROWS_WITH_AS(sut.version("1.0\tAlpha"), expected_msg.c_str(), invalid_configuration);
}

TEST_CASE_FIXTURE(test_argument_parser_cfg, "version() setter should allow standard spaces") {
    const std::string version_with_spaces = "v0.1.0 alpha";

    REQUIRE_NOTHROW(sut.version(version_with_spaces));
    CHECK_EQ(sut.version(), version_with_spaces);
}

// --- description ---

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "description() getter should return an empty string by default"
) {
    CHECK(sut.description().empty());
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "description() setter should update the description member"
) {
    sut.description(test_description);
    CHECK_EQ(sut.description(), test_description);
}

// --- is_verbose ---

TEST_CASE_FIXTURE(test_argument_parser_cfg, "is_verbose() should return false by default") {
    CHECK_FALSE(sut.is_verbose());
}

TEST_CASE_FIXTURE(test_argument_parser_cfg, "verbose() setter should update the verbosity mode") {
    sut.verbose();
    CHECK(sut.is_verbose());

    sut.verbose(false);
    CHECK_FALSE(sut.is_verbose());
}

// --- unknown_arguments_policy ---

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "unknown_arguments_policy() getter should return fail by default"
) {
    CHECK_EQ(sut.unknown_arguments_policy(), argon::unknown_policy::fail);
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "unknown_arguments_policy() setter should update the policy member"
) {
    sut.unknown_arguments_policy(argon::unknown_policy::warn);
    CHECK_EQ(sut.unknown_arguments_policy(), argon::unknown_policy::warn);

    sut.unknown_arguments_policy(argon::unknown_policy::ignore);
    CHECK_EQ(sut.unknown_arguments_policy(), argon::unknown_policy::ignore);

    sut.unknown_arguments_policy(argon::unknown_policy::as_values);
    CHECK_EQ(sut.unknown_arguments_policy(), argon::unknown_policy::as_values);
}

// --- flag_char ---

TEST_CASE_FIXTURE(test_argument_parser_cfg, "flag_char() getter should return '-' by default") {
    CHECK_EQ(sut.flag_char(), '-');
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "flag_char() setter should throw if the parser already has arguments"
) {
    sut.add_positional_argument("arg1");
    sut.add_optional_argument("arg2");

    CHECK_THROWS_WITH_AS(
        sut.flag_char('/'),
        "The flag character must be set before adding any arguments!",
        invalid_configuration
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg,
    "flag_char() setter should throw if the given character is not a printable ASCII character"
) {
    CHECK_THROWS_WITH_AS(
        sut.flag_char('\n'),
        "The flag character must be a printable ASCII character!",
        invalid_configuration
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg,
    "flag_char() setter should throw if the given character is the same as the assignment character"
) {
    CHECK_THROWS_WITH_AS(
        sut.flag_char('='),
        "The flag character cannot be the same as the assignment character!",
        invalid_configuration
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "flag_char() setter should update the flag character member"
) {
    sut.flag_char('/');
    CHECK_EQ(sut.flag_char(), '/');
}

// --- assign_char ---

TEST_CASE_FIXTURE(test_argument_parser_cfg, "assign_char() getter should return '='") {
    CHECK_EQ(argon::argument_parser::assign_char(), '=');
}

// --- formatting ---

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "formatting() should apply styles in print_help() output"
) {
    constexpr argon::format_config cfg{
        .indent_width = 2u,
        .max_line_width = 80ull,
        .base_style = {.fg = {{.r = 200, .g = 200, .b = 200}}},
        .header_style = {.fg = {{.r = 255, .g = 200, .b = 0}}, .bold = true},
        .arg_style = {.fg = {{.r = 0, .g = 255, .b = 255}}}
    };
    sut.description("Sample parser description.");
    sut.add_positional_argument("input").help("Input file");
    sut.formatting(cfg);

    CHECK_EQ(sut.formatting().header_style, cfg.header_style);
    CHECK_EQ(sut.formatting().arg_style, cfg.arg_style);

    std::ostringstream oss;
    sut.print_help(false, oss);
    const std::string output = oss.str();

    CHECK(
        output.find(
            argon::detail::apply_style(std::format("Program: {}", program_name), cfg.header_style)
        )
        != std::string::npos
    );
    CHECK(
        output.find(argon::detail::apply_style("  Sample parser description.", cfg.base_style))
        != std::string::npos
    );
    CHECK(
        output.find(argon::detail::apply_style("Positional Arguments:", cfg.header_style))
        != std::string::npos
    );
    CHECK(output.find(argon::detail::apply_style("input", cfg.arg_style)) != std::string::npos);
}

// --- handler ---

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "handler() getter should return an empty function by default"
) {
    CHECK_FALSE(static_cast<bool>(sut.handler()));
}

TEST_CASE_FIXTURE(
    test_argument_parser_cfg, "handler() setter should update and clear the handler callback"
) {
    bool called = false;
    argon::argument_parser::handler_type fn = [&](const argon::argument_parser&) { called = true; };
    auto& ref = sut.handler(fn);
    CHECK_EQ(&ref, &sut);
    REQUIRE(static_cast<bool>(sut.handler()));

    sut.handler()(sut);
    CHECK(called);

    sut.handler(nullptr);
    CHECK_FALSE(static_cast<bool>(sut.handler()));
}

TEST_SUITE_END(); // test_argument_parser_cfg
