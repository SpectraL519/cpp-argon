#include "argument_parser_test_fixture.hpp"
#include "doctest.h"
#include "utility.hpp"

using namespace argon_testing;
using namespace argon::nargs;
using argon::invalid_configuration;
using argon::lookup_failure;
using argon::parsing_failure;
using argon::unknown_policy;

TEST_SUITE_BEGIN("test_argument_parser_parse_args");

struct test_argument_parser_parse_args : public argument_parser_test_fixture {
    const std::string_view test_program_name = "test-program";

    const std::size_t no_args = 0ull;
    const std::size_t n_positional_args = 3ull;
    const std::size_t n_optional_args = n_positional_args;
    const std::size_t n_args_total = n_positional_args + n_optional_args;
    const std::size_t last_pos_arg_idx = n_positional_args - 1ull;
    const std::size_t first_opt_arg_idx = n_positional_args;

    const std::string invalid_arg_name = "invalid_arg";

    const std::string positional_name = "positional_arg";
    const std::string optional_primary_name = "optional_arg";
    const std::string optional_secondary_name = "oa";

    const std::optional<std::string> optional_primary_name_opt = optional_primary_name;
    const std::optional<std::string> optional_secondary_name_opt = optional_secondary_name;

    const char flag_char = '-';

    const std::string empty_str;
};

// _tokenize

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "_tokenize should return an empty vector for no command-line arguments"
) {
    const auto argc = get_argc(no_args, no_args);
    auto argv = init_argv(no_args, no_args);

    const auto args = tokenize(argc, argv);

    CHECK(args.empty());

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "_tokenize should return a vector of correct arguments"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    const auto arg_tokens = tokenize(argc, argv);

    REQUIRE_EQ(arg_tokens.size(), get_args_length(n_positional_args, n_optional_args));

    for (std::size_t i = 0; i < n_positional_args; ++i) {
        REQUIRE_EQ(arg_tokens.at(i).type, argument_token::t_value);
        CHECK_EQ(arg_tokens.at(i).value, init_arg_value(i));
    }

    std::size_t opt_arg_idx = n_positional_args;
    for (std::size_t i = n_positional_args; i < arg_tokens.size(); i += 2ull) {
        REQUIRE_EQ(arg_tokens.at(i).type, argument_token::t_flag_primary);
        const auto stripped_flag = strip_flag_prefix(arg_tokens.at(i));
        CHECK(init_arg_name(opt_arg_idx).match(stripped_flag));

        REQUIRE_EQ(arg_tokens.at(i + 1ull).type, argument_token::t_value);
        CHECK_EQ(arg_tokens.at(i + 1ull).value, init_arg_value(opt_arg_idx));

        ++opt_arg_idx;
    }

    free_argv(argc, argv);
}

// _parse_args_impl

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "_parse_args_impl should treat non-positional values specified without an argument flag "
    "present before as unknown arguments"
) {
    add_arguments(n_positional_args, n_optional_args);

    auto argv_vec = init_argv_vec(n_positional_args, n_optional_args, false);
    argv_vec.erase(std::next(argv_vec.begin(), static_cast<std::ptrdiff_t>(first_opt_arg_idx)));

    CHECK_NOTHROW(parse_args_impl(argv_vec.begin(), argv_vec.end()));
    CHECK_NE(
        std::ranges::find(state.unknown_args, init_arg_value(first_opt_arg_idx)),
        state.unknown_args.end()
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "_parse_args_impl should not detect any unknown arguments for correct command-line argument "
    "list"
) {
    add_arguments(n_positional_args, n_optional_args);
    auto argv_vec = init_argv_vec(n_positional_args, n_optional_args, false);

    CHECK_NOTHROW(parse_args_impl(argv_vec.begin(), argv_vec.end()));
    CHECK(state.unknown_args.empty());
}

// _get_argument

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "_get_argument should throw if there is no argument with given name present"
) {
    add_arguments(n_positional_args, n_optional_args);
    CHECK_THROWS_AS(discard(get_argument(invalid_arg_name)), lookup_failure);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "_get_argument should return valid argument if there is an argument with the given name"
) {
    add_arguments(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i)
        CHECK(get_argument(init_arg_name_primary(i)));

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        CHECK(get_argument(init_arg_name_primary(i)));
        CHECK(get_argument(init_arg_name_secondary(i)));
    }
}

// parse_args

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when there is not enough positional values"
) {
    add_arguments(n_positional_args, n_optional_args);

    auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv_vec = init_argv_vec(n_positional_args, n_optional_args);

    // remove the last positional value
    --argc;
    argv_vec.erase(std::next(argv_vec.begin(), static_cast<std::ptrdiff_t>(last_pos_arg_idx)));

    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        required_argument_not_parsed_msg(argument_name{init_arg_name_primary(last_pos_arg_idx)})
            .c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw if a required positional argument is defined after a non-required "
    "posisitonal argument"
) {
    const auto non_required_arg_name = init_arg_name_primary(0ull);
    sut.add_positional_argument(non_required_arg_name).required(false);

    const auto required_arg_name = init_arg_name_primary(1ull);
    sut.add_positional_argument(required_arg_name);

    const auto argc = get_argc(no_args, no_args);
    auto argv = init_argv(no_args, no_args);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        std::format(
            "Required positional argument [{}] cannot be defined after a non-required positional "
            "argument [{}].",
            required_arg_name,
            non_required_arg_name
        )
            .c_str(),
        invalid_configuration
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "parse_args should throw if unknown arguments are detected"
) {
    add_optional_args(n_optional_args, n_positional_args, [](auto& opt_arg) {
        opt_arg.nargs(0ull);
    });

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    std::vector<std::string> unknown_args;
    unknown_args.reserve(n_args_total);
    for (std::size_t i = 0ull; i < n_args_total; ++i)
        unknown_args.emplace_back(init_arg_value(i));

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        std::format(
            "Failed to deduce the argument for values [{}]", argon::util::join(unknown_args)
        )
            .c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when there is no value specified for a required optional argument"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto required_arg_name = init_arg_name(n_args_total, flag_char);
    sut.add_optional_argument(required_arg_name.primary(), required_arg_name.secondary()).required();

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        required_argument_not_parsed_msg(required_arg_name).c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an optional argument's nvalues is not in a specified range"
) {
    add_arguments(n_positional_args, n_optional_args);

    auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    const auto range_arg_name = init_arg_name(n_args_total, flag_char);
    sut.add_optional_argument(range_arg_name.primary(), range_arg_name.secondary())
        .nargs(at_least(1ull));

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::invalid_nvalues(range_arg_name, std::weak_ordering::less).what(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an unrecognized argument flag is used"
) {
    add_arguments(no_args, no_args);

    constexpr std::size_t n_opt_clargs = 1ull;
    constexpr std::size_t opt_arg_idx = 0ull;

    auto argc = get_argc(no_args, n_opt_clargs);
    auto argv = init_argv(no_args, n_opt_clargs);

    const auto unknown_arg_flag = init_arg_flag_primary(opt_arg_idx);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(unknown_arg_flag).what(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an optional argument's flag uses the correct name but an "
    "incorrect flag prefix"
) {
    constexpr std::size_t n_opt_args = 1ull;
    constexpr std::size_t opt_arg_idx = 0ull;
    add_arguments(no_args, n_opt_args);

    auto argc = get_argc(no_args, n_opt_args);
    auto argv_vec = init_argv_vec(no_args, n_opt_args);

    const auto opt_arg_name = init_arg_name(opt_arg_idx);

    std::string invalid_flag;

    SUBCASE("primary name with a secondary flag prefix") {
        invalid_flag = "-" + opt_arg_name.primary();
    }
    SUBCASE("secondary name with a primary flag prefix") {
        invalid_flag = "--" + opt_arg_name.secondary();
    }

    CAPTURE(invalid_flag);

    auto arg_flag_it = std::ranges::find(argv_vec, init_arg_flag_primary(opt_arg_idx));
    if (arg_flag_it == argv_vec.end())
        FAIL("could not find the optional argument flag");

    *arg_flag_it = invalid_flag;
    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(invalid_flag).what(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw if the number of positional values are correct and all required "
    "optional arguments have values"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto required_arg_name = init_arg_name(n_args_total);
    sut.add_optional_argument(required_arg_name.primary(), required_arg_name.secondary()).required();

    int argc = 0;
    char** argv = nullptr;

    SUBCASE("all arguments have values") {
        const auto n_optional_args_curr = n_optional_args + 1ull;
        argc = get_argc(n_positional_args, n_optional_args_curr);
        argv = init_argv(n_positional_args, n_optional_args_curr);
    }
    SUBCASE("only the necessary arguments have values") {
        const auto n_optional_args_curr = 1ull;

        argc = get_argc(n_positional_args, n_optional_args_curr);

        auto argv_vec = init_argv_vec(n_positional_args, n_optional_args_curr);
        argv_vec[static_cast<std::size_t>(argc - 2)] = init_arg_flag_primary(n_args_total);
        argv_vec[static_cast<std::size_t>(argc - 1)] = init_arg_value(n_args_total);

        argv = to_char_2d_array(argv_vec);
    }

    CAPTURE(argc);
    CAPTURE(argv);

    CHECK_NOTHROW(sut.parse_args(argc, argv));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw if there is a positional argument which has the "
    "suppress_arg_checks "
    "option enabled and is used"
) {
    const std::size_t n_positional_args = 1ull;
    const auto bypass_required_arg_name = init_arg_name(n_positional_args - 1ull).primary();
    sut.add_positional_argument(bypass_required_arg_name).required(false).suppress_arg_checks();
    const std::string bypass_required_arg_value = "bypass_required_arg_value";

    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        sut.add_optional_argument(init_arg_name(n_positional_args + i).primary()).required();

    std::vector<std::string> argv_vec{"program", bypass_required_arg_value};
    const int argc = static_cast<int>(argv_vec.size());
    const auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));
    CHECK_EQ(sut.value(bypass_required_arg_name), bypass_required_arg_value);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw if there is an optional argument which has the "
    "suppress_arg_checks "
    "option enabled and is used"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto bypass_required_arg_name = init_arg_name(n_args_total);
    sut.add_optional_argument<bool>(
           bypass_required_arg_name.primary(), bypass_required_arg_name.secondary()
    )
        .default_values(false)
        .implicit_values(true)
        .suppress_arg_checks();

    std::string arg_flag;

    SUBCASE("primary flag") {
        arg_flag = init_arg_flag_primary(n_args_total);
    }
    SUBCASE("secondary flag") {
        arg_flag = init_arg_flag_secondary(n_args_total);
    }

    CAPTURE(arg_flag);

    std::vector<std::string> argv_vec{"program", arg_flag};
    const int argc = static_cast<int>(argv_vec.size());
    const auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));
    CHECK(sut.value<bool>(bypass_required_arg_name.primary()));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "parse_args should consume free values at various positions"
) {
    add_positional_args(n_positional_args);
    add_optional_args(n_optional_args, n_positional_args, [](auto& arg) { arg.nargs(1ull); });

    std::vector<std::string> argv_vec{"program"};

    SUBCASE("at the beginning") {
        for (std::size_t i = 0ull; i < n_positional_args; ++i)
            argv_vec.emplace_back(init_arg_value(i));

        for (std::size_t i = n_positional_args; i < n_args_total; ++i) {
            argv_vec.emplace_back(init_arg_flag_primary(i));
            argv_vec.emplace_back(init_arg_value(i));
        }
    }

    SUBCASE("mixed with optional args (front)") {
        for (std::size_t i = 0ull; i < n_positional_args; ++i) {
            argv_vec.emplace_back(init_arg_value(i));
            argv_vec.emplace_back(init_arg_flag_primary(i + n_positional_args));
            argv_vec.emplace_back(init_arg_value(i + n_positional_args));
        }
    }

    SUBCASE("mixed with optional args (back)") {
        for (std::size_t i = 0ull; i < n_positional_args; ++i) {
            argv_vec.emplace_back(init_arg_flag_primary(i + n_positional_args));
            argv_vec.emplace_back(init_arg_value(i + n_positional_args));
            argv_vec.emplace_back(init_arg_value(i));
        }
    }

    SUBCASE("at the end") {
        for (std::size_t i = n_positional_args; i < n_args_total; ++i) {
            argv_vec.emplace_back(init_arg_flag_primary(i));
            argv_vec.emplace_back(init_arg_value(i));
        }

        for (std::size_t i = 0ull; i < n_positional_args; ++i)
            argv_vec.emplace_back(init_arg_value(i));
    }

    CAPTURE(argv_vec);

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    sut.parse_args(argc, argv);

    for (std::size_t i = 0ull; i < n_positional_args; ++i) {
        const auto arg_name = init_arg_name_primary(i);
        REQUIRE(sut.has_value(arg_name));
        CHECK_EQ(sut.value(arg_name), init_arg_value(i));
    }

    free_argv(argc, argv);
}

// parse_known_args

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_known_args should return an empty vector for a correct command-line argument list"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto required_arg_name = init_arg_name(n_args_total);
    sut.add_optional_argument(required_arg_name.primary(), required_arg_name.secondary()).required();

    int argc = 0;
    char** argv = nullptr;

    SUBCASE("all arguments have values") {
        const auto n_optional_args_curr = n_optional_args + 1ull;
        argc = get_argc(n_positional_args, n_optional_args_curr);
        argv = init_argv(n_positional_args, n_optional_args_curr);
    }
    SUBCASE("only the necessary arguments have values") {
        const auto n_optional_args_curr = 1ull;

        argc = get_argc(n_positional_args, n_optional_args_curr);

        auto argv_vec = init_argv_vec(n_positional_args, n_optional_args_curr);
        argv_vec[static_cast<std::size_t>(argc - 2)] = init_arg_flag_primary(n_args_total);
        argv_vec[static_cast<std::size_t>(argc - 1)] = init_arg_value(n_args_total);

        argv = to_char_2d_array(argv_vec);
    }

    CAPTURE(argc);
    CAPTURE(argv);

    std::vector<std::string> unknown_args;
    CHECK_NOTHROW(unknown_args = sut.parse_known_args(argc, argv));
    CHECK(unknown_args.empty());

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_known_args should return a list of unknown command-line arguments"
) {
    add_optional_args(n_optional_args, n_positional_args, [](auto& opt_arg) {
        opt_arg.nargs(0ull);
    });

    const auto argc = get_argc(n_positional_args, n_optional_args + 1ull);
    const auto argv_vec = init_argv_vec(n_positional_args, n_optional_args + 1ull);
    auto argv = to_char_2d_array(argv_vec);

    std::vector<std::string> expected_unknown_args;
    expected_unknown_args.reserve(n_args_total + 2ull);
    for (std::size_t i = 0ull; i < n_args_total; ++i)
        expected_unknown_args.emplace_back(init_arg_value(i));

    // unrecognized argument flags should also be treated as unknown arguments
    const std::size_t unknown_opt_arg_idx = n_args_total;
    expected_unknown_args.emplace_back(init_arg_flag_primary(unknown_opt_arg_idx));
    expected_unknown_args.emplace_back(init_arg_value(unknown_opt_arg_idx));

    std::vector<std::string> unknown_args;
    CHECK_NOTHROW(unknown_args = sut.parse_known_args(argc, argv));
    CHECK_EQ(unknown_args, expected_unknown_args);

    free_argv(argc, argv);
}

// has_value

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "has_value should return false if there is no argument with given name present"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));
    CHECK_THROWS_AS(discard(sut.has_value(invalid_arg_name)), lookup_failure);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "has_value should return false when an argument has no values"
) {
    add_arguments(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i)
        CHECK_FALSE(sut.has_value(init_arg_name_primary(i)));

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        CHECK_FALSE(sut.has_value(init_arg_name_primary(i)));
        CHECK_FALSE(sut.has_value(init_arg_name_secondary(i)));
    }
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "has_value should return true if a value has been parsed for the argument"
) {
    add_arguments(n_positional_args, n_optional_args);

    const int argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    for (std::size_t i = 0ull; i < n_positional_args; ++i)
        CHECK(sut.has_value(init_arg_name_primary(i)));

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        CHECK(sut.has_value(init_arg_name_primary(i)));
        CHECK(sut.has_value(init_arg_name_secondary(i)));
    }

    free_argv(argc, argv);
}

// count

TEST_CASE_FIXTURE(test_argument_parser_parse_args, "count should return 0 by default") {
    add_arguments(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i)
        CHECK_EQ(sut.count(init_arg_name_primary(i)), 0ull);

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        CHECK_EQ(sut.count(init_arg_name_primary(i)), 0ull);
        CHECK_EQ(sut.count(init_arg_name_secondary(i)), 0ull);
    }
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "count should throw if there is no argument with given name present"
) {
    add_arguments(n_positional_args, n_optional_args);
    CHECK_THROWS_AS(discard(sut.count(invalid_arg_name)), lookup_failure);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "count should return the number of argument's flag usage"
) {
    // prepare sut
    sut.add_positional_argument(positional_name);
    sut.add_optional_argument(optional_primary_name, optional_secondary_name)
        .nargs(argon::nargs::any());

    // expected values
    const std::size_t positional_count = 1ull;
    const std::size_t optional_count = 4ull;

    // prepare argc and argv
    std::vector<std::string> argv_vec{"program", "positional_arg_value"};

    const std::string optional_arg_flag = "--" + optional_primary_name;
    const std::string optional_arg_value = optional_primary_name + "_value";
    for (std::size_t i = 0ull; i < optional_count; ++i) {
        argv_vec.push_back(optional_arg_flag);
        if (i % 2ull == 0)
            argv_vec.push_back(optional_arg_value);
    }

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    // test count
    CHECK_EQ(sut.count(positional_name), positional_count);
    CHECK_EQ(sut.count(optional_primary_name), optional_count);

    // free argv
    free_argv(argc, argv);
}

// value

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value() should throw if there is no argument with given name present"
) {
    add_arguments(n_positional_args, n_optional_args);
    CHECK_THROWS_AS(discard(sut.value(invalid_arg_name)), argon::lookup_failure);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value() should throw if no value has been parsed for an argument"
) {
    add_arguments(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i)
        CHECK_THROWS_AS(discard(sut.value(init_arg_name_primary(i))), std::logic_error);

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        CHECK_THROWS_AS(discard(sut.value(init_arg_name_primary(i))), std::logic_error);
        CHECK_THROWS_AS(discard(sut.value(init_arg_name_secondary(i))), std::logic_error);
    }
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value() should throw if an argument has a value but the given type is invalid"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    using invalid_value_type = int;

    for (std::size_t i = 0ull; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_THROWS_AS(
            discard(sut.value<invalid_value_type>(arg_name.primary())), argon::type_error
        );
    }

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value() should return a correct value when the argument name is valid and its value has been "
    "parsed"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    for (std::size_t i = 0ull; i < n_positional_args; ++i) {
        const auto arg_name = init_arg_name_primary(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name));
        CHECK_EQ(sut.value(arg_name), arg_value);
    }

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_EQ(sut.value(arg_name.primary()), arg_value);
        CHECK_EQ(sut.value(arg_name.secondary()), arg_value);
    }

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value() should return a correct value for an optional argument when the name is valid and the "
    "argument has a predefined value"
) {
    for (std::size_t i = 0ull; i < n_optional_args; ++i) {
        const auto arg_name = init_arg_name(i);
        sut.add_optional_argument(arg_name.primary(), arg_name.secondary())
            .default_values(init_arg_value(i));
    }

    for (std::size_t i = 0ull; i < n_optional_args; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_EQ(sut.value(arg_name.primary()), arg_value);
        CHECK_EQ(sut.value(arg_name.secondary()), arg_value);
    }
}

// value_or

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should throw if there is no argument with given name present"
) {
    add_arguments(n_positional_args, n_optional_args);
    CHECK_THROWS_AS(discard(sut.value_or(invalid_arg_name, empty_str)), argon::lookup_failure);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should throw if an argument has a value but the given type is invalid"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    using invalid_value_type = int;

    for (std::size_t i = 0ull; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_THROWS_AS(
            discard(sut.value_or<invalid_value_type>(arg_name.primary(), invalid_value_type{})),
            argon::type_error
        );
    }

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should return a correct value when the argument name is valid and its value has "
    "been parsed"
) {
    add_arguments(n_positional_args, n_optional_args);

    const auto argc = get_argc(n_positional_args, n_optional_args);
    auto argv = init_argv(n_positional_args, n_optional_args);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    for (std::size_t i = 0ull; i < n_positional_args; ++i) {
        const auto arg_name = init_arg_name_primary(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name));
        CHECK_EQ(sut.value_or(arg_name, empty_str), arg_value);
    }

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_EQ(sut.value_or(arg_name.primary(), empty_str), arg_value);
        CHECK_EQ(sut.value_or(arg_name.secondary(), empty_str), arg_value);
    }

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should return a correct value for an optional argument when the name is valid and "
    "the argument has a predefined value"
) {
    for (std::size_t i = 0ull; i < n_optional_args; ++i) {
        const auto arg_name = init_arg_name(i);
        sut.add_optional_argument(arg_name.primary(), arg_name.secondary())
            .default_values(init_arg_value(i));
    }

    for (std::size_t i = 0ull; i < n_optional_args; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto arg_value = init_arg_value(i);

        REQUIRE(sut.has_value(arg_name.primary()));
        CHECK_EQ(sut.value_or(arg_name.primary(), empty_str), arg_value);
        CHECK_EQ(sut.value_or(arg_name.secondary(), empty_str), arg_value);
    }
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should return an instance of the specified type initialized from the given default "
    "value if no value has been parsed for an argument and it doesn't have a predefined value "
    "(optional)"
) {
    using value_type = int;
    using default_value_type = short;

    add_arguments<value_type>(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i) {
        const auto fallback_value = static_cast<default_value_type>(2 * i);
        CHECK_EQ(
            sut.value_or<value_type>(init_arg_name_primary(i), fallback_value), fallback_value
        );
    }

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto fallback_value = static_cast<default_value_type>(2 * i);

        CHECK_EQ(sut.value_or<value_type>(arg_name.primary(), fallback_value), fallback_value);
        CHECK_EQ(sut.value_or<value_type>(arg_name.secondary(), fallback_value), fallback_value);
    }
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "value_or() should return the given default value if no value has been parsed for an argument "
    "and it doesn't have a predefined value (optional)"
) {
    add_arguments(n_positional_args, n_optional_args);

    for (std::size_t i = 0ull; i < n_positional_args; ++i) {
        const auto fallback_value = init_arg_value(i);
        CHECK_EQ(sut.value_or(init_arg_name_primary(i), fallback_value), fallback_value);
    }

    for (std::size_t i = first_opt_arg_idx; i < n_args_total; ++i) {
        const auto arg_name = init_arg_name(i);
        const auto fallback_value = init_arg_value(i);

        CHECK_EQ(sut.value_or(arg_name.primary(), fallback_value), fallback_value);
        CHECK_EQ(sut.value_or(arg_name.secondary(), fallback_value), fallback_value);
    }
}

// values: positional arguments

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [positional arguments] should return an empty vector if an argument has no values"
) {
    sut.add_positional_argument(positional_name);
    CHECK(sut.values(positional_name).empty());
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [positional arguments] should throw when an argument has values but the given type "
    "is invalid"
) {
    sut.add_positional_argument(positional_name);

    // prepare argc & argv
    const int argc = get_argc(1ull, no_args);
    auto argv = init_argv(1ull, no_args);

    // parse args
    sut.parse_args(argc, argv);

    CHECK_THROWS_AS(
        discard(sut.values<invalid_argument_value_type>(positional_name)), argon::type_error
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [positional arguments] should return a vector containing the predefined values of an "
    "argument if no values for an argument have been parsed"
) {
    const std::vector<std::string> default_values{"default_value_1", "default_value_2"};

    sut.add_positional_argument(positional_name).default_values(default_values);

    // prepare argc & argv
    const int argc = get_argc(no_args, no_args);
    auto argv = init_argv(no_args, no_args);

    // parse args
    sut.parse_args(argc, argv);

    const auto& stored_values = sut.values(positional_name);

    REQUIRE_EQ(stored_values.size(), default_values.size());
    CHECK_EQ(stored_values, default_values);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [positional arguments] should return a correct vector of values when there is an "
    "argument with a given name and has parsed values"
) {
    sut.add_positional_argument(positional_name).nargs(any());

    // prepare argc & argv
    const std::size_t n_positional_values = 3ull;
    std::vector<std::string> positional_arg_values;
    positional_arg_values.reserve(n_positional_values);
    for (std::size_t i = 0ull; i < n_positional_values; ++i)
        positional_arg_values.emplace_back(std::format("positional_value_{}", i + 1ull));

    std::vector<std::string> argv_vec{"program"};
    argv_vec.insert(argv_vec.end(), positional_arg_values.begin(), positional_arg_values.end());

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    const auto& stored_values = sut.values(positional_name);

    REQUIRE_EQ(stored_values.size(), positional_arg_values.size());
    CHECK_EQ(stored_values, positional_arg_values);

    free_argv(argc, argv);
}

// values: optional arguments

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [optional arguments] should return an empty vector if an argument has no values"
) {
    sut.add_optional_argument(optional_primary_name, optional_secondary_name);

    CHECK(sut.values(optional_primary_name).empty());
    CHECK(sut.values(optional_secondary_name).empty());
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [optional arguments] should throw when an argument has values but the given type is "
    "invalid"
) {
    sut.add_optional_argument(optional_primary_name, optional_secondary_name).nargs(at_least(1));

    // prepare argc & argv
    const std::string optional_arg_flag = "--" + optional_primary_name;
    const std::string optional_arg_value = optional_primary_name + "_value";
    std::vector<std::string> argv_vec{
        "program", optional_arg_flag, optional_arg_value, optional_arg_value
    };

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    CHECK_THROWS_AS(
        discard(sut.values<invalid_argument_value_type>(optional_primary_name)), argon::type_error
    );
    CHECK_THROWS_AS(
        discard(sut.values<invalid_argument_value_type>(optional_secondary_name)), argon::type_error
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [optional arguments] should return a vector containing the predefined values of an "
    "argument if no values for an argument have been parsed"
) {
    const std::vector<std::string> default_values{"default_value_1", "default_value_2"};
    const std::vector<std::string> implicit_values{"implicit_value_1", "implicit_value_2"};

    sut.add_optional_argument(optional_primary_name, optional_secondary_name)
        .default_values(default_values)
        .implicit_values(implicit_values);

    // prepare argc & argv
    std::vector<std::string> argv_vec{"program"};
    std::vector<std::string> expected_values;

    SUBCASE("default_values") {
        expected_values = default_values;
    }

    SUBCASE("implicit_values") {
        expected_values = implicit_values;

        const auto optional_arg_flag = "--" + optional_primary_name;
        argv_vec.push_back(optional_arg_flag);
    }

    CAPTURE(argv_vec);
    CAPTURE(expected_values);

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    const auto& stored_values = sut.values(optional_primary_name);

    REQUIRE_EQ(stored_values.size(), expected_values.size());
    CHECK_EQ(stored_values, expected_values);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "values() [optional arguments] should return a correct vector of values when there is an "
    "argument with a given name and has parsed values"
) {
    sut.add_optional_argument(optional_primary_name, optional_secondary_name).nargs(at_least(1));

    // prepare argc & argv
    const std::string optional_arg_flag = "--" + optional_primary_name;
    const std::string optional_arg_value = optional_primary_name + "_value";

    std::vector<std::string> optional_arg_values{
        optional_arg_value + "_1", optional_arg_value + "_2", optional_arg_value + "_3"
    };

    std::vector<std::string> argv_vec{"program", optional_arg_flag};
    for (const auto& value : optional_arg_values)
        argv_vec.push_back(value);

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    const auto& stored_values = sut.values(optional_primary_name);

    REQUIRE_EQ(stored_values.size(), optional_arg_values.size());
    CHECK_EQ(stored_values, optional_arg_values);

    free_argv(argc, argv);
}

// compound flags

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "argument_parser should throw if an invalid compound flag is used"
) {
    // add arguments
    sut.add_optional_argument("first-arg", "f");
    sut.add_optional_argument("second-arg", "s");
    sut.add_optional_argument("third-arg", "t");

    const std::string invalid_flag = "-abc";
    std::vector<std::string> argv_vec{"program", invalid_flag};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(invalid_flag).what(),
        parsing_failure
    );

    // validate argument usage counts
    CHECK_EQ(sut.count("first-arg"), 0ull);
    CHECK_EQ(sut.count("second-arg"), 0ull);
    CHECK_EQ(sut.count("third-arg"), 0ull);

    // cleanup
    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "argument_parser should properly handle valid compound flags"
) {
    // add arguments
    sut.add_optional_argument("first-arg", "f");
    sut.add_optional_argument("second-arg", "s");
    sut.add_optional_argument("third-arg", "t");

    std::size_t first_arg_count = 0ull;
    std::size_t second_arg_count = 0ull;
    std::size_t third_arg_count = 0ull;
    std::string compound_flag;

    // prepare argc & argv
    SUBCASE("one usage of each argument") {
        compound_flag = "-fst";
        first_arg_count = second_arg_count = third_arg_count = 1ull;
    }
    SUBCASE("complex usage") {
        compound_flag = "-ffstfst";
        first_arg_count = 3ull;
        second_arg_count = third_arg_count = 2ull;
    }

    CAPTURE(first_arg_count);
    CAPTURE(second_arg_count);
    CAPTURE(third_arg_count);
    CAPTURE(compound_flag);

    std::vector<std::string> argv_vec{"program", compound_flag};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    sut.parse_args(argc, argv);

    // validate argument usage counts
    CHECK_EQ(sut.count("first-arg"), first_arg_count);
    CHECK_EQ(sut.count("second-arg"), second_arg_count);
    CHECK_EQ(sut.count("third-arg"), third_arg_count);

    // cleanup
    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "argument_parser should properly handle valid compound flags with group prefixes and suffixes"
) {
    const std::string prefix = "log-";
    const std::string suffix = "-opt";
    auto& group = sut.add_group("Log Group").with_prefix(prefix).with_suffix(suffix);

    // add arguments to the group
    sut.add_optional_argument(group, "verbose", "v").nargs(argon::nargs::any());
    sut.add_optional_argument(group, "quiet", "q");
    sut.add_optional_argument(group, "debug", "d");

    std::size_t verbose_count = 0ull;
    std::size_t quiet_count = 0ull;
    std::size_t debug_count = 0ull;
    std::string compound_flag;

    SUBCASE("one usage of each group argument") {
        compound_flag = "-log-vqd-opt";
        verbose_count = quiet_count = debug_count = 1ull;
    }
    SUBCASE("complex usage with repeated flags") {
        compound_flag = "-log-vvqvd-opt";
        verbose_count = 3ull;
        quiet_count = debug_count = 1ull;
    }

    CAPTURE(verbose_count);
    CAPTURE(quiet_count);
    CAPTURE(debug_count);
    CAPTURE(compound_flag);

    std::vector<std::string> argv_vec{"program", compound_flag};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // parse args
    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    // validate argument usage counts
    CHECK_EQ(sut.count("log-verbose-opt"), verbose_count);
    CHECK_EQ(sut.count("log-quiet-opt"), quiet_count);
    CHECK_EQ(sut.count("log-debug-opt"), debug_count);

    // cleanup
    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "argument_parser should fall back to standard compound parsing if a group prefix overlaps but "
    "the token is not a valid group compound"
) {
    // Create a group with the prefix "log"
    auto& log_group = sut.add_group("Log Group").with_prefix("log");
    sut.add_optional_argument(log_group, "dummy", "d");

    // Create normal arguments (not in the group) that happen to spell "log"
    sut.add_optional_argument("list", "l");
    sut.add_optional_argument("output", "o");
    sut.add_optional_argument("generate", "g");

    // The token is "-log".
    // It starts with the group prefix "log", but leaving an empty middle "" or matching "g" as a middle fails group matching.
    // It should safely fall back to the default group and parse as standard '-l', '-o', '-g'.
    std::vector<std::string> argv_vec{"program", "-log"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK_EQ(sut.count("list"), 1ull);
    CHECK_EQ(sut.count("output"), 1ull);
    CHECK_EQ(sut.count("generate"), 1ull);
    CHECK_EQ(sut.count("logdummy"), 0ull); // Ensure the group argument wasn't touched

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "argument_parser should throw if an invalid compound group flag is used"
) {
    auto& group = sut.add_group("Log Group").with_prefix("log-");
    sut.add_optional_argument(group, "verbose", "v");
    sut.add_optional_argument(group, "debug", "d");

    // 'x' is not a valid secondary flag in this group
    const std::string invalid_flag = "-log-vdx";
    std::vector<std::string> argv_vec{"program", invalid_flag};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(invalid_flag).what(),
        parsing_failure
    );

    CHECK_EQ(sut.count("log-verbose"), 0ull);
    CHECK_EQ(sut.count("log-debug"), 0ull);

    free_argv(argc, argv);
}

// greedy arguments

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "greedy arguments should consume all command-line values until their upper nargs bound is "
    "reached regardless of the tokens' types"
) {
    const std::string greedy_arg_name = "greedy";
    const std::string actual_value = "value";

    const std::size_t n_greedily_consumed_values = 3ull;
    const std::size_t greedy_nargs_bound = 1ull + n_greedily_consumed_values;
    const std::size_t opt_begin_idx = 0ull;

    std::vector<std::string> argv_vec{"program"};

    SUBCASE("greedy positional argument") {
        sut.add_positional_argument(greedy_arg_name).greedy().nargs(greedy_nargs_bound);
        argv_vec.emplace_back(actual_value);
    }
    SUBCASE("greedy optional arg") {
        sut.add_optional_argument(greedy_arg_name).greedy().nargs(greedy_nargs_bound);
        argv_vec.emplace_back(std::format("--{}", greedy_arg_name));
        argv_vec.emplace_back(actual_value);
    }

    CAPTURE(sut);
    CAPTURE(argv_vec);

    add_optional_args(n_greedily_consumed_values, opt_begin_idx);

    // add the greedily consumed flags
    std::vector<std::string> expected_greedy_arg_values{actual_value};
    for (std::size_t i = opt_begin_idx; i < n_greedily_consumed_values; ++i) {
        expected_greedy_arg_values.emplace_back(init_arg_flag_primary(i));
        argv_vec.emplace_back(init_arg_flag_primary(i));
    }

    // add the normally parsed flags
    const std::size_t expected_opt_count = 1ull;
    for (std::size_t i = opt_begin_idx; i < n_greedily_consumed_values; ++i)
        argv_vec.emplace_back(init_arg_flag_primary(i));

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK_EQ(sut.values(greedy_arg_name), expected_greedy_arg_values);
    for (std::size_t i = opt_begin_idx; i < n_greedily_consumed_values; ++i)
        CHECK_EQ(sut.count(init_arg_name_primary(i)), expected_opt_count);

    free_argv(argc, argv);
}

// unknown_arguments_policy

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an unrecognized argument flag is used with the default unknown "
    "arguments handling policy (fail)"
) {
    add_arguments(no_args, no_args);

    constexpr std::size_t n_opt_clargs = 1ull;
    constexpr std::size_t opt_arg_idx = 0ull;

    auto argc = get_argc(no_args, n_opt_clargs);
    auto argv = init_argv(no_args, n_opt_clargs);

    const auto unknown_arg_name = init_arg_flag_primary(opt_arg_idx);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(unknown_arg_name).what(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an unrecognized argument flag is used with the default unknown "
    "arguments handling policy (fail)"
) {
    const auto unknown_arg_flag = "--unknown";
    const std::vector<std::string> argv_vec{"program", unknown_arg_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        parsing_failure::unknown_argument(unknown_arg_flag).what(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should print a warning to std::cerr when an unrecognized argument flag is used "
    "with the warn unknown arguments handling policy"
) {
    sut.unknown_arguments_policy(unknown_policy::warn);

    const auto unknown_arg_flag = "--unknown";
    const std::vector<std::string> argv_vec{"program", unknown_arg_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // redirect std::cerr
    std::stringstream tmp_buffer;
    auto* cerr_buffer = std::cerr.rdbuf(tmp_buffer.rdbuf());

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK_EQ(
        tmp_buffer.str(),
        std::format("[argon::warning] Unknown argument '{}' will be ignored.\n", unknown_arg_flag)
    );

    free_argv(argc, argv);

    // reset std::cerr
    std::cerr.rdbuf(cerr_buffer);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should do nothing when an unrecognized argument flag is used with the ignore "
    "unknown arguments handling policy"
) {
    sut.unknown_arguments_policy(unknown_policy::ignore);

    const auto unknown_arg_flag = "--unknown";
    const std::vector<std::string> argv_vec{"program", unknown_arg_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // redirect std::cerr
    std::stringstream tmp_buffer;
    auto* cerr_buffer = std::cerr.rdbuf(tmp_buffer.rdbuf());

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK_EQ(tmp_buffer.str(), "");

    free_argv(argc, argv);

    // reset std::cerr
    std::cerr.rdbuf(cerr_buffer);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should treat an unrecognized argument flag as a value with the as_values unknown "
    "arguments handling policy"
) {
    sut.unknown_arguments_policy(unknown_policy::as_values);
    sut.add_positional_argument("known");

    const auto unknown_arg_flag = "--unknown";
    const std::vector<std::string> argv_vec{"program", unknown_arg_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    CHECK_NOTHROW(sut.parse_args(argc, argv));
    CHECK_EQ(sut.value("known"), unknown_arg_flag);

    free_argv(argc, argv);
}

// flag prefix char

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when an argument flag is used with a prefix character that is not "
    "recognized by the parser"
) {
    sut.flag_char('/');

    const auto invalid_flag = "--invalid";
    const std::vector<std::string> argv_vec{"program", invalid_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        std::format("Failed to deduce the argument for values [{}]", invalid_flag).c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw when an argument flag is used with a prefix character that is "
    "recognized by the parser"
) {
    sut.flag_char('/');

    const auto valid_flag = "/valid";
    sut.add_optional_argument("valid", argon::n_secondary);

    const std::vector<std::string> argv_vec{"program", valid_flag};

    const auto argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));
    CHECK(sut.is_used("valid"));

    free_argv(argc, argv);
}

// assignment character

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should correctly assign values using the assignment character (=)"
) {
    sut.add_optional_argument<int>("number", "n");
    sut.add_optional_argument("string", "s");

    std::vector<std::string> argv_vec{"program", "--number=42", "-s=hello world"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK(sut.has_value("number"));
    CHECK_EQ(sut.value<int>("number"), 42);

    CHECK(sut.has_value("string"));
    CHECK_EQ(sut.value("string"), "hello world");

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should correctly handle multiple values when the first is assigned inline"
) {
    sut.add_optional_argument("names").nargs(argon::nargs::at_least(1));

    std::vector<std::string> argv_vec{"program", "--names=Kowalski", "Wisniewski", "Nowak"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK(sut.has_value("names"));
    CHECK_EQ(sut.count("names"), 1ull);

    const std::vector<std::string> expected_names{"Kowalski", "Wisniewski", "Nowak"};
    CHECK_EQ(sut.values("names"), expected_names);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should correctly assign inline values to the final argument of a compound flag"
) {
    sut.add_flag("verbose", "v");
    sut.add_optional_argument<int>("level", "l");

    std::vector<std::string> argv_vec{"program", "-vvl=5"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK_EQ(sut.count("verbose"), 2ull);
    CHECK(sut.has_value("level"));
    CHECK_EQ(sut.value<int>("level"), 5);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_known_args should preserve the full assignment string for unknown arguments"
) {
    sut.add_optional_argument("known", "k");

    const std::string unknown_arg = "--unknown=invalid_value";
    std::vector<std::string> argv_vec{"program", "--known=valid_value", unknown_arg};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    std::vector<std::string> unknown_args;
    REQUIRE_NOTHROW(unknown_args = sut.parse_known_args(argc, argv));

    CHECK(sut.has_value("known"));
    CHECK_EQ(sut.value("known"), "valid_value");

    REQUIRE_EQ(unknown_args.size(), 1ull);
    CHECK_EQ(unknown_args.front(), unknown_arg);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when spaces around the assignment character lead to invalid values"
) {
    sut.add_optional_argument<int>("number", "n");

    std::vector<std::string> argv_vec{"program", "--number", "=", "42"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        "Cannot parse value `=` for argument [--number, -n].",
        parsing_failure
    );

    free_argv(argc, argv);
}

// argument groups

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw if no arguments from a required group are used"
) {
    const std::string req_gr_name = "Required Group";
    auto& req_gr = sut.add_group(req_gr_name).required();

    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        sut.add_optional_argument(req_gr, init_arg_name_primary(i));

    const int argc = get_argc(no_args, no_args);
    auto argv = init_argv(no_args, no_args);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        std::format("At least one argument from the required group '{}' must be used", req_gr_name)
            .c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should throw when multiple arguments from a mutually exclusive group are used"
) {
    const std::string me_gr_name = "Mutually Exclusive Group";
    auto& me_gr = sut.add_group(me_gr_name).mutually_exclusive();

    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        sut.add_optional_argument(me_gr, init_arg_name_primary(i));

    const int argc = get_argc(no_args, n_optional_args);
    auto argv = init_argv(no_args, n_optional_args);

    CHECK_THROWS_WITH_AS(
        sut.parse_args(argc, argv),
        std::format(
            "At most one argument from the mutually exclusive group '{}' can be used", me_gr_name
        )
            .c_str(),
        parsing_failure
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw when the group requirements are satisfied"
) {
    const std::string req_me_gr_name = "Required & Mutually Exclusive Group";
    auto& req_me_gr = sut.add_group(req_me_gr_name).mutually_exclusive();

    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        sut.add_optional_argument(req_me_gr, init_arg_name_primary(i));

    // required group: >= 1 argument must be used
    // mutually exclusive group: <= 1 argument can be used
    // together: exactly one argument can be used
    std::size_t used_arg_idx = 0ull;
    SUBCASE("used arg = 0") {
        used_arg_idx = 0;
    }
    SUBCASE("used arg = 1") {
        used_arg_idx = 1;
    }
    SUBCASE("used arg = 2") {
        used_arg_idx = 2;
    }
    CAPTURE(used_arg_idx);

    std::vector<std::string> argv_vec = {
        "program", init_arg_flag_primary(used_arg_idx), init_arg_value(used_arg_idx)
    };

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));
    CHECK(sut.count(init_arg_name_primary(used_arg_idx)));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should not throw when the group requirements are not satisfied but a group check "
    "suppressing argument is used"
) {
    const std::string suppressing_arg_name = "suppress";
    sut.add_flag(suppressing_arg_name).suppress_group_checks();

    const std::string req_me_gr_name = "Required & Mutually Exclusive Group";
    auto& req_me_gr = sut.add_group(req_me_gr_name).mutually_exclusive();

    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        sut.add_optional_argument(req_me_gr, init_arg_name_primary(i));

    std::vector<std::string> argv_vec{std::format("--{}", suppressing_arg_name)};

    REQUIRE_NOTHROW(sut.parse_args(argv_vec));
    CHECK(sut.value<bool>(suppressing_arg_name));
    for (std::size_t i = 0ull; i < n_optional_args; ++i)
        CHECK_FALSE(sut.is_used(init_arg_name_primary(i)));
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "parse_args should properly handle group prefixes and suffixes"
) {
    const std::string prefix = "mod_";
    const std::string suffix = "_mod";
    auto& group = sut.add_group("Modified Group").with_prefix(prefix).with_suffix(suffix);

    const std::string pos_base_name = "pos_arg";
    const std::string opt_base_name = "opt_arg";
    const std::string flag_base_name = "flag";

    // Add arguments to the group
    sut.add_positional_argument(group, pos_base_name);
    sut.add_optional_argument(group, opt_base_name);
    sut.add_flag(group, flag_base_name);

    // Deducing the expected registered names
    const std::string expected_pos_name = prefix + pos_base_name + suffix;
    const std::string expected_opt_name = prefix + opt_base_name + suffix;
    const std::string expected_flag_name = prefix + flag_base_name + suffix;

    const std::string pos_val = "positional-value";
    const std::string opt_val = "optional-value";

    std::vector<std::string> argv_vec{
        "program",
        pos_val,
        std::format("--{}", expected_opt_name),
        opt_val,
        std::format("--{}", expected_flag_name),
    };

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    // Verify arguments are parsed and accessible by their formatted names
    CHECK(sut.has_value(expected_pos_name));
    CHECK_EQ(sut.value(expected_pos_name), pos_val);

    CHECK(sut.has_value(expected_opt_name));
    CHECK_EQ(sut.value(expected_opt_name), opt_val);
    CHECK_EQ(sut.count(expected_opt_name), 1ull);

    CHECK(sut.has_value(expected_flag_name));
    CHECK(sut.value<bool>(expected_flag_name));

    // Verify the arguments are NOT accessible by their unformatted base names
    CHECK_THROWS_AS(discard(sut.has_value(pos_base_name)), lookup_failure);
    CHECK_THROWS_AS(discard(sut.has_value(opt_base_name)), lookup_failure);
    CHECK_THROWS_AS(discard(sut.has_value(flag_base_name)), lookup_failure);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "argument_group's argument value and state getters should automatically apply prefixes and "
    "suffixes and return correct values"
) {
    const std::string prefix = "mod_";
    const std::string suffix = "_mod";
    auto& group = sut.add_group("Modified Group").with_prefix(prefix).with_suffix(suffix);

    const std::string pos_base_name = "pos_arg";
    const std::string opt_base_name = "opt_arg";
    const std::string flag_base_name = "flag";
    const std::string unused_opt_base = "unused_opt";

    // Add arguments to the group
    sut.add_positional_argument(group, pos_base_name);
    sut.add_optional_argument(group, opt_base_name).nargs(argon::nargs::any());
    sut.add_flag(group, flag_base_name);
    sut.add_optional_argument(group, unused_opt_base);

    const std::string expected_opt_name = prefix + opt_base_name + suffix;
    const std::string expected_flag_name = prefix + flag_base_name + suffix;

    const std::string pos_val = "positional-value";
    const std::string opt_val1 = "opt1";
    const std::string opt_val2 = "opt2";
    const std::string fallback_str = "fallback_value";

    std::vector<std::string> argv_vec{
        "program",
        pos_val,
        std::format("--{}", expected_opt_name),
        opt_val1,
        opt_val2,
        std::format("--{}", expected_flag_name),
    };

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    // Verify group getters for a positional argument
    CHECK(group.has_value(pos_base_name));
    CHECK(group.is_used(pos_base_name));
    CHECK_EQ(group.count(pos_base_name), 1ull);
    CHECK_EQ(group.value(pos_base_name), pos_val);
    CHECK_EQ(group.value_or(pos_base_name, fallback_str), pos_val);
    CHECK_EQ(group.values(pos_base_name), std::vector<std::string>{pos_val});

    // Verify group getters for a multi-value optional argument
    CHECK(group.has_value(opt_base_name));
    CHECK(group.is_used(opt_base_name));
    CHECK_EQ(group.count(opt_base_name), 1ull); // Used once (one flag provided)
    CHECK_EQ(group.value(opt_base_name), opt_val1);
    CHECK_EQ(group.value_or(opt_base_name, fallback_str), opt_val1);
    CHECK_EQ(group.values(opt_base_name), std::vector<std::string>{opt_val1, opt_val2});

    // Verify group getters for a boolean flag
    CHECK(group.has_value(flag_base_name));
    CHECK(group.is_used(flag_base_name));
    CHECK_EQ(group.count(flag_base_name), 1ull);
    CHECK(group.value<bool>(flag_base_name));
    CHECK(group.value_or<bool>(flag_base_name, false));

    // Verify group getters for an unused optional argument
    CHECK_FALSE(group.has_value(unused_opt_base));
    CHECK_FALSE(group.is_used(unused_opt_base));
    CHECK_EQ(group.count(unused_opt_base), 0ull);
    CHECK_EQ(group.value_or(unused_opt_base, fallback_str), fallback_str);
    CHECK_THROWS_AS(discard(group.value(unused_opt_base)), std::logic_error);

    free_argv(argc, argv);
}

// subparsers

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "an argument parser should delegate parsing remaining arguments if the first command-line "
    "argument matches a subparser's name"
) {
    const std::string subparser_name = "subprogram";
    auto& subparser = sut.add_subparser(subparser_name);

    const std::string pos_arg_name = "positional";
    const std::string pos_arg_val = "positional-value";
    const std::string opt_arg_name = "optional";
    const std::string opt_arg_val = "optional-value";

    subparser.add_positional_argument(pos_arg_name);
    subparser.add_optional_argument(opt_arg_name);

    const std::vector<std::string> argv_vec{
        subparser_name, pos_arg_val, std::format("--{}", opt_arg_name), opt_arg_val
    };

    sut.parse_args(argv_vec);

    REQUIRE(sut.invoked());
    CHECK_FALSE(sut.finalized());

    REQUIRE(subparser.invoked());
    CHECK(subparser.finalized());
    CHECK_EQ(&subparser, &sut.resolved_parser());
    CHECK_EQ(subparser.value(pos_arg_name), pos_arg_val);
    CHECK_EQ(subparser.value(opt_arg_name), opt_arg_val);
}

// dynamic program name

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "range-based parse_args and parse_known_args should throw if the dynamic program name is "
    "unresolved"
) {
    argon::argument_parser dynamic_parser(argon::dynamic_name);
    std::vector<std::string> args = {"--help"};

    CHECK_THROWS_WITH_AS(
        dynamic_parser.parse_args(args),
        "Dynamic program name must be resolved before calling parsing the program's arguments",
        std::logic_error
    );

    CHECK_THROWS_WITH_AS(
        dynamic_parser.parse_known_args(args),
        "Dynamic program name must be resolved before calling parsing the program's arguments",
        std::logic_error
    );
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args(argc, argv) should correctly resolve the dynamic program name from argv[0] using "
    "Unix paths"
) {
    argon::argument_parser dynamic_parser(argon::dynamic_name);
    dynamic_parser.add_flag("help");

    std::vector<std::string> argv_vec{"/usr/local/bin/my_app", "--help"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(dynamic_parser.parse_args(argc, argv));

    CHECK_EQ(dynamic_parser.name(), "my_app");
    CHECK_EQ(dynamic_parser.full_name(), "my_app");

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args(argc, argv) should correctly resolve the dynamic program name from argv[0] using "
    "Windows paths"
) {
    argon::argument_parser dynamic_parser(argon::dynamic_name);
    dynamic_parser.add_flag("help");

    std::vector<std::string> argv_vec{R"(C:\Program Files\App\my_app.exe)", "--help"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(dynamic_parser.parse_args(argc, argv));

    CHECK_EQ(dynamic_parser.name(), "my_app.exe");
    CHECK_EQ(dynamic_parser.full_name(), "my_app.exe");

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "dynamic program name resolution should propagate to all nested subparsers"
) {
    argon::argument_parser dynamic_parser(argon::dynamic_name);

    auto& sub_cmd = dynamic_parser.add_subparser("commit");
    auto& nested_cmd = sub_cmd.add_subparser("now");

    std::vector<std::string> argv_vec{"/usr/bin/git", "commit", "now"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    // Initial state check - subparser program names should be incomplete because the parent isn't resolved yet
    CHECK_EQ(sub_cmd.full_name(), "commit");
    CHECK_EQ(nested_cmd.full_name(), "commit now");

    // Parse will trigger the resolution and propagation
    REQUIRE_NOTHROW(dynamic_parser.parse_args(argc, argv));

    // Verify root parser
    CHECK_EQ(dynamic_parser.name(), "git");
    CHECK_EQ(dynamic_parser.full_name(), "git");

    // Verify first-level subparser
    CHECK_EQ(sub_cmd.name(), "commit");
    CHECK_EQ(sub_cmd.full_name(), "git commit");

    // Verify nested subparser
    CHECK_EQ(nested_cmd.name(), "now");
    CHECK_EQ(nested_cmd.full_name(), "git commit now");

    free_argv(argc, argv);
}

// negative flags and overriding

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should clear values when a negative flag is encountered"
) {
    sut.add_optional_argument<int>("opt", "o").negative("no-");

    std::vector<std::string> argv_vec{"program", "-o", "10", "--no-opt"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    // Because the default negative action for non-boolean types is discard_all
    // it clears parsed, default, and implicit values, rendering has_value() false.
    CHECK_FALSE(sut.has_value("opt"));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args should respect 'last one wins' rule for negative and positive flags"
) {
    sut.add_flag("flag", "f").negative("no-");
    sut.add_optional_argument<int>("opt", "o").negative("no-");

    // Flag: false -> true -> false -> true
    // Opt: 10 -> clear -> 20
    std::vector<std::string> argv_vec{
        "program", "--no-flag", "-f", "--no-flag", "--flag", "--opt", "10", "--no-opt", "-o", "20"
    };

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    REQUIRE_NOTHROW(sut.parse_args(argc, argv));

    CHECK(sut.has_value("flag"));
    CHECK_EQ(sut.value<bool>("flag"), true);

    CHECK(sut.has_value("opt"));
    CHECK_EQ(sut.value<int>("opt"), 20);

    free_argv(argc, argv);
}

// reset

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should reset parser state to un-invoked and un-finalized"
) {
    sut.add_flag("flag");

    std::vector<std::string> argv_vec{"program", "--flag"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    sut.parse_args(argc, argv);

    REQUIRE(sut.invoked());
    REQUIRE(sut.finalized());

    sut.reset();

    CHECK_FALSE(sut.invoked());
    CHECK_FALSE(sut.finalized());

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should clear all parsed argument values and usage counts"
) {
    sut.add_positional_argument("pos");
    sut.add_optional_argument<int>("opt", "o").nargs(argon::nargs::any());
    sut.add_flag("flag", "f");

    std::vector<std::string> argv_vec{"program", "pos-value", "-o", "10", "20", "--flag", "-f"};

    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    sut.parse_args(argc, argv);

    REQUIRE(sut.has_value("pos"));
    REQUIRE_EQ(sut.values<int>("opt").size(), 2ull);
    REQUIRE_EQ(sut.count("flag"), 2ull);

    sut.reset();

    CHECK_FALSE(sut.has_value("pos"));
    CHECK_FALSE(sut.has_value("opt"));
    CHECK_EQ(sut.count("flag"), 0ull);
    CHECK_FALSE(sut.is_used("flag"));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should clear the dynamic name resolution state and full names for dynamic parsers"
) {
    argon::argument_parser dynamic_parser(argon::dynamic_name);
    auto& sub_cmd = dynamic_parser.add_subparser("commit");

    std::vector<std::string> argv_vec{"/usr/bin/git", "commit"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    dynamic_parser.parse_args(argc, argv);

    REQUIRE_EQ(dynamic_parser.name(), "git");
    REQUIRE_EQ(sub_cmd.full_name(), "git commit");

    dynamic_parser.reset();

    // The name should be un-resolved
    CHECK(dynamic_parser.name().empty());
    CHECK(dynamic_parser.full_name().empty());

    // Attempting range-based parsing immediately after reset should throw again
    std::vector<std::string> empty_args;
    CHECK_THROWS_WITH_AS(
        dynamic_parser.parse_args(empty_args),
        "Dynamic program name must be resolved before calling parsing the program's arguments",
        std::logic_error
    );

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should NOT clear names for statically initialized parsers"
) {
    argon::argument_parser static_parser(test_program_name);
    auto& sub_cmd = static_parser.add_subparser("testcmd");

    std::vector<std::string> argv_vec{"some_random_argv0", "testcmd"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    static_parser.parse_args(argc, argv);

    REQUIRE_EQ(static_parser.name(), test_program_name);
    REQUIRE_EQ(sub_cmd.full_name(), std::format("{} testcmd", test_program_name));

    static_parser.reset();

    CHECK_EQ(static_parser.name(), test_program_name);
    CHECK_EQ(sub_cmd.full_name(), std::format("{} testcmd", test_program_name));

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should recursively reset all subparsers and argument states"
) {
    auto& sub_cmd = sut.add_subparser("sub");
    sub_cmd.add_flag("subflag");

    std::vector<std::string> argv_vec{"program", "sub", "--subflag"};
    const int argc = static_cast<int>(argv_vec.size());
    auto argv = to_char_2d_array(argv_vec);

    sut.parse_args(argc, argv);

    REQUIRE(sut.invoked());
    REQUIRE_FALSE(sut.finalized());

    REQUIRE(sub_cmd.invoked());
    REQUIRE(sub_cmd.finalized());
    REQUIRE_EQ(sub_cmd.count("subflag"), 1ull);

    sut.reset();

    CHECK_FALSE(sut.invoked());
    CHECK_FALSE(sub_cmd.invoked());
    CHECK_FALSE(sub_cmd.finalized());
    CHECK_EQ(sub_cmd.count("subflag"), 0ull);

    free_argv(argc, argv);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "Calling parse_args() multiple times without reset() should preserve and accumulate state"
) {
    sut.add_flag("verbose", "v");
    sut.add_optional_argument<std::string>("tag", "t").nargs(argon::nargs::any());
    sut.add_optional_argument<std::string>("config", "c").required();

    // Pass 1: base configuration (satisfies required --config)
    const std::vector<std::string> base_args{"--config=base.cfg", "-v", "--tag", "alpha"};
    sut.parse_args(base_args);

    CHECK(sut.invoked());
    CHECK(sut.finalized());
    CHECK_EQ(sut.count("verbose"), 1ull);
    CHECK_EQ(sut.value("config"), "base.cfg");
    CHECK_EQ(sut.values("tag"), std::vector<std::string>{"alpha"});

    // Pass 2: overrides / additional flags without calling reset()
    const std::vector<std::string> override_args{"-vv", "--tag", "beta", "gamma"};
    sut.parse_args(override_args);

    CHECK_EQ(sut.count("verbose"), 3ull);
    CHECK_EQ(sut.value("config"), "base.cfg");
    CHECK_EQ(sut.values("tag"), std::vector<std::string>{"alpha", "beta", "gamma"});

    // Pass 3: re-specifying a single-value optional argument in a subsequent pass accumulates values
    const std::vector<std::string> extra_config{"--config=override.cfg"};
    sut.parse_args(extra_config);
    CHECK_EQ(sut.count("config"), 2ull);
    CHECK_EQ(sut.value("config"), "base.cfg");
    CHECK_EQ(sut.values("config"), std::vector<std::string>{"base.cfg", "override.cfg"});
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args() should invoke the root parser handler when no subparser is invoked"
) {
    sut.add_positional_argument<int>("count");

    int captured_count = 0;
    argon::argument_parser* called_on = nullptr;
    sut.handler([&](argon::argument_parser& parser) {
        called_on = &parser;
        captured_count = parser.value<int>("count");
    });

    const std::vector<std::string> args{"42"};
    sut.parse_args(args);

    CHECK_EQ(called_on, &sut);
    CHECK_EQ(captured_count, 42);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args() should invoke only the deepest invoked subparser handler"
) {
    bool root_called = false;
    bool mid_called = false;
    bool leaf_called = false;
    std::string leaf_arg;

    sut.handler([&](argon::argument_parser&) { root_called = true; });

    auto& mid = sut.add_subparser("mid");
    mid.handler([&](argon::argument_parser&) { mid_called = true; });

    auto& leaf = mid.add_subparser("leaf");
    leaf.add_optional_argument("name", "n");
    leaf.handler([&](argon::argument_parser& parser) {
        leaf_called = true;
        leaf_arg = parser.value("name");
    });

    const std::vector<std::string> args{"mid", "leaf", "--name", "argon"};
    sut.parse_args(args);

    CHECK_FALSE(root_called);
    CHECK_FALSE(mid_called);
    CHECK(leaf_called);
    CHECK_EQ(leaf_arg, "argon");
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args() should not invoke parent handler when resolved subparser has no handler"
) {
    bool root_called = false;
    sut.handler([&](argon::argument_parser&) { root_called = true; });
    sut.add_subparser("sub");

    const std::vector<std::string> args{"sub"};
    sut.parse_args(args);

    CHECK_FALSE(root_called);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args, "parse_args() should not invoke handler when parsing fails"
) {
    bool called = false;
    sut.add_positional_argument("req").required();
    sut.handler([&](argon::argument_parser&) { called = true; });

    CHECK_THROWS_AS(sut.parse_args(std::vector<std::string>{}), argon::parsing_failure);
    CHECK_FALSE(called);

    CHECK_THROWS_AS(
        sut.parse_args(std::vector<std::string>{"ok", "--unknown"}), argon::parsing_failure
    );
    CHECK_FALSE(called);

    sut.reset();
    CHECK_THROWS_AS(
        sut.parse_args(std::vector<std::string>{"ok", "extra_positional"}), argon::parsing_failure
    );
    CHECK_FALSE(called);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_known_args() should invoke resolved parser handler and return unknown args"
) {
    bool called = false;
    std::string known_val;

    auto& sub = sut.add_subparser("run");
    sub.add_optional_argument("mode", "m");
    sub.handler([&](argon::argument_parser& parser) {
        called = true;
        known_val = parser.value("mode");
    });

    const std::vector<std::string> args{"run", "--mode", "fast", "--extra", "123"};
    const auto unknown = sut.parse_known_args(args);

    CHECK(called);
    CHECK_EQ(known_val, "fast");
    CHECK_EQ(unknown, std::vector<std::string>{"--extra", "123"});
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "reset() should preserve the configured handler across multiple parse_args() calls"
) {
    int call_count = 0;
    sut.add_flag("flag", "f");
    sut.handler([&](argon::argument_parser&) { ++call_count; });

    sut.parse_args(std::vector<std::string>{"-f"});
    REQUIRE_EQ(call_count, 1);

    sut.reset();
    sut.parse_args(std::vector<std::string>{});
    CHECK_EQ(call_count, 2);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "parse_args() without reset() should invoke the latest resolved subparser or root handler"
) {
    int root_calls = 0;
    int first_calls = 0;
    int second_calls = 0;

    sut.add_flag("verbose", "v");
    sut.handler([&](argon::argument_parser& p) {
        CHECK(p.finalized());
        ++root_calls;
    });

    auto& first = sut.add_subparser("first");
    first.add_positional_argument("req").required();
    first.handler([&](argon::argument_parser& p) {
        CHECK(p.finalized());
        ++first_calls;
    });

    auto& second = sut.add_subparser("second");
    second.handler([&](argon::argument_parser& p) {
        CHECK(p.finalized());
        ++second_calls;
    });

    // Pass 1: invoke first subparser
    sut.parse_args(std::vector<std::string>{"first", "val"});
    CHECK_EQ(&sut.resolved_parser(), &first);
    CHECK_EQ(first_calls, 1);
    CHECK_EQ(second_calls, 0);
    CHECK_EQ(root_calls, 0);

    // Pass 2 (no reset): switch to second subparser
    sut.parse_args(std::vector<std::string>{"second"});
    CHECK_EQ(&sut.resolved_parser(), &second);
    CHECK_EQ(first_calls, 1);
    CHECK_EQ(second_calls, 1);
    CHECK_EQ(root_calls, 0);

    // Pass 3 (no reset): invoke root parser directly
    sut.parse_args(std::vector<std::string>{"-v"});
    CHECK_EQ(&sut.resolved_parser(), &sut);
    CHECK_EQ(first_calls, 1);
    CHECK_EQ(second_calls, 1);
    CHECK_EQ(root_calls, 1);
}

TEST_CASE_FIXTURE(
    test_argument_parser_parse_args,
    "Exceptions thrown inside a handler should propagate out of parse_* and try_parse_*"
) {
    sut.handler([](argon::argument_parser& p) { (void)p.value("nonexistent"); });

    CHECK_THROWS_AS(sut.parse_args(std::vector<std::string>{}), argon::lookup_failure);
    CHECK_THROWS_AS(sut.try_parse_args(std::vector<std::string>{}), argon::lookup_failure);
    CHECK_THROWS_AS(sut.parse_known_args(std::vector<std::string>{}), argon::lookup_failure);
    CHECK_THROWS_AS(sut.try_parse_known_args(std::vector<std::string>{}), argon::lookup_failure);

    sut.handler([](argon::argument_parser&) { throw std::runtime_error("handler failure"); });

    CHECK_THROWS_AS(sut.parse_args(std::vector<std::string>{}), std::runtime_error);
    CHECK_THROWS_AS(sut.try_parse_args(std::vector<std::string>{}), std::runtime_error);
}

TEST_SUITE_END(); // test_argument_parser_parse_args;
