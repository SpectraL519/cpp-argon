// Copyright (c) 2023-2026 Jakub Musiał
// This file is part of the CPP-ARGON project (https://github.com/SpectraL519/cpp-argon).
// Licensed under the MIT License. See the LICENSE file in the project root for full license information.

/// @file argon/types.hpp

#pragma once

#include <cstdint>
#include <format>
#include <iostream>
#include <optional>

namespace argon {

/// @brief A type representing the absence of a value.
/// This type is used for arguments that should not store any values
/// or as a fallback type for conditionally defined types.
/// @ingroup argon-core
struct none_type {};

/// @brief Tag type used to enable dynamic program name deduction.
/// @ingroup argon-core
struct dynamic_name_t {
    explicit dynamic_name_t() = default;
};

/// @brief Tag value that enables dynamic deduction of the program name.
/// @ingroup argon-core
inline constexpr dynamic_name_t dynamic_name{};

/// @brief Represents a 24-bit RGB color for terminal styling.
/// @ingroup argon-core
struct rgb_color {
    std::uint8_t r = 0u;
    std::uint8_t g = 0u;
    std::uint8_t b = 0u;

    [[nodiscard]] constexpr bool operator==(const rgb_color&) const noexcept = default;
};

/// @brief Styling options for text elements in the parser's help output.
/// @ingroup argon-core
struct text_style {
    std::optional<rgb_color> fg = std::nullopt; ///< Foreground RGB color.
    std::optional<rgb_color> bg = std::nullopt; ///< Background RGB color.

    bool bold : 1 = false; ///< Render text in bold.
    bool italic : 1 = false; ///< Render text in italic.
    bool underline : 1 = false; ///< Render text with underline.
    bool dim : 1 = false; ///< Render text with dim/faint intensity.

    /// @return `true` if no color or text decoration options are set.
    [[nodiscard]] constexpr bool empty() const noexcept {
        return not this->fg.has_value() and not this->bg.has_value() and not this->bold
           and not this->italic and not this->underline and not this->dim;
    }

    [[nodiscard]] constexpr bool operator==(const text_style&) const noexcept = default;
};

/// @brief Configuration options for formatting the parser's help output.
/// @ingroup argon-core
struct format_config {
    std::uint8_t indent_width = 2u; ///< The number of spaces to prepend to sections.
    std::size_t max_line_width =
        120ull; ///< The maximum line width for text wrapping (0 disables wrapping).

    text_style base_style{}; ///< Style applied to general help text and descriptions.
    text_style header_style{}; ///< Style applied to section headers.
    text_style arg_style{}; ///< Style applied to argument and subparser names.
    text_style param_style{}; ///< Style applied to argument parameter metadata.
};

} // namespace argon
