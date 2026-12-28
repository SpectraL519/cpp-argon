// Copyright (c) 2023-2026 Jakub Musiał
// This file is part of the CPP-ARGON project (https://github.com/SpectraL519/cpp-argon).
// Licensed under the MIT License. See the LICENSE file in the project root for full license information.

/// @file argon/argument.hpp

#pragma once

#include "argon/action/predefined.hpp"
#include "argon/action/util.hpp"
#include "argon/argument_base.hpp"
#include "argon/detail/help_builder.hpp"
#include "argon/nargs/range.hpp"
#include "argon/traits.hpp"
#include "argon/types.hpp"

#ifdef ARGON_TESTING

namespace argon_testing {
struct argument_test_fixture;
} // namespace argon_testing

#endif

namespace argon {

/// @brief A discriminator type used to specify the type of an argument within the @ref argon::argument class.
/// @ingroup argon-core
enum class argument_type : bool { positional, optional };

/// @brief Represents a command-line argument, either positional or optional.
///
/// This class defines the behaviour of command-line arguments - both positional and optional,
/// depending on the given type discriminator.
///
/// @note This class is not intended to be constructed directly, but rather throught the
/// @note - `add_positional_argument`
/// @note - `add_optional_argument`
/// @note - `add_flag`
/// @note methods of @ref argon::argument_parser.
/// @attention Some member functions are conditionally enabled/disabled depending on the argument type and value type.
///
/// Example usage:
/// @code{.cpp}
/// argon::argument_parser parser;
/// parser.add_positional_argument("input", "i")
///       .help("An input file path");
/// parser.add_optional_argument("output", "o")
///       .default_values("out.txt")
///       .help("An output file path");
/// @endcode
///
/// @tparam ArgT The argument type, either @ref argon::argument_type::positional or @ref argon::argument_type::optional.
/// @tparam T The value type accepted by the argument (defaults to std::string).
/// @ingroup argon-core
template <argument_type ArgT, traits::c_argument_value_type T = std::string>
class argument : public typed_argument_base<T> {
public:
    using value_type = T; ///< The argument's value type alias.
    using count_type = nargs::count_type; ///< The argument's count type alias.

    static constexpr argument_type type = ArgT; ///< The argument's type discriminator.

    argument() = delete;

    /// @brief Positional argument constructor.
    /// @param name The name of the positional argument.
    /// @note The constructor is enabled only if `type` is `argument_type::positional`.
    argument(argument_name name)
    requires(type == argument_type::positional)
    : _name(std::move(name)),
      _nargs_range(_default_nargs_range_actual),
      _required(_default_required) {}

    /// @brief Optional argument constructor.
    /// @param name The name of the optional argument.
    /// @note The constructor is enabled only if `type` is `argument_type::optional`.
    argument(argument_name name)
    requires(type == argument_type::optional)
    : _name(std::move(name)),
      _nargs_range(_default_nargs_range_actual),
      _required(_default_required),
      _count(0ull) {}

    /// @brief Checks if the argument is positional.
    /// @return `true` if the argument's `type` is `argument_type::positional`, `false` otherwise.
    [[nodiscard]] bool is_positional() const noexcept override {
        return type == argument_type::positional;
    }

    /// @brief Checks if the argument is optional.
    /// @return `true` if the argument's `type` is `argument_type::optional`, `false` otherwise.
    [[nodiscard]] bool is_optional() const noexcept override {
        return type == argument_type::optional;
    }

    /// @return Reference the name of the positional argument.
    [[nodiscard]] const argon::argument_name& name() const noexcept override {
        return this->_name;
    }

    /// @return The help message for the argument.
    [[nodiscard]] const std::string& help() const noexcept override {
        return this->_help_msg;
    }

    /// @return `true` if the argument is hidden, `false` otherwise
    [[nodiscard]] bool is_hidden() const noexcept override {
        return this->_hidden;
    }

    /// @return `true` if the argument is required, `false` otherwise
    [[nodiscard]] bool is_required() const noexcept override {
        return this->_required;
    }

    /// @return `true` if argument checks suppressing is enabled for the argument, `false` otherwise.
    [[nodiscard]] bool suppresses_arg_checks() const noexcept override {
        return this->_suppress_arg_checks;
    }

    /// @return `true` if argument group checks suppressing is enabled for the argument, `false` otherwise.
    [[nodiscard]] bool suppresses_group_checks() const noexcept override {
        return this->_suppress_group_checks;
    }

    /// @return `true` if the argument is greedy, `false` otherwise.
    [[nodiscard]] bool is_greedy() const noexcept override {
        return this->_greedy;
    }

    // attribute setters

    /// @brief Set the help message for the argument.
    /// @param help_msg The help message to set.
    /// @return Reference to the argument instance.
    argument& help(std::string_view help_msg) noexcept {
        this->_help_msg = help_msg;
        return *this;
    }

    /// @brief Set the `hidden` attribute for the argument.
    /// @param h The attribute value.
    /// @return Reference to the argument instance.
    argument& hidden(const bool h = true) noexcept {
        this->_hidden = h;
        return *this;
    }

    /// @brief Set the `required` attribute of the argument
    /// @param value The attribute value (default: `true`).
    /// @return Reference to the argument instance.
    /// @throws argon::invalid_configuration if the argument is configured to suppress argument/group checks.
    argument& required(const bool value = true) {
        if (value and (this->_suppress_arg_checks or this->_suppress_group_checks))
            throw invalid_configuration(
                std::format("A suppressing argument [{}] cannot be required!", this->_name.str())
            );

        this->_required = value;
        return *this;
    }

    /// @brief Enable/disable suppressing argument checks for other arguments.
    /// @param value The attribute value (default: `true`).
    /// @return Reference to the argument instance.
    /// @throws argon::invalid_configuration if the argument is configured to be required.
    argument& suppress_arg_checks(const bool value = true) {
        if (value and this->_required)
            throw invalid_configuration(
                std::format(
                    "A required argument [{}] cannot suppress argument checks!", this->_name.str()
                )
            );

        this->_suppress_arg_checks = value;
        return *this;
    }

    /// @brief Enable/disable suppressing argument group checks.
    /// @param value The attribute value (default: `true`).
    /// @return Reference to the argument instance.
    /// @throws argon::invalid_configuration if the argument is configured to be required.
    argument& suppress_group_checks(const bool value = true) {
        if (value and this->_required)
            throw invalid_configuration(
                std::format(
                    "A required argument [{}] cannot suppress argument group checks!",
                    this->_name.str()
                )
            );

        this->_suppress_group_checks = value;
        return *this;
    }

    /// @brief Set the `greedy` attribute of the argument.
    /// @param value The attribute value (default: `true`).
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& greedy(const bool value = true) noexcept
    requires(not traits::c_is_none<value_type>)
    {
        this->_greedy = value;
        return *this;
    }

    /// @brief Set the nargs range for the argument.
    /// @param range The attribute value.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& nargs(const nargs::range& range) noexcept
    requires(not traits::c_is_none<value_type>)
    {
        this->_nargs_range = range;
        return *this;
    }

    /// @brief Set the nargs range for the argument.
    /// @param n The exact bound for the nargs range attribute.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& nargs(const count_type n) noexcept
    requires(not traits::c_is_none<value_type>)
    {
        return this->nargs(nargs::range(n));
    }

    /// @brief Set the nargs range for the optional argument.
    /// @param lower The lower bound for the nargs range attribute.
    /// @param upper The upper bound for the nargs range attribute.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& nargs(const count_type lower, const count_type upper) noexcept
    requires(not traits::c_is_none<value_type>)
    {
        return this->nargs(nargs::range(lower, upper));
    }

    /// @brief Set multiple *value* actions for the argument.
    /// @tparam AC The action category type (defaults to `argon::action::value`).
    /// @tparam Fs The raw callable types.
    /// @param value_actions A variadic list of callables to be executed sequentially after the argument's value is parsed.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    template <traits::c_action_category AC = action::value, typename... Fs>
    argument& actions(Fs&&... value_actions) noexcept
    requires(std::same_as<AC, action::value> and not traits::c_is_none<value_type>)
    {
        (this->_add_value_action(std::forward<Fs>(value_actions)), ...);
        return *this;
    }

    /// @brief Set multiple *on-flag* actions for the argument.
    /// @tparam AC The action category type (must be explicitly set to `argon::action::on_flag`).
    /// @tparam Fs The types of the state action callables or predefined action tags.
    /// @param state_actions A variadic list of predefined tags (e.g., `action::discard_parsed`, `action::store`) or generic invocable callables.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only for optional arguments.
    /// @note On-flag actions are executed immediately after parsing the argument's flag, before parsing any subsequent values.
    template <traits::c_action_category AC, traits::c_state_action... Fs>
    argument& actions(Fs&&... state_actions)
    requires(std::same_as<AC, action::on_flag> and type == argument_type::optional)
    {
        // clang-format off
        (this->_state_actions.emplace_back(this->_compile_state_action(std::forward<Fs>(state_actions))), ...);
        // clang-format on
        return *this;
    }

    /// @brief Set the negative prefix and associated state actions for the argument.
    /// @tparam Actions The types of the state action callables or predefined action tags.
    /// @param prefix The negative prefix string (e.g., "no-", "disable-").
    /// @param state_actions A variadic list of predefined tags (like `action::discard_parsed`) or generic invocable callables executed when the negative flag is used.
    ///                      If left empty, sensible defaults are automatically applied.
    /// @return Reference to the argument instance.
    /// @note If no actions are provided, the default behavior is storing the logical inverse of the positive flag for booleans
    ///       (via `action::discard_parsed` and `action::store`), and clearing all values (via `action::discard_all`) for others.
    /// @note The method is enabled only for optional arguments.
    template <traits::c_state_action... Actions>
    argument& negative(std::string_view prefix, Actions&&... state_actions)
    requires(type == argument_type::optional)
    {
        this->_name.negative_prefix(prefix);

        if constexpr (sizeof...(Actions) == 0) {
            if constexpr (std::same_as<value_type, bool>) {
                this->_neg_state_actions.emplace_back(
                    this->_compile_state_action(action::discard_parsed)
                );
                // Deduce the logical inverse based on the default value set by add_flag
                bool inverse_val =
                    not this->_default_values.empty() ? this->_default_values.front() : false;
                this->_neg_state_actions.emplace_back(
                    this->_compile_state_action(action::store(inverse_val))
                );
            }
            else {
                this->_neg_state_actions.emplace_back(
                    this->_compile_state_action(action::discard_all)
                );
            }
        }
        else {
            (this->_neg_state_actions.emplace_back(
                 this->_compile_state_action(std::forward<Actions>(state_actions))
             ),
             ...);
        }

        return *this;
    }

    /// @brief Add the choices for the argument.
    /// @tparam CR The choices range type.
    /// @param choices The range of valid choices for the argument.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if:
    /// @note - `value_type` must not be `none_type` and must be equality comparable
    /// @note - `CR` must be a range such that its value type is convertible to the argument's `value_type`
    template <traits::c_range_of<value_type, traits::type_validator::convertible> CR>
    argument& choices(const CR& choices) noexcept
    requires(not traits::c_is_none<value_type> and std::equality_comparable<value_type>)
    {
        for (const auto& choice : choices)
            this->_choices.emplace_back(choice);
        return *this;
    }

    /// @brief Add the choices for the argument.
    /// @param choices The list of valid choices for the argument.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type` and is equality comparable.
    argument& choices(std::initializer_list<value_type> choices) noexcept
    requires(not traits::c_is_none<value_type> and std::equality_comparable<value_type>)
    {
        return this->choices<>(choices);
    }

    /// @brief Add the choices for the argument.
    /// @tparam Args The types of the choices.
    /// @param choices The list of valid choices for the argument.
    /// @return Reference to the argument instance.
    /// @note The method is enabled only if `value_type` is not `none_type` and is equality comparable.
    argument& choices(const std::convertible_to<value_type> auto&... choices) noexcept
    requires(not traits::c_is_none<value_type> and std::equality_comparable<value_type>)
    {
        (this->_choices.emplace_back(choices), ...);
        return *this;
    }

    /// @brief Add default values for the argument.
    /// @param values The default values to add.
    /// @return Reference to the argument instance.
    /// @attention Setting the default values resets the `required` attribute to `false`.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    template <traits::c_range_of<value_type, traits::type_validator::convertible> CR>
    argument& default_values(const CR& values) noexcept
    requires(not traits::c_is_none<value_type> and std::equality_comparable<value_type>)
    {
        for (const auto& value : values)
            this->_default_values.emplace_back(value);
        this->_required = false;
        return *this;
    }

    /// @brief Add default values for the argument.
    /// @param values The default values to add.
    /// @return Reference to the argument instance.
    /// @attention Setting the default values resets the `required` attribute to `false`.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& default_values(std::initializer_list<value_type> values) noexcept
    requires(not traits::c_is_none<value_type> and std::equality_comparable<value_type>)
    {
        return this->default_values<>(values);
    }

    /// @brief Add default values for the argument.
    /// @param values The default values to add.
    /// @return Reference to the argument instance.
    /// @attention Setting the default values resets the `required` attribute to `false`.
    /// @note The method is enabled only if `value_type` is not `none_type`.
    argument& default_values(const std::convertible_to<value_type> auto&... values) noexcept
    requires(not traits::c_is_none<value_type>)
    {
        (this->_default_values.emplace_back(values), ...);
        this->_required = false;
        return *this;
    }

    /// @brief Add implicit values for the optional argument.
    /// @tparam CR The choices range type.
    /// @param values The range of implicit values to set.
    /// @return Reference to the optional argument instance.
    /// @note The method is enabled only for optional arguments and if `value_type` is not `none_type`.
    template <traits::c_range_of<value_type, traits::type_validator::convertible> CR>
    argument& implicit_values(const CR& values) noexcept
    requires(not traits::c_is_none<value_type> and type == argument_type::optional)
    {
        for (const auto& value : values)
            this->_implicit_values.emplace_back(value);
        return *this;
    }

    /// @brief Add implicit values for the optional argument.
    /// @param values The initializer list of implicit values to set.
    /// @return Reference to the optional argument instance.
    /// @note The method is enabled only for optional arguments and if `value_type` is not `none_type`.
    argument& implicit_values(std::initializer_list<value_type> values) noexcept
    requires(not traits::c_is_none<value_type> and type == argument_type::optional)
    {
        return this->implicit_values<>(values);
    }

    /// @brief Add a implicit values for the optional argument.
    /// @param values The implicit values to set.
    /// @return Reference to the optional argument instance.
    /// @note The method is enabled only for optional arguments and if `value_type` is not `none_type`.
    argument& implicit_values(const std::convertible_to<value_type> auto&... values) noexcept
    requires(not traits::c_is_none<value_type> and type == argument_type::optional)
    {
        (this->_implicit_values.emplace_back(values), ...);
        return *this;
    }

    // --- value and state getters ---

    /// @return `true` if the argument is used, `false` otherwise.
    [[nodiscard]] bool is_used() const noexcept override {
        return this->count() > 0ull;
    }

    /// @return The number of times the argument has been used.
    /// @note - For positional arguments, the count is either `0` (not used) or `1` (used).
    /// @note - For optional arguments, the count reflects the number of times the argument's flag has been used.
    [[nodiscard]] std::size_t count() const noexcept override {
        if constexpr (type == argument_type::optional)
            return this->_count;
        else
            return static_cast<std::size_t>(this->has_parsed_values());
    }

    /// @return `true` if the argument has a value, `false` otherwise.
    /// @note An argument is considered to have a value if it has parsed values or predefined values (default/implicit).
    [[nodiscard]] bool has_value() const noexcept override {
        return this->has_parsed_values() or this->_has_predefined_values_impl();
    }

    /// @return `true` if parsed values are available for the argument, `false` otherwise.
    [[nodiscard]] bool has_parsed_values() const noexcept override {
        return not this->_values.empty();
    }

    /// @return `true` if the argument has predefined values, `false` otherwise.
    [[nodiscard]] bool has_predefined_values() const noexcept override {
        return this->_has_predefined_values_impl();
    }

    /// @return Reference to the stored value of the argument.
    /// @note If multiple values are available, the first one is returned.
    /// @throws std::logic_error if no values are available.
    [[nodiscard]] traits::argument_result_type<T> value() const override {
        if (this->has_parsed_values())
            return this->_values.front();

        if constexpr (traits::c_is_none<value_type>)
            throw std::logic_error(
                std::format("No values parsed for argument '{}'.", this->_name.str())
            );
        else
            return this->_predefined_values().front();
    }

    /// @brief Get the value of the argument, if it has any, or a fallback value, if not.
    /// @tparam U The fallback value type.
    /// @param fallback_value The fallback value.
    /// @return The value of the argument.
    template <std::convertible_to<value_type> U>
    [[nodiscard]] value_type value_or(U&& fallback_value) const
    requires(not traits::c_is_none<value_type>)
    {
        try {
            return this->value();
        }
        catch (const std::logic_error&) {
            // No parsed values and no predefined (default/implicit) values
            return value_type{std::forward<U>(fallback_value)};
        }
    }

    /// @return Reference to the vector of parsed values for the argument.
    [[nodiscard]] const std::vector<T>& values() const override {
        return this->_values_impl();
    }

#ifdef ARGON_TESTING
    friend struct ::argon_testing::argument_test_fixture;
#endif

private:
    using value_action_type = action::util::value_action_variant_type<T>;
    using state_action_type = action::util::state_callable_type;

    template <typename _T>
    using value_arg_specific_type =
        std::conditional_t<traits::c_is_none<value_type>, none_type, _T>;

    template <typename _T>
    using positional_specific_type =
        std::conditional_t<type == argument_type::positional, _T, none_type>;

    template <typename _T>
    using optional_specific_type =
        std::conditional_t<type == argument_type::optional, _T, none_type>;

    void reset() noexcept override {
        this->_values.clear();
        this->_parsed_nvalues = 0ull;
        if constexpr (type == argument_type::optional)
            this->_count = 0ull;
        this->_ignore_predefined = false;
        this->_last_flag_sign = true;
    }

    [[nodiscard]] detail::help_builder help_builder(const bool verbose) const noexcept override {
        detail::help_builder bld(this->_name.str(), this->_help_msg);

        if (not verbose)
            return bld;

        bld.params.reserve(7ull);
        if (this->_required != _default_required)
            bld.add_param("required", std::format("{}", this->_required));
        if (this->_suppress_arg_checks)
            bld.add_param("suppress arg checks", "true");
        if (this->_suppress_group_checks)
            bld.add_param("suppress group checks", "true");
        if (this->_nargs_range != _default_nargs_range)
            bld.add_param("nargs", this->_nargs_range);
        if constexpr (traits::c_writable<value_type>) {
            if (not this->_choices.empty())
                bld.add_range_param("choices", this->_choices);
            if (not this->_default_values.empty())
                bld.add_range_param("default value(s)", this->_default_values);
            if constexpr (type == argument_type::optional) {
                if (not this->_implicit_values.empty())
                    bld.add_range_param("implicit value(s)", this->_implicit_values);
            }
        }

        return bld;
    }

    // --- parsing ---

    bool mark_used() override {
        this->_last_flag_sign = true;
        this->_ignore_predefined = false;
        if constexpr (type == argument_type::optional) {
            ++this->_count;
            for (const auto& action : this->_state_actions)
                action();
        }

        return this->_accepts_further_values();
    }

    bool mark_negative_used() override {
        this->_last_flag_sign = false;
        if constexpr (type == argument_type::optional) {
            ++this->_count;
            for (const auto& action : this->_neg_state_actions)
                action();
        }

        return false; // Negative flags are terminal (the argument doesn't accept further values)
    }

    bool set_value(const std::string& str_value) override {
        return this->_set_value_impl(str_value);
    }

    [[nodiscard]] std::weak_ordering nvalues_ordering() const noexcept override {
        if (this->_parsed_nvalues == 0ull and this->_has_predefined_values_impl())
            return std::weak_ordering::equivalent;

        // If the last interaction was a negative flag, the user explicitly bypassed values.
        if constexpr (type == argument_type::optional) {
            if (this->is_used() and not this->_last_flag_sign)
                return std::weak_ordering::equivalent;
        }

        return this->_parsed_nvalues <=> this->_nargs_range;
    }

    [[nodiscard]] const std::vector<T>& _values_impl() const noexcept
    requires(traits::c_is_none<value_type>)
    {
        return this->_values;
    }

    [[nodiscard]] const std::vector<T>& _values_impl() const noexcept
    requires(not traits::c_is_none<value_type>)
    {
        if (this->has_parsed_values())
            return this->_values;

        try {
            return this->_predefined_values();
        }
        catch (const std::logic_error&) {
            return this->_values; // fallback: empty vector
        }
    }

    [[nodiscard]] bool _has_predefined_values_impl() const noexcept
    requires(traits::c_is_none<value_type>)
    {
        return false;
    }

    [[nodiscard]] bool _has_predefined_values_impl() const noexcept
    requires(not traits::c_is_none<value_type>)
    {
        if (this->_ignore_predefined)
            return false;

        if constexpr (type == argument_type::positional) {
            return not this->_default_values.empty();
        }
        else {
            // If the user explicitly used the positive flag, check implicit values.
            if (this->is_used() and this->_last_flag_sign)
                return not this->_implicit_values.empty();

            // Otherwise (unused, or negative flag), we check default values.
            return not this->_default_values.empty();
        }
    }

    [[nodiscard]] const std::vector<T>& _predefined_values() const
    requires(not traits::c_is_none<value_type>)
    {
        if (this->_ignore_predefined)
            throw(std::logic_error(
                std::format("No predefined values specified for argument '{}'.", this->_name.str())
            ));

        if constexpr (type == argument_type::optional) {
            if (this->is_used() and this->_last_flag_sign) {
                if (this->_implicit_values.empty())
                    throw(std::logic_error(
                        std::format(
                            "No implicit values specified for argument '{}'.", this->_name.str()
                        )
                    ));

                return this->_implicit_values;
            }
        }

        if (this->_default_values.empty())
            throw(std::logic_error(
                std::format("No default values specified for argument '{}'.", this->_name.str())
            ));

        return this->_default_values;
    }

    [[nodiscard]] bool _accepts_further_values() const noexcept {
        return not std::is_gt(this->_values.size() + 1ull <=> this->_nargs_range);
    }

    [[nodiscard]] bool _is_valid_choice(const value_type& value) const noexcept
    requires(not traits::c_is_none<value_type>)
    {
        return this->_choices.empty()
            or std::ranges::find(this->_choices, value) != std::ranges::end(this->_choices);
    }

    bool _set_value_impl(const std::string& str_value)
    requires(traits::c_is_none<value_type>)
    {
        throw parsing_failure(
            std::format(
                "Cannot set values for a none-type argument '{}' (value: '{}')",
                this->_name.str(),
                str_value
            )
        );
    }

    bool _set_value_impl(const std::string& str_value)
    requires(not traits::c_is_none<value_type>)
    {
        if (not this->_accepts_further_values())
            throw parsing_failure::invalid_nvalues(this->_name, std::weak_ordering::greater);

        value_type value;
        if constexpr (traits::c_trivially_readable<value_type>) {
            value = value_type(str_value);
        }
        else {
            if (not(std::istringstream(str_value) >> value))
                throw parsing_failure(
                    std::format(
                        "Cannot parse value `{}` for argument [{}].", str_value, this->_name.str()
                    )
                );
        }

        if (not this->_is_valid_choice(value)) {
            if constexpr (traits::c_writable<value_type>) {
                constexpr std::size_t max_display_choices = 5ull;

                std::string choices_str = util::join(
                    this->_choices | std::views::take(max_display_choices)
                    | std::views::transform([](const auto& c) {
                          return std::format("'{}'", util::as_string(c));
                      })
                );

                if (this->_choices.size() > max_display_choices) {
                    choices_str = std::format(
                        "{}, ... and {} more",
                        choices_str,
                        this->_choices.size() - max_display_choices
                    );
                }

                throw parsing_failure(
                    std::format(
                        "Value `{}` is not a valid choice for argument [{}]. Valid choices are: {}",
                        str_value,
                        this->_name.str(),
                        choices_str
                    )
                );
            }
            else {
                throw parsing_failure(
                    std::format(
                        "Value `{}` is not a valid choice for argument [{}].",
                        str_value,
                        this->_name.str()
                    )
                );
            }
        }

        const auto apply_visitor = action::util::apply_visitor<value_type>{value};
        for (const auto& action : this->_value_actions)
            std::visit(apply_visitor, action);

        this->_values.emplace_back(std::move(value));
        ++this->_parsed_nvalues; // Mark an explicitly parsed value

        return this->_accepts_further_values();
    }

    // --- configuration ---

    template <traits::c_value_action<value_type> F>
    void _add_value_action(F&& f) {
        if constexpr (traits::c_observe_callable<F, value_type>) {
            this->_value_actions.emplace_back(
                std::in_place_type<std::function<void(const value_type&)>>, std::forward<F>(f)
            );
        }
        else if constexpr (traits::c_modify_callable<F, value_type>) {
            this->_value_actions.emplace_back(
                std::in_place_type<std::function<void(value_type&)>>, std::forward<F>(f)
            );
        }
    }

    template <traits::c_state_action F>
    state_action_type _compile_state_action(F&& action) {
        using action_t = std::remove_cvref_t<F>;

        if constexpr (traits::c_state_action_specifier<action_t>) {
            if constexpr (std::same_as<action_t, action::discard_parsed_t>) {
                return [this]() {
                    this->_values.clear();
                    this->_parsed_nvalues = 0ull;
                };
            }
            else if constexpr (std::same_as<action_t, action::discard_all_t>) {
                return [this]() {
                    this->_values.clear();
                    this->_parsed_nvalues = 0ull;
                    this->_ignore_predefined = true;
                };
            }
            else if constexpr (traits::c_instantiation_of<action_t, action::store_t>) {
                return [this, vals = action.values]() {
                    if constexpr (not traits::c_is_none<value_type>) {
                        for (const auto& v : vals) {
                            this->_values.emplace_back(v);
                        }
                    }
                };
            }
        }
        else {
            return std::forward<F>(action); // User provided a raw callable
        }
    }

    // attributes
    argument_name _name;
    std::string _help_msg;

    nargs::range _nargs_range;
    [[no_unique_address]] value_arg_specific_type<std::vector<value_type>> _default_values;
    [[no_unique_address]] value_arg_specific_type<optional_specific_type<std::vector<value_type>>>
        _implicit_values;
    [[no_unique_address]] value_arg_specific_type<std::vector<value_type>> _choices;
    [[no_unique_address]] value_arg_specific_type<std::vector<value_action_type>> _value_actions;
    [[no_unique_address]] optional_specific_type<std::vector<state_action_type>> _state_actions;
    [[no_unique_address]] optional_specific_type<std::vector<state_action_type>> _neg_state_actions;

    bool _required : 1;
    bool _suppress_arg_checks : 1 = false;
    bool _suppress_group_checks : 1 = false;
    bool _greedy : 1 = false;
    bool _hidden : 1 = false;

    // parsing result
    bool _last_flag_sign : 1 =
        false; // Tracks the sign of the last flag used (true for positive, false for negative).
    bool _ignore_predefined : 1 = false;

    [[no_unique_address]] optional_specific_type<std::size_t> _count;
    [[no_unique_address]] std::size_t _parsed_nvalues = 0ull;
    std::vector<value_type> _values;

    // default attribute values
    static constexpr bool _default_required = (type == argument_type::positional);
    static constexpr nargs::range _default_nargs_range =
        (type == argument_type::positional) ? nargs::range(1ull) : nargs::any();
    static constexpr nargs::range _default_nargs_range_actual =
        traits::c_is_none<value_type> ? nargs::range(0ull) : _default_nargs_range;
};

/// @brief Positional argument alias.
/// @tparam T The value type accepted by the argument (defaults to std::string).
/// @see argon::argument
template <traits::c_argument_value_type T = std::string>
using positional_argument = argument<argument_type::positional, T>;

/// @brief Optional argument alias.
/// @tparam T The value type accepted by the argument (defaults to std::string).
/// @see argon::argument
template <traits::c_argument_value_type T = std::string>
using optional_argument = argument<argument_type::optional, T>;

} // namespace argon
