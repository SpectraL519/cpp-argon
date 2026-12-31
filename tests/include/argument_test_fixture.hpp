#pragma once

#include <argon/argument.hpp>
#include <argon/util/string.hpp>

using argon::argument;
using argon::argument_name;
using argon::argument_type;
using argon::detail::help_builder;
using argon::traits::argument_result_type;
using argon::traits::c_argument_value_type;
using argon::util::as_string;

namespace argon_testing {

struct argument_test_fixture {
    template <argument_type ArgT, c_argument_value_type T>
    using value_type = typename argument<ArgT, T>::value_type;

    template <argument_type ArgT, c_argument_value_type T>
    bool mark_used(argument<ArgT, T>& arg) const {
        return arg.mark_used();
    }

    template <argument_type ArgT, c_argument_value_type T>
    bool mark_negative_used(argument<ArgT, T>& arg) const {
        return arg.mark_negative_used();
    }

    template <argument_type ArgT, c_argument_value_type T>
    bool set_value(argument<ArgT, T>& arg, const T& value) const {
        return set_value(arg, as_string(value));
    }

    template <argument_type ArgT, c_argument_value_type T>
    bool set_value(argument<ArgT, T>& arg, const std::string& str_value) const {
        return arg.set_value(str_value);
    }

    template <argument_type ArgT, c_argument_value_type T>
    void set_value_force(argument<ArgT, T>& arg, const T& value) const {
        arg._values.emplace_back(value);
        ++arg._parsed_nvalues;
    }

    template <argument_type ArgT, c_argument_value_type T>
    void reset(argument<ArgT, T>& arg) const {
        arg.reset();
    }

    template <argument_type ArgT, c_argument_value_type T>
    void reset_values(argument<ArgT, T>& arg) const {
        arg._values.clear();
        arg._parsed_nvalues = 0ull;
    }

    template <argument_type ArgT, c_argument_value_type T>
    [[nodiscard]] std::weak_ordering nvalues_ordering(const argument<ArgT, T>& arg) const {
        return arg.nvalues_ordering();
    }

    template <argument_type ArgT, c_argument_value_type T>
    [[nodiscard]] help_builder get_help_builder(
        const argument<ArgT, T>& arg, const bool verbose
    ) const {
        return arg.help_builder(verbose);
    }

    // exception message builders
    [[nodiscard]] std::string invalid_value_msg(
        const argument_name& arg_name, const std::string& value
    ) const {
        return std::format("Cannot parse value `{}` for argument [{}].", value, arg_name.str());
    }

    [[nodiscard]] std::string invalid_choice_msg(
        const argument_name& arg_name, const std::string& value
    ) const {
        return std::format(
            "Value `{}` is not a valid choice for argument [{}].", value, arg_name.str()
        );
    }
};

} // namespace argon_testing
