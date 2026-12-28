#include "doctest.h"

#include <argon/detail/ansi.hpp>
#include <argon/types.hpp>

TEST_SUITE_BEGIN("test_ansi");

TEST_CASE("rgb_color and text_style should support constexpr equality and empty checks") {
    constexpr argon::rgb_color c1{.r = 10, .g = 20, .b = 30};
    constexpr argon::rgb_color c2{.r = 10, .g = 20, .b = 30};
    constexpr argon::rgb_color c3{.r = 10, .g = 20, .b = 31};
    CHECK_EQ(c1, c2);
    CHECK_NE(c1, c3);

    constexpr argon::text_style empty_style{};
    CHECK(empty_style.empty());

    constexpr argon::text_style fg_only{.fg = c1};
    CHECK_FALSE(fg_only.empty());

    constexpr argon::text_style bg_only{.bg = c1};
    CHECK_FALSE(bg_only.empty());

    constexpr argon::text_style bold_only{.bold = true};
    CHECK_FALSE(bold_only.empty());
}

TEST_CASE("to_ansi_escape should produce valid ANSI SGR sequences") {
    CHECK_EQ(argon::detail::to_ansi_escape({}), "");
    CHECK_EQ(argon::detail::to_ansi_escape({.bold = true}), "\033[1m");
    CHECK_EQ(argon::detail::to_ansi_escape({.dim = true}), "\033[2m");
    CHECK_EQ(argon::detail::to_ansi_escape({.italic = true}), "\033[3m");
    CHECK_EQ(argon::detail::to_ansi_escape({.underline = true}), "\033[4m");
    CHECK_EQ(
        argon::detail::to_ansi_escape({.fg = {{.r = 12, .g = 34, .b = 56}}}), "\033[38;2;12;34;56m"
    );
    CHECK_EQ(
        argon::detail::to_ansi_escape({.bg = {{.r = 78, .g = 90, .b = 123}}}),
        "\033[48;2;78;90;123m"
    );

    constexpr argon::text_style full_style{
        .fg = {{.r = 255, .g = 128, .b = 0}},
        .bg = {{.r = 10, .g = 20, .b = 30}},
        .bold = true,
        .italic = true,
        .underline = true,
        .dim = true
    };
    CHECK_EQ(
        argon::detail::to_ansi_escape(full_style), "\033[1;2;3;4;38;2;255;128;0;48;2;10;20;30m"
    );
}

TEST_CASE("apply_style should wrap non-empty styled text and skip empty inputs") {
    constexpr argon::text_style empty_style{};
    constexpr argon::text_style styled{.fg = {{.r = 255, .g = 0, .b = 0}}, .bold = true};

    CHECK_EQ(argon::detail::apply_style("plain", empty_style), "plain");
    CHECK_EQ(argon::detail::apply_style("", styled), "");
    CHECK_EQ(argon::detail::apply_style("error", styled), "\033[1;38;2;255;0;0merror\033[0m");
}

TEST_CASE("visible_length should ignore ANSI SGR escape sequences") {
    CHECK_EQ(argon::detail::visible_length(""), 0ull);
    CHECK_EQ(argon::detail::visible_length("plain text"), 10ull);
    CHECK_EQ(argon::detail::visible_length("\033[1;38;2;255;0;0mtext\033[0m"), 4ull);
    CHECK_EQ(
        argon::detail::visible_length("\033[1mhello\033[0m \033[3;38;2;0;255;0mworld\033[0m!"),
        12ull
    );
}

TEST_SUITE_END(); // test_ansi
