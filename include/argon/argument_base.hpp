// Copyright (c) 2023-2026 Jakub Musiał
// This file is part of the CPP-ARGON project (https://github.com/SpectraL519/cpp-argon).
// Licensed under the MIT License. See the LICENSE file in the project root for full license information.


/// @file argon/argument_base.hpp
/// @brief Defines the base argument class and common utility.

#pragma once

#include "argon/argument_name.hpp"
#include "argon/detail/help_builder.hpp"
#include "argon/traits.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace argon {

class argument_parser;

/// @brief Argument class interface
/// @ingroup argon-core
class argument_base {
public:
    virtual ~argument_base() = default;

    // --- attribute getters ---

    /// @return `true` if the argument is a positional argument instance, `false` otherwise.
    [[nodiscard]] virtual bool is_positional() const noexcept = 0;

    /// @return `true` if the argument is an optional argument instance, `false` otherwise.
    [[nodiscard]] virtual bool is_optional() const noexcept = 0;

    /// @return Returns the argument's name.
    [[nodiscard]] virtual const argument_name& name() const noexcept = 0;

    /// @return Returns the argument's help message.
    [[nodiscard]] virtual const std::string& help() const noexcept = 0;

    /// @return `true` if the argument is hidden from help output, `false` otherwise.
    [[nodiscard]] virtual bool is_hidden() const noexcept = 0;

    /// @return `true` if the argument is required, `false` otherwise.
    [[nodiscard]] virtual bool is_required() const noexcept = 0;

    /// @return `true` if argument checks suppressing is enabled for the argument, `false` otherwise.
    [[nodiscard]] virtual bool suppresses_arg_checks() const noexcept = 0;

    /// @return `true` if argument group checks suppressing is enabled for the argument, `false` otherwise.
    [[nodiscard]] virtual bool suppresses_group_checks() const noexcept = 0;

    /// @return `true` if the argument is greedy, `false` otherwise.
    [[nodiscard]] virtual bool is_greedy() const noexcept = 0;

    // --- state getters ---

    /// @return `true` if the argument has been used, `false` otherwise.
    [[nodiscard]] virtual bool is_used() const noexcept = 0;

    /// @return The number of times an argument has been used.
    [[nodiscard]] virtual std::size_t count() const noexcept = 0;

    /// @return `true` if the argument has a value, `false` otherwise.
    [[nodiscard]] virtual bool has_value() const noexcept = 0;

    /// @return `true` if the argument has parsed values., `false` otherwise.
    [[nodiscard]] virtual bool has_parsed_values() const noexcept = 0;

    /// @return `true` if the argument has predefined values, `false` otherwise.
    [[nodiscard]] virtual bool has_predefined_values() const noexcept = 0;

    friend class ::argon::argument_parser;

protected:
    argument_base() = default;
    argument_base(const argument_base&) = default;
    argument_base& operator=(const argument_base&) = default;
    argument_base(argument_base&&) = default;
    argument_base& operator=(argument_base&&) = default;

    /// @brief Reset the argument's state, clearing parsed values and resetting counters.
    virtual void reset() noexcept = 0;

    /// @param verbose The verbosity mode value. If `true` all non-default parameters will be included in the output.
    /// @return A help message builder object for the argument.
    [[nodiscard]] virtual detail::help_builder help_builder(bool verbose) const noexcept = 0;

    /// @brief Mark the argument as used.
    /// @return `true` if the argument accepts further values, `false` otherwise.
    virtual bool mark_used() = 0;

    /// @brief Mark the argument's negative flag as used.
    /// @return `true` if the argument accepts further values, `false` otherwise.
    virtual bool mark_negative_used() = 0;

    /// @brief Set the value for the argument.
    /// @param value The string representation of the value.
    /// @return `true` if the argument accepts further values, `false` otherwise.
    virtual bool set_value(const std::string& value) = 0;

    /// @return The ordering relationship of argument range.
    [[nodiscard]] virtual std::weak_ordering nvalues_ordering() const noexcept = 0;
};

/// @brief Strongly-typed intermediate argument interface
/// @ingroup argon-core
template <traits::c_argument_value_type T>
class typed_argument_base : public argument_base {
public:
    /// @return Reference to the stored value of the argument.
    [[nodiscard]] virtual traits::argument_result_type<T> value() const = 0;

    /// @return Reference to the vector of parsed values of the argument.
    [[nodiscard]] virtual const std::vector<T>& values() const = 0;
};

} // namespace argon
