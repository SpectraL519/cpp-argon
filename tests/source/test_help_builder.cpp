#include "doctest.h"

#include <argon/detail/help_builder.hpp>
#include <argon/types.hpp>

#include <cstdint>
#include <format>
#include <limits>

TEST_SUITE_BEGIN("test_help_builder");

using sut_type = argon::detail::help_builder;

namespace {

const std::string arg_name = "test-arg";
const std::string help_msg = "test-arg help message";
const std::string empty_msg = "";

constexpr argon::format_config default_fmt{.indent_width = 2u, .max_line_width = 0ull};
constexpr std::size_t align_to = 15ull;

} // namespace

TEST_CASE("help_builder should construct with name and optional help correctly") {
    sut_type no_help(arg_name, empty_msg);
    CHECK_EQ(no_help.name, arg_name);
    CHECK(no_help.help.empty());

    sut_type with_help(arg_name, help_msg);
    CHECK_EQ(with_help.name, arg_name);
    CHECK_FALSE(with_help.help.empty());
    CHECK_EQ(with_help.help, help_msg);
}

TEST_CASE("add_param should add string parameters correctly") {
    const std::string param_name = "param";
    const std::string param_value = "value";

    sut_type sut(arg_name, empty_msg);
    sut.add_param(param_name, param_value);

    REQUIRE_EQ(sut.params.size(), 1ull);
    CHECK_EQ(sut.params.front().name, param_name);
    CHECK_EQ(sut.params.front().value, param_value);
}

TEST_CASE("add_param<T> should add writable parameters correctly") {
    const std::string bool_param = "bool-param";
    const bool bool_value = true;

    const std::string int_param = "int-param";
    const int int_value = 42;

    const std::string double_param = "double-param";
    const double double_value = 3.14;

    sut_type sut(arg_name, empty_msg);

    sut.add_param(bool_param, bool_value);
    sut.add_param(int_param, int_value);
    sut.add_param(double_param, double_value);

    REQUIRE(sut.params.size() == 3ull);
    CHECK_EQ(sut.params[0].name, bool_param);
    CHECK_EQ(sut.params[0].value, "true");
    CHECK_EQ(sut.params[1].name, int_param);
    CHECK_EQ(sut.params[1].value, "42");
    CHECK_EQ(sut.params[2].name, double_param);
    CHECK_EQ(sut.params[2].value, "3.14");
}

TEST_CASE("add_range_param should properly add a joined range parameter") {
    const std::string param_name = "range-param";
    const std::vector<int> values = {1, 2, 3};
    const std::string_view delimiter = "; ";

    sut_type sut("range_test", empty_msg);
    sut.add_range_param(param_name, values, delimiter);

    REQUIRE(sut.params.size() == 1);
    CHECK_EQ(sut.params[0].name, param_name);
    CHECK_EQ(sut.params[0].value, "1; 2; 3");
}

TEST_CASE("build_base should return only the argument name if no help is provided") {
    sut_type sut(arg_name, empty_msg);

    std::string basic = sut.build_base(default_fmt);
    CHECK_EQ(basic, std::string(default_fmt.indent_width, ' ') + arg_name);

    std::ostringstream expected_aligned;
    expected_aligned
        << std::string(default_fmt.indent_width, ' ') << std::setw(align_to) << std::left
        << arg_name;
    CHECK_EQ(sut.build_base(default_fmt, align_to), expected_aligned.str());
}

TEST_CASE("build_base should include help message if provided") {
    sut_type sut(arg_name, help_msg);

    // Unaligned output (no align_to)
    std::string basic = sut.build_base(default_fmt);
    std::string expected_basic =
        std::string(default_fmt.indent_width, ' ') + arg_name + " : " + help_msg;
    CHECK_EQ(basic, expected_basic);

    // Aligned output (with align_to)
    std::ostringstream expected_aligned;
    expected_aligned
        << std::string(default_fmt.indent_width, ' ') << std::setw(align_to) << std::left
        << arg_name << " : " << help_msg;

    CHECK_EQ(sut.build_base(default_fmt, align_to), expected_aligned.str());
}

TEST_CASE("build should return compact string if within max_line_width") {
    const std::string param_name = "param";
    const std::string param_value = "value";

    constexpr argon::format_config wide_fmt{
        .indent_width = 2u, .max_line_width = std::numeric_limits<std::size_t>::max()
    };

    sut_type sut(arg_name, help_msg);
    sut.add_param(param_name, param_value);

    CHECK_EQ(
        sut.build(wide_fmt),
        std::format(
            "{}{} : {} ({}: {})",
            std::string(wide_fmt.indent_width, ' '),
            arg_name,
            help_msg,
            param_name,
            param_value
        )
    );
}

TEST_CASE("build should fall back to verbose multiline output if string is too wide") {
    constexpr argon::format_config narrow_fmt{
        .indent_width = 2u,
        .max_line_width = 0ull // force multi-line
    };

    const std::string param1_name = "flag";
    const std::string param1_value = "on";
    const std::string param2_name = "mode";
    const std::string param2_value = "expert";

    sut_type sut(arg_name, help_msg);
    sut.add_param(param1_name, param1_value);
    sut.add_param(param2_name, param2_value);

    std::size_t max_param_len = std::max(param1_name.length(), param2_name.length());
    std::ostringstream expected;
    expected << std::string(narrow_fmt.indent_width, ' ') << arg_name << " : " << help_msg;

    expected
        << "\n"
        << std::string(narrow_fmt.indent_width * 2, ' ') << "- "
        << std::setw(static_cast<int>(max_param_len)) << std::left << param1_name << " = "
        << param1_value;

    expected
        << "\n"
        << std::string(narrow_fmt.indent_width * 2, ' ') << "- "
        << std::setw(static_cast<int>(max_param_len)) << std::left << param2_name << " = "
        << param2_value;

    CHECK_EQ(sut.build(narrow_fmt), expected.str());
}

TEST_CASE("text_style and ansi helpers should format ANSI SGR sequences correctly") {
    constexpr argon::text_style empty_style{};
    CHECK(empty_style.empty());
    CHECK_EQ(argon::detail::to_ansi_escape(empty_style), "");
    CHECK_EQ(argon::detail::apply_style("plain", empty_style), "plain");
    CHECK_EQ(argon::detail::apply_style("", {.bold = true}), "");

    constexpr argon::text_style styled{
        .fg = {{255, 128, 0}},
        .bg = {{10, 20, 30}},
        .bold = true,
        .italic = true,
        .underline = true,
        .dim = true
    };
    CHECK_FALSE(styled.empty());
    CHECK_EQ(argon::detail::to_ansi_escape(styled), "\033[1;2;3;4;38;2;255;128;0;48;2;10;20;30m");
    CHECK_EQ(
        argon::detail::apply_style("text", styled),
        "\033[1;2;3;4;38;2;255;128;0;48;2;10;20;30mtext\033[0m"
    );
    CHECK_EQ(argon::detail::visible_length("\033[1;38;2;255;0;0mtext\033[0m"), 4ull);
}

TEST_CASE("build_base and build should apply arg, base, and param styles without breaking alignment"
) {
    constexpr argon::format_config styled_fmt{
        .indent_width = 2u,
        .max_line_width = 45ull,
        .base_style = {.fg = {{180, 180, 180}}},
        .arg_style = {.fg = {{100, 220, 255}}, .bold = true},
        .param_style = {.italic = true}
    };

    sut_type sut(arg_name, help_msg);
    sut.add_param("default", "42");

    // Plain visible length of: "  test-arg : test-arg help message (default: 42)" is 48 > 45,
    // whereas without params: "  test-arg : test-arg help message" is 34 <= 45.
    // Check aligned build_base preserves padding outside the ANSI codes:
    const std::string base = sut.build_base(styled_fmt, align_to);
    const std::string expected_arg =
        argon::detail::apply_style(arg_name, styled_fmt.arg_style)
        + std::string(align_to - arg_name.length(), ' ');
    const std::string expected_base =
        std::string(styled_fmt.indent_width, ' ') + expected_arg
        + argon::detail::apply_style(" : ", styled_fmt.base_style)
        + argon::detail::apply_style(help_msg, styled_fmt.base_style);
    CHECK_EQ(base, expected_base);

    // Compact build should stay compact when visible length <= max_line_width,
    // even if ANSI escape sequences push raw string length over max_line_width.
    constexpr argon::format_config compact_styled_fmt{
        .indent_width = 2u,
        .max_line_width = 50ull,
        .base_style = styled_fmt.base_style,
        .arg_style = styled_fmt.arg_style,
        .param_style = styled_fmt.param_style
    };
    const std::string compact = sut.build(compact_styled_fmt);
    CHECK_EQ(
        compact,
        std::string(compact_styled_fmt.indent_width, ' ')
            + argon::detail::apply_style(arg_name, compact_styled_fmt.arg_style)
            + argon::detail::apply_style(" : ", compact_styled_fmt.base_style)
            + argon::detail::apply_style(help_msg, compact_styled_fmt.base_style)
            + argon::detail::apply_style(" (", compact_styled_fmt.base_style)
            + argon::detail::apply_style("default: 42", compact_styled_fmt.param_style)
            + argon::detail::apply_style(")", compact_styled_fmt.base_style)
    );

    // Verbose build should style param name and value while keeping alignment padding unstyled
    const std::string verbose = sut.build(styled_fmt);
    CHECK_EQ(
        verbose,
        std::string(styled_fmt.indent_width, ' ')
            + argon::detail::apply_style(arg_name, styled_fmt.arg_style)
            + argon::detail::apply_style(" : ", styled_fmt.base_style)
            + argon::detail::apply_style(help_msg, styled_fmt.base_style) + "\n"
            + std::string(styled_fmt.indent_width * 2, ' ')
            + argon::detail::apply_style("- ", styled_fmt.base_style)
            + argon::detail::apply_style("default", styled_fmt.param_style)
            + argon::detail::apply_style(" = ", styled_fmt.base_style)
            + argon::detail::apply_style("42", styled_fmt.param_style)
    );
}

TEST_SUITE_END(); // test_help_builder
