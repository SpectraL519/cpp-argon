// Copyright (c) 2023-2026 Jakub Musiał
// This file is part of the CPP-ARGON project (https://github.com/SpectraL519/cpp-argon).
// Licensed under the MIT License. See the LICENSE file in the project root for full license information.

/// @file argon/detail/ansi.hpp
/// @brief Defines helper utilities for rendering ANSI escape sequences.

#pragma once

#include "argon/types.hpp"

#include <cstddef>
#include <format>
#include <string>
#include <string_view>

namespace argon::detail {

inline constexpr std::string_view ansi_reset = "\033[0m";

/// @brief Converts a `text_style` into its corresponding ANSI SGR escape sequence.
[[nodiscard]] inline std::string to_ansi_escape(const text_style& style) {
    if (style.empty())
        return {};

    std::string seq = "\033[";
    bool first = true;
    const auto append_code = [&](const std::string_view code) {
        if (not first)
            seq += ';';
        seq += code;
        first = false;
    };

    if (style.bold)
        append_code("1");
    if (style.dim)
        append_code("2");
    if (style.italic)
        append_code("3");
    if (style.underline)
        append_code("4");

    if (style.fg.has_value())
        append_code(std::format("38;2;{};{};{}", style.fg->r, style.fg->g, style.fg->b));
    if (style.bg.has_value())
        append_code(std::format("48;2;{};{};{}", style.bg->r, style.bg->g, style.bg->b));

    seq += 'm';
    return seq;
}

/// @brief Wraps `text` in the ANSI SGR sequence for `style`, followed by a reset sequence.
/// @return `text` unchanged if `text` is empty or `style` is empty.
[[nodiscard]] inline std::string apply_style(const std::string_view text, const text_style& style) {
    if (text.empty() or style.empty())
        return std::string{text};

    return std::format("{}{}{}", to_ansi_escape(style), text, ansi_reset);
}

/// @brief Computes the visible character length of `str`, ignoring ANSI SGR escape sequences.
[[nodiscard]] constexpr std::size_t visible_length(const std::string_view str) noexcept {
    std::size_t len = 0;
    for (std::size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '\033' and i + 1 < str.size() and str[i + 1] == '[') {
            i += 2;
            while (i < str.size() and str[i] != 'm')
                ++i;
        }
        else {
            ++len;
        }
    }
    return len;
}

} // namespace argon::detail
