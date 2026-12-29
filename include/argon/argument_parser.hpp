// Copyright (c) 2023-2026 Jakub Musiał
// This file is part of the CPP-ARGON project (https://github.com/SpectraL519/cpp-argon).
// Licensed under the MIT License. See the LICENSE file in the project root for full license information.

/// @file argon/argument_parser.hpp
/// @brief Main library header file. Defines the `argument_parser` class.

#pragma once

#include "argon/argument.hpp"
#include "argon/argument_group.hpp"
#include "argon/detail/ansi.hpp"
#include "argon/detail/argument_token.hpp"
#include "argon/types.hpp"

#include <algorithm>
#include <format>
#include <functional>
#include <iostream>
#include <ranges>
#include <span>

#ifdef ARGON_TESTING

namespace argon_testing {
struct argument_parser_test_fixture;
} // namespace argon_testing

#endif

namespace argon {

class argument_parser;

/// @brief The enumeration of default arguments provided by the library.
/// @ingroup argon-core
enum class default_argument : std::uint8_t {
    /// @brief A positional argument representing a single input file path.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("input")
    ///       .actions<argon::action::observe>(argon::action::check_file_exists())
    ///       .help("Input file path");
    /// @endcode
    p_input,

    /// @brief A positional argument representing a single output file path.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("output")
    ///       .help("Output file path");
    /// @endcode
    p_output,

    /// @brief An optional argument representing the program's help flag.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_optional_argument<argon::none_type>("help")
    ///       .actions<argon::action::on_flag>(argon::action::print_help(parser, EXIT_SUCCESS))
    ///       .help("Display the help message");
    /// @endcode
    o_help,

    /// @brief An optional argument representing the program's version flag.
    /// Equivalent to:
    /// @code{.cpp}
    /// arg_parser.add_optional_argument<none_type>("version", "v")
    ///           .actions<action::on_flag>([&arg_parser]() {
    ///               arg_parser.print_version();
    ///               std::exit(EXIT_SUCCESS);
    ///           })
    ///           .help("Display program's version info");
    /// @endcode
    o_version,

    /// @brief A positional argument representing multiple input file paths.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("input", "i")
    ///       .nargs(1ull)
    ///       .actions<argon::action::observe>(argon::action::check_file_exists())
    ///       .help("Input file path");
    /// @endcode
    o_input,

    /// @brief A positional argument representing multiple output file paths.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("output", "o")
    ///       .nargs(1ull)
    ///       .help("Output file path");
    /// @endcode
    o_output,

    /// @brief A positional argument representing multiple input file paths.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("input", "i")
    ///       .nargs(argon::nargs::at_least(1ull))
    ///       .actions<argon::action::observe>(argon::action::check_file_exists())
    ///       .help("Input file path");
    /// @endcode
    o_multi_input,

    /// @brief A positional argument representing multiple output file paths.
    /// Equivalent to:
    /// @code{.cpp}
    /// parser.add_positional_argument("output", "o")
    ///       .nargs(argon::nargs::at_least(1ull))
    ///       .help("Output file path");
    /// @endcode
    o_multi_output
};

/// @brief The enumeration of policies for handling unknown arguments.
/// @ingroup argon-core
enum class unknown_policy : std::uint8_t {
    fail, ///< Throw an exception when an unknown argument is encountered.
    warn, ///< Issue a warning when an unknown argument is encountered.
    ignore, ///< Ignore unknown arguments.
    as_values ///< Treat unknown arguments as positional values.
};

namespace detail {

void add_default_argument(default_argument, argument_parser&) noexcept;

} // namespace detail

/// @brief The main argument parser class.
///
/// This class provides methods to define positional and optional arguments, set parser options,
/// and parse the command-line input.
///
/// ## Basic Usage:
/// @code{.cpp}
/// #include <argon/argument_parser.hpp>
///
/// int main(int argc, char* argv[]) {
///     // Create the argument parser instance
///     argon::argument_parser parser("fcopy");
///     parser.version("v0.1.0")
///           .description("A simple file copy utility.")
///           .default_arguments(
///             argon::default_argument::o_help,
///             argon::default_argument::o_input,
///             argon::default_argument::o_output
///           )
///           .verbose()
///           .unknown_arguments_policy(argon::unknown_policy::ignore)
///           .try_parse_args(argc, argv);
///
///     // Access parsed argument values
///     const std::string& input_file = parser.value("input");
///     const std::string& output_file = parser.value("output");
///
///     // Application logic here
///     std::cout << "Copying from " << input_file << " to " << output_file << std::endl;
///
///     return 0;
/// }
/// @endcode
/// @ingroup argon-core
class argument_parser {
public:
    /// @brief Callback type for post-parsing handlers.
    using handler_type = std::function<void(argument_parser&)>;

    argument_parser(const argument_parser&) = delete;
    argument_parser& operator=(const argument_parser&) = delete;

    argument_parser(argument_parser&&) = delete;
    argument_parser& operator=(argument_parser&&) = delete;

    /// Constructs a parser with the given name
    explicit argument_parser(const std::string_view name) : argument_parser(name, "", false) {}

    /// @brief Constructs a parser with the name dynamically deduced from argv[0]
    /// @param tag The argon::dynamic_name tag.
    explicit argument_parser(dynamic_name_t) : argument_parser("", "", true) {}

    ~argument_parser() = default;

    /// @brief Returns the parser's name.
    [[nodiscard]] std::string_view name() const noexcept {
        return this->_name;
    }

    /// @brief Returns the parser's full name.
    ///
    /// - For top-level parsers, this is the same as the parser's name.
    /// - For subparsers, the name is prefixed with its parent parser names:
    ///
    /// Example:
    /// - Top-level parser: `git`
    /// - Subparser: `git submodule`
    /// - Nested subparser : `git submodule init`
    [[nodiscard]] std::string_view full_name() const noexcept {
        return this->_full_name;
    }

    /// @brief Set the program version.
    /// @param version The version of the program.
    /// @return Reference to the argument parser.
    /// @throws argon::invalid_configuration if the given version string contains whitespaces.
    argument_parser& version(std::string_view version) {
        for (const char c : version)
            if (std::iscntrl(static_cast<unsigned char>(c)))
                throw invalid_configuration(
                    "The program version cannot contain control characters "
                    "(line breaks, tabs, etc.)!"
                );

        this->_version = version;
        return *this;
    }

    /// @return The program version if set, empty string otherwise.
    [[nodiscard]] const std::string& version() const noexcept {
        return this->_version;
    }

    /// @brief Set the program description.
    /// @param description The description of the program.
    /// @return Reference to the argument parser.
    argument_parser& description(std::string_view description) noexcept {
        this->_description = description;
        return *this;
    }

    /// @return The program description if set, empty string otherwise.
    [[nodiscard]] const std::string& description() const noexcept {
        return this->_description;
    }

    /// @brief Set the verbosity mode.
    /// @note The default verbosity mode value is `false`.
    /// @param v The verbosity mode value.
    /// @return Reference to the argument parser.
    argument_parser& verbose(const bool v = true) noexcept {
        this->_verbose = v;
        return *this;
    }

    /// @return The configured verbosity mode flag.
    [[nodiscard]] bool is_verbose() const noexcept {
        return this->_verbose;
    }

    /// @brief Set the unknown argument flags handling policy.
    /// @param policy The unknown arguments policy value.
    /// @return Reference to the argument parser.
    /// @note The default unknown arguments policy value is `argon::unknown_policy::fail`.
    argument_parser& unknown_arguments_policy(const unknown_policy policy) noexcept {
        this->_unknown_policy = policy;
        return *this;
    }

    /// @return The configured unknown arguments policy.
    [[nodiscard]] unknown_policy unknown_arguments_policy() const noexcept {
        return this->_unknown_policy;
    }

    /// @brief Set the flag character.
    /// @param chr The flag character.
    /// @return Reference to the argument parser.
    /// @throws argon::invalid_configuration if the flag character is not a printable
    ///         ASCII character or if any arguments have already been added to the parser.
    /// @note The default flag character is `'-'`.
    argument_parser& flag_char(const char chr) {
        if (not this->_positional_args.empty() or not this->_optional_args.empty())
            throw invalid_configuration(
                "The flag character must be set before adding any "
                "arguments!"
            );

        if (not std::isprint(static_cast<unsigned char>(chr)))
            throw invalid_configuration("The flag character must be a printable ASCII character!");

        if (chr == _assign_char)
            throw invalid_configuration(
                "The flag character cannot be the same as the assignment "
                "character!"
            );

        this->_flag_char = chr;
        this->_primary_flag_prefix = std::string(_primary_flag_prefix_length, chr);
        return *this;
    }

    /// @return The configured flag character.
    [[nodiscard]] char flag_char() const noexcept {
        return this->_flag_char;
    }

    /// @brief Set the formatting configuration for the help output.
    /// @param cfg The formatting configuration object.
    /// @return Reference to the argument parser.
    argument_parser& formatting(const format_config& cfg) noexcept {
        this->_format_cfg = cfg;
        return *this;
    }

    /// @return The configured help formatting options.
    [[nodiscard]] const format_config& formatting() const noexcept {
        return this->_format_cfg;
    }

    /// @brief Set a handler callback to be invoked automatically after parsing finishes for this parser.
    ///
    /// When parsing completes, only the handler of the deepest invoked parser (i.e. `resolved_parser()`)
    /// is called, if defined. Passing `nullptr` or an empty `std::function` clears the handler.
    ///
    /// @param fn The handler callable with signature `void(argument_parser&)`.
    /// @return Reference to the argument parser.
    argument_parser& handler(handler_type fn) noexcept {
        this->_handler = std::move(fn);
        return *this;
    }

    /// @return The configured post-parsing handler callback.
    [[nodiscard]] const handler_type& handler() const noexcept {
        return this->_handler;
    }

    /// @brief Add default arguments to the argument parser.
    /// @tparam ArgvRange Type of the positional argument discriminator range.
    /// @param arg_discriminators A range of default positional argument discriminators.
    /// @note `arg_discriminators` must be a `std::ranges::range` with the `argon::default_argument` value type.
    /// @return Reference to the argument parser.
    template <traits::c_range_of<default_argument> ArgvRange>
    argument_parser& default_arguments(const ArgvRange& arg_discriminators) noexcept {
        for (const auto arg_discriminator : arg_discriminators)
            detail::add_default_argument(arg_discriminator, *this);
        return *this;
    }

    /// @brief Add default arguments to the argument parser.
    /// @param arg_discriminators A list of default positional argument discriminators.
    /// @return Reference to the argument parser.
    argument_parser& default_arguments(
        const std::initializer_list<default_argument>& arg_discriminators
    ) noexcept {
        return this->default_arguments<>(arg_discriminators);
    }

    /// @brief Add default arguments to the argument parser.
    /// @param arg_discriminators A list of default positional argument discriminators.
    /// @return Reference to the argument parser.
    argument_parser& default_arguments(
        const std::same_as<default_argument> auto... arg_discriminators
    ) noexcept {
        (detail::add_default_argument(arg_discriminators, *this), ...);
        return *this;
    }

    /// @brief Adds a positional argument to the parser's configuration.
    /// @tparam T Type of the argument value.
    /// @param base_name The base name of the argument.
    /// @return Reference to the added positional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    template <traits::c_argument_value_type T = std::string>
    positional_argument<T>& add_positional_argument(const std::string_view base_name) {
        return this->add_positional_argument<T>(this->_gr_positional_args, base_name);
    }

    /// @brief Adds a positional argument to the parser's configuration and binds it to the given group.
    /// @tparam T Type of the argument value.
    /// @param base_name The base name of the argument.
    /// @return Reference to the added positional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    /// @throws std::logic_error if the argument group doesn't belong to the parser.
    template <traits::c_argument_value_type T = std::string>
    positional_argument<T>& add_positional_argument(
        argument_group& group, const std::string_view base_name
    ) {
        this->_validate_group(group);

        auto full_name = group._format_arg_name(base_name);
        this->_verify_arg_name_pattern(full_name);

        const argument_name arg_name(std::move(full_name));
        if (this->_is_arg_name_used(arg_name))
            throw invalid_configuration::argument_name_used(arg_name);

        auto& new_arg_ptr =
            this->_positional_args.emplace_back(std::make_shared<positional_argument<T>>(arg_name));
        group._add_argument(new_arg_ptr);
        return static_cast<positional_argument<T>&>(*new_arg_ptr);
    }

    /// @brief Adds an optional argument to the parser's configuration.
    /// @tparam T Type of the argument value.
    /// @param base_name The base name of the argument.
    /// @param name_discr The discriminator value specifying whether the given name should be treated as primary or secondary.
    /// @return Reference to the added optional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    template <traits::c_argument_value_type T = std::string>
    optional_argument<T>& add_optional_argument(
        const std::string_view base_name, const argument_name_discriminator name_discr = n_primary
    ) {
        return this->add_optional_argument<T>(this->_gr_optional_args, base_name, name_discr);
    }

    /// @brief Adds an optional argument to the parser's configuration.
    /// @tparam T Type of the argument value.
    /// @param base_primary_name The base primary name of the argument.
    /// @param base_secondary_name The base secondary name of the argument.
    /// @return Reference to the added optional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    template <traits::c_argument_value_type T = std::string>
    optional_argument<T>& add_optional_argument(
        const std::string_view base_primary_name, const std::string_view base_secondary_name
    ) {
        return this->add_optional_argument<T>(
            this->_gr_optional_args, base_primary_name, base_secondary_name
        );
    }

    /// @brief Adds an optional argument to the parser's configuration and binds it to the given group.
    /// @tparam T Type of the argument value.
    /// @param group The argument group to bind the new argument to.
    /// @param base_name The base name of the argument.
    /// @param name_discr The discriminator value specifying whether the given name should be treated as primary or secondary.
    /// @return Reference to the added optional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    /// @throws std::logic_error if the argument group doesn't belong to the parser.
    template <traits::c_argument_value_type T = std::string>
    optional_argument<T>& add_optional_argument(
        argument_group& group,
        const std::string_view base_name,
        const argument_name_discriminator name_discr = n_primary
    ) {
        this->_validate_group(group);

        auto full_name = group._format_arg_name(base_name);
        this->_verify_arg_name_pattern(full_name);

        const auto arg_name =
            name_discr == n_primary
                ? argument_name{std::move(full_name), "", this->_flag_char}
                : argument_name{"", std::move(full_name), this->_flag_char};

        if (this->_is_arg_name_used(arg_name))
            throw invalid_configuration::argument_name_used(arg_name);

        auto& new_arg_ptr =
            this->_optional_args.emplace_back(std::make_shared<optional_argument<T>>(arg_name));
        group._add_argument(new_arg_ptr);
        return static_cast<optional_argument<T>&>(*new_arg_ptr);
    }

    /// @brief Adds an optional argument to the parser's configuration and binds it to the given group.
    /// @tparam T Type of the argument value.
    /// @param group The argument group to bind the new argument to.
    /// @param base_primary_name The base primary name of the argument.
    /// @param base_secondary_name The base secondary name of the argument.
    /// @return Reference to the added optional argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    /// @throws std::logic_error if the argument group doesn't belong to the parser.
    template <traits::c_argument_value_type T = std::string>
    optional_argument<T>& add_optional_argument(
        argument_group& group,
        const std::string_view base_primary_name,
        const std::string_view base_secondary_name
    ) {
        this->_validate_group(group);

        auto full_primary_name = group._format_arg_name(base_primary_name);
        this->_verify_arg_name_pattern(full_primary_name);

        auto full_secondary_name = group._format_arg_name(base_secondary_name);
        this->_verify_arg_name_pattern(full_secondary_name);

        const argument_name arg_name(
            std::move(full_primary_name), std::move(full_secondary_name), this->_flag_char
        );
        if (this->_is_arg_name_used(arg_name))
            throw invalid_configuration::argument_name_used(arg_name);

        auto& new_arg_ptr =
            this->_optional_args.emplace_back(std::make_shared<optional_argument<T>>(arg_name));
        group._add_argument(new_arg_ptr);
        return static_cast<optional_argument<T>&>(*new_arg_ptr);
    }

    /// @brief Adds a boolean flag argument (an optional argument with `value_type = bool`) to the parser's configuration.
    /// @tparam StoreImplicitly A boolean value used as the `implicit_values` parameter of the argument.
    /// @note The argument's `default_values` attribute will be set to `not StoreImplicitly`.
    /// @param base_name The primary base name of the flag.
    /// @param name_discr The discriminator value specifying whether the given name should be treated as primary or secondary.
    /// @return Reference to the added boolean flag argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    template <bool StoreImplicitly = true>
    optional_argument<bool>& add_flag(
        const std::string_view base_name, const argument_name_discriminator name_discr = n_primary
    ) {
        return this->add_optional_argument<bool>(base_name, name_discr)
            .default_values(not StoreImplicitly)
            .nargs(0ull)
            .actions<action::on_flag>(action::discard_parsed, action::store(StoreImplicitly));
    }

    /// @brief Adds a boolean flag argument (an optional argument with `value_type = bool`) to the parser's configuration.
    /// @tparam StoreImplicitly A boolean value used as the `implicit_values` parameter of the argument.
    /// @note The argument's `default_values` attribute will be set to `not StoreImplicitly`.
    /// @param base_primary_name The base primary name of the flag.
    /// @param base_secondary_name The base secondary name of the flag.
    /// @return Reference to the added boolean flag argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    template <bool StoreImplicitly = true>
    optional_argument<bool>& add_flag(
        const std::string_view base_primary_name, const std::string_view base_secondary_name
    ) {
        return this->add_optional_argument<bool>(base_primary_name, base_secondary_name)
            .default_values(not StoreImplicitly)
            .nargs(0ull)
            .actions<action::on_flag>(action::discard_parsed, action::store(StoreImplicitly));
    }

    /// @brief Adds a boolean flag argument (an optional argument with `value_type = bool`) to the parser's configuration and binds it to the given group.
    /// @tparam StoreImplicitly A boolean value used as the `implicit_values` parameter of the argument.
    /// @note The argument's `default_values` attribute will be set to `not StoreImplicitly`.
    /// @param group The argument group to bind the new argument to.
    /// @param base_name The base name of the flag.
    /// @param name_discr The discriminator value specifying whether the given name should be treated as primary or secondary.
    /// @return Reference to the added boolean flag argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    /// @throws std::logic_error if the argument group doesn't belong to the parser.
    template <bool StoreImplicitly = true>
    optional_argument<bool>& add_flag(
        argument_group& group,
        const std::string_view base_name,
        const argument_name_discriminator name_discr = n_primary
    ) {
        return this->add_optional_argument<bool>(group, base_name, name_discr)
            .default_values(not StoreImplicitly)
            .nargs(0ull)
            .actions<action::on_flag>(action::discard_parsed, action::store(StoreImplicitly));
    }

    /// @brief Adds a boolean flag argument (an optional argument with `value_type = bool`) to the parser's configuration and binds it to the given group.
    /// @tparam StoreImplicitly A boolean value used as the `implicit_values` parameter of the argument.
    /// @note The argument's `default_values` attribute will be set to `not StoreImplicitly`.
    /// @param group The argument group to bind the new argument to.
    /// @param base_primary_name The base primary name of the flag.
    /// @param base_secondary_name The base secondary name of the flag.
    /// @return Reference to the added boolean flag argument.
    /// @throws argon::invalid_configuration if the argument name is already used or if the argument name pattern is invalid.
    /// @throws std::logic_error if the argument group doesn't belong to the parser.
    template <bool StoreImplicitly = true>
    optional_argument<bool>& add_flag(
        argument_group& group,
        const std::string_view base_primary_name,
        const std::string_view base_secondary_name
    ) {
        return this->add_optional_argument<bool>(group, base_primary_name, base_secondary_name)
            .default_values(not StoreImplicitly)
            .nargs(0ull)
            .actions<action::on_flag>(action::discard_parsed, action::store(StoreImplicitly));
    }

    /// @brief Retrieves an argument's base configuration interface by its name.
    /// @param arg_name The name of the argument.
    /// @return Constant reference to the argument base.
    /// @throws argon::lookup_failure if an argument with the given name cannot be found.
    [[nodiscard]] const argument_base& argument(std::string_view arg_name) const {
        return *this->_get_argument(arg_name);
    }

    /// @brief Adds an argument group with the given name to the parser's configuration.
    /// @param name Name of the group.
    /// @return Reference to the added argument group.
    argument_group& add_group(const std::string_view name) noexcept {
        return *this->_argument_groups.emplace_back(argument_group::_create(*this, name));
    }

    /// @brief Retrieves an argument group by its name.
    /// @param name The name of the group.
    /// @return Reference to the argument group.
    /// @throws argon::lookup_failure if a group with the given name does not exist.
    [[nodiscard]] argument_group& group(std::string_view name) {
        const auto it = std::ranges::find_if(this->_argument_groups, [name](const auto& grp) {
            return grp->_name == name;
        });
        if (it == this->_argument_groups.end())
            throw lookup_failure(
                std::format("Argument group with given name [{}] not found.", name)
            );
        return **it;
    }

    /// @brief Retrieves an argument group by its name.
    /// @param name The name of the group.
    /// @return Constant reference to the argument group.
    /// @throws argon::lookup_failure if a group with the given name does not exist.
    [[nodiscard]] const argument_group& group(std::string_view name) const {
        const auto it = std::ranges::find_if(this->_argument_groups, [name](const auto& grp) {
            return grp->_name == name;
        });
        if (it == this->_argument_groups.end())
            throw lookup_failure(
                std::format("Argument group with given name [{}] not found.", name)
            );
        return **it;
    }

    /// @brief Adds an subparser with the given name to the parser's configuration.
    /// @param name Name of the subparser.
    /// @return Reference to the added subparser.
    argument_parser& add_subparser(const std::string_view name) {
        const auto subparser_it = std::ranges::find(
            this->_subparsers, name, [](const auto& subparser) { return subparser->_name; }
        );
        if (subparser_it != this->_subparsers.end())
            throw std::logic_error(
                std::format(
                    "A subparser with the given name ({}) already exists in parser '{}'",
                    (*subparser_it)->_name,
                    this->_full_name
                )
            );

        return *this->_subparsers.emplace_back(
            std::unique_ptr<argument_parser>(new argument_parser(name, this->_full_name, false))
        );
    }

    /// @brief Retrieves a subparser by its name.
    /// @param name The name of the subparser.
    /// @return Reference to the subparser.
    /// @throws argon::lookup_failure if a subparser with the given name does not exist.
    [[nodiscard]] argument_parser& subparser(std::string_view name) {
        const auto it = std::ranges::find_if(this->_subparsers, [name](const auto& sub) {
            return sub->_name == name;
        });
        if (it == this->_subparsers.end())
            throw lookup_failure(std::format("Subparser with given name [{}] not found.", name));
        return **it;
    }

    /// @brief Retrieves a subparser by its name.
    /// @param name The name of the subparser.
    /// @return Constant reference to the subparser.
    /// @throws argon::lookup_failure if a subparser with the given name does not exist.
    [[nodiscard]] const argument_parser& subparser(std::string_view name) const {
        const auto it = std::ranges::find_if(this->_subparsers, [name](const auto& sub) {
            return sub->_name == name;
        });
        if (it == this->_subparsers.end())
            throw lookup_failure(std::format("Subparser with given name [{}] not found.", name));
        return **it;
    }

    /// @brief Parses the command-line arguments and invokes the resolved parser's handler if set.
    ///
    /// Roughly equivalent to:
    /// ```cpp
    /// parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
    /// ```
    ///
    /// @param argc Number of command-line arguments.
    /// @param argv Array of command-line argument values.
    /// @throws argon::invalid_configuration if the parser is not properly configured.
    /// @throws argon::parsing_failure if the parsing fails due to invalid argument values or unknown arguments.
    void parse_args(int argc, char* argv[]) {
        if (argc > 0)
            this->_resolve_name(argv[0]);

        this->parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)));
    }

    /// @brief Parses the command-line arguments and invokes the resolved parser's handler if set.
    /// @tparam ArgvRange The argument range type.
    /// @param argv_rng A range of command-line argument values.
    /// @note `argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`.
    /// @attention This overload of the `parse_args` function assumes that the program name argument has already been discarded.
    /// @throws argon::invalid_configuration if the parser is not properly configured.
    /// @throws argon::parsing_failure if the parsing fails due to invalid argument values or unknown arguments.
    /// @throws std::logic_error if the program name has not been resolved before calling this function.
    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    void parse_args(const ArgvRange& argv_rng) {
        auto result = this->_parse(argv_rng, false);
        _invoke_handler(*result.active_parser);
    }

    /// @brief Parses the command-line arguments and exits on error.
    ///
    /// Roughly equivalent to:
    /// ```cpp
    /// try_parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
    /// ```
    ///
    /// @param argc Number of command-line arguments.
    /// @param argv Array of command-line argument values.
    void try_parse_args(int argc, char* argv[]) {
        if (argc > 0)
            this->_resolve_name(argv[0]);

        this->try_parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)));
    }

    /// @brief Parses the command-line arguments and exits on error.
    ///
    /// Calls the argument parsing routine in a try-catch block. If an `argon::argument_parser_exception`
    /// is thrown during parsing, its message and the resolved parser are printed to `std::cerr` and the
    /// function exits with `EXIT_FAILURE` status. After parsing succeeds, the resolved parser's handler
    /// (if configured) is invoked outside the try-catch block so handler exceptions propagate normally.
    ///
    /// @tparam ArgvRange The argument range type.
    /// @param argv_rng A range of command-line argument values.
    /// @note `argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`.
    /// @attention This overload of the `try_parse_args` function assumes that the program name argument has already been discarded.
    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    void try_parse_args(const ArgvRange& argv_rng) {
        auto result = this->_try_parse(argv_rng, false);
        _invoke_handler(*result.active_parser);
    }

    /// @brief Parses the known command-line arguments and invokes the resolved parser's handler if set.
    ///
    /// Roughly equivalent to:
    /// ```cpp
    /// parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
    /// ```
    ///
    /// An argument is considered "known" if it was defined using the parser's argument declaraion methods:
    /// - `add_positional_argument`
    /// - `add_optional_argument`
    /// - `add_flag`
    ///
    /// @param argc Number of command-line arguments.
    /// @param argv Array of command-line argument values.
    /// @return A vector of unknown argument values.
    /// @throws argon::invalid_configuration if the parser is not properly configured.
    /// @throws argon::parsing_failure if the parsing fails due to invalid argument values.
    std::vector<std::string> parse_known_args(int argc, char* argv[]) {
        if (argc > 0)
            this->_resolve_name(argv[0]);

        return this->parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)));
    }

    /// @brief Parses the known command-line arguments and invokes the resolved parser's handler if set.
    ///
    /// * An argument is considered "known" if it was defined using the parser's argument declaraion methods:
    /// - `add_positional_argument`
    /// - `add_optional_argument`
    /// - `add_flag`
    ///
    /// @tparam ArgvRange The argument range type.
    /// @param argv_rng A range of command-line argument values.
    /// @note `argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`.
    /// @attention This overload of the `parse_known_args` function assumes that the program name argument already been discarded.
    /// @throws argon::invalid_configuration if the parser is not properly configured.
    /// @throws argon::parsing_failure if the parsing fails due to invalid argument values.
    /// @throws std::logic_error if the program name has not been resolved before calling this function.
    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    std::vector<std::string> parse_known_args(const ArgvRange& argv_rng) {
        auto result = this->_parse(argv_rng, true);
        _invoke_handler(*result.active_parser);
        return std::move(result.unknown_args);
    }

    /// @brief Parses the known command-line arguments and exits on error.
    ///
    /// Roughly equivalent to:
    /// ```cpp
    /// try_parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
    /// ```
    ///
    /// @param argc Number of command-line arguments.
    /// @param argv Array of command-line argument values.
    /// @return A vector of unknown argument values.
    std::vector<std::string> try_parse_known_args(int argc, char* argv[]) {
        if (argc > 0)
            this->_resolve_name(argv[0]);

        return this->try_parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)));
    }

    /// @brief Parses known the command-line arguments and exits on error.
    ///
    /// Calls the known-argument parsing routine in a try-catch block. If an `argon::argument_parser_exception`
    /// is thrown during parsing, its message and the resolved parser are printed to `std::cerr` and the
    /// function exits with `EXIT_FAILURE` status. After parsing succeeds, the resolved parser's handler
    /// (if configured) is invoked outside the try-catch block so handler exceptions propagate normally,
    /// and the vector of unknown arguments is returned.
    ///
    /// @tparam ArgvRange The argument range type.
    /// @param argv_rng A range of command-line argument values.
    /// @note `argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`.
    /// @return A vector of unknown argument values.
    /// @attention This overload of the `try_parse_known_args` function assumes that the program name argument has already been discarded.
    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    std::vector<std::string> try_parse_known_args(const ArgvRange& argv_rng) {
        auto result = this->_try_parse(argv_rng, true);
        _invoke_handler(*result.active_parser);
        return std::move(result.unknown_args);
    }

    // --- parsing state and argument value getters ---

    /// @brief Check whether this parser was invoked.
    /// @return `true` if the parser was selected when parsing the command-line arguments, `false` otherwise.
    /// @note A parser is *invoked* as soon as the parser is selected during parsing, even if parsing is later delegated to one of its subparsers.
    [[nodiscard]] bool invoked() const noexcept {
        return this->_invoked;
    }

    /// @brief Check whether the parser has finalized parsing its own arguments.
    /// @return `true` if parsing was completed for the parser, `false` otherwise.
    [[nodiscard]] bool finalized() const noexcept {
        return this->_finalized;
    }

    /// @brief Returns the *deepest invoked parser* from the most recent parsing pass.
    /// @return Reference to the finalized parser that ultimately processed the arguments.
    [[nodiscard]] argument_parser& resolved_parser() noexcept {
        if (this->_last_resolved == nullptr)
            return *this;
        return this->_last_resolved->resolved_parser();
    }

    /// @brief Check if a specific argument was used in the command-line.
    /// @param arg_name The name of the argument.
    /// @return `true` if the argument was used on the command line, `false` otherwise.
    [[nodiscard]] bool is_used(std::string_view arg_name) const {
        return this->_get_argument(arg_name)->is_used();
    }

    /// @brief Check if the given argument has a value.
    /// @param arg_name The name of the argument.
    /// @return `true` if the argument has a value, `false` otherwise.
    [[nodiscard]] bool has_value(std::string_view arg_name) const {
        return this->_get_argument(arg_name)->has_value();
    }

    /// @brief Get the given argument's usage count.
    /// @param arg_name The name of the argument.
    /// @return The number of times the argument has been used.
    [[nodiscard]] std::size_t count(std::string_view arg_name) const {
        return this->_get_argument(arg_name)->count();
    }

    /// @brief Get the value of the given argument.
    /// @tparam T Type of the argument value.
    /// @param arg_name The name of the argument.
    /// @return The value of the argument.
    /// @throws argon::lookup_failure, argon::type_error
    template <traits::c_argument_value_type T = std::string>
    [[nodiscard]] traits::argument_result_type<T> value(std::string_view arg_name) const {
        const auto arg = this->_get_argument(arg_name);

        const auto* typed_arg = dynamic_cast<const typed_argument_base<T>*>(arg.get());
        if (not typed_arg)
            throw type_error::invalid_value_type<T>(arg->name());

        return typed_arg->value();
    }

    /// @brief Get the value of the given argument, if it has any, or a fallback value, if not.
    /// @tparam T Type of the argument value.
    /// @tparam U The default value type.
    /// @param arg_name The name of the argument.
    /// @param fallback_value The fallback value.
    /// @return The value of the argument.
    /// @throws argon::lookup_failure, argon::type_error
    template <traits::c_argument_value_type T = std::string, std::convertible_to<T> U>
    [[nodiscard]] T value_or(std::string_view arg_name, U&& fallback_value) const {
        const auto arg = this->_get_argument(arg_name);

        const auto* typed_arg = dynamic_cast<const typed_argument_base<T>*>(arg.get());
        if (not typed_arg)
            throw type_error::invalid_value_type<T>(arg->name());

        try {
            return typed_arg->value();
        }
        catch (const std::logic_error&) {
            // positional: no value parsed
            // optional: no value parsed + no predefined value
            return T{std::forward<U>(fallback_value)};
        }
    }

    /// @brief Get all values of the given argument.
    /// @tparam T Type of the argument values.
    /// @param arg_name The name of the argument.
    /// @return The values of the argument as a vector.
    /// @throws argon::lookup_failure, argon::type_error
    template <traits::c_argument_value_type T = std::string>
    [[nodiscard]] const std::vector<T>& values(std::string_view arg_name) const {
        const auto arg = this->_get_argument(arg_name);

        const auto* typed_arg = dynamic_cast<const typed_argument_base<T>*>(arg.get());
        if (not typed_arg)
            throw type_error::invalid_value_type<T>(arg->name());

        return typed_arg->values();
    }

    /// @brief Reset the state of the parser.
    /// @note This function resets the state of the parser and all its arguments and subparsers, but does not reset the parser's configuration.
    void reset() noexcept {
        // reset own state
        if (this->_name_res == name_resolution::dynamically_resolved) {
            this->_name.clear();
            this->_full_name.clear();
            this->_name_res = name_resolution::unresolved;
            for (const auto& subparser : this->_subparsers)
                subparser->_update_name(this->_full_name);
        }
        this->_invoked = false;
        this->_finalized = false;
        this->_last_resolved = nullptr;

        // reset arguments
        for (const auto& arg : this->_positional_args)
            arg->reset();
        for (const auto& arg : this->_optional_args)
            arg->reset();

        // recursively reset subparsers
        for (const auto& subparser : this->_subparsers)
            subparser->reset();
    }

    /// @brief Prints the argument parser's help message to an output stream.
    /// @param verbose The verbosity mode value.
    /// @param os The output stream.
    void print_help(const bool verbose, std::ostream& os = std::cout) const noexcept {
        std::string header = "Program: " + this->_full_name;
        if (not this->_version.empty())
            header += ' ' + this->_version;
        os << detail::apply_style(header, this->_format_cfg.header_style) << '\n';

        if (not this->_description.empty()) {
            os << '\n'
               << detail::apply_style(
                      util::align_text(
                          this->_description,
                          this->_format_cfg.indent_width,
                          this->_format_cfg.max_line_width
                      ),
                      this->_format_cfg.base_style
                  )
               << '\n';
        }

        this->_print_subparsers(os);
        for (const auto& group : this->_argument_groups)
            this->_print_group(os, *group, verbose);
    }

    /// @brief Prints the argument parser's version info to an output stream.
    ///
    /// If no version was specified for the parser, `(version unspecified)` will be printed.
    ///
    /// @param os The output stream.
    void print_version(std::ostream& os = std::cout) const noexcept {
        os << this->_full_name;
        if (this->_version.empty())
            os << " (version unspecified)" << '\n';
        else
            os << ' ' << this->_version << '\n';
    }

    /// @brief Prints the argument parser's details to an output stream.
    ///
    /// An `os << parser` operation is equivalent to a `parser.print_help(_verbose, os)` call,
    /// where `_verbose` is the inner verbosity mode, which can be set with the @ref verbose function.
    ///
    /// @param os The output stream.
    /// @param parser The argument parser to print.
    /// @return The modified output stream.
    friend std::ostream& operator<<(std::ostream& os, const argument_parser& parser) noexcept {
        parser.print_help(parser._verbose, os);
        return os;
    }

    /// @return The universal assignment character used to assign values inline.
    [[nodiscard]] static constexpr char assign_char() noexcept {
        return _assign_char;
    }

#ifdef ARGON_TESTING
    friend struct ::argon_testing::argument_parser_test_fixture;
#endif

private:
    using arg_ptr_t = std::shared_ptr<argument_base>;
    using arg_ptr_vec_t = std::vector<arg_ptr_t>;
    using arg_ptr_vec_iter_t = typename arg_ptr_vec_t::iterator;

    using arg_group_ptr_t = std::unique_ptr<argument_group>;
    using arg_group_ptr_vec_t = std::vector<arg_group_ptr_t>;

    using arg_parser_ptr_t = std::unique_ptr<argument_parser>;
    using arg_parser_ptr_vec_t = std::vector<arg_parser_ptr_t>;

    using arg_token_vec_t = std::vector<detail::argument_token>;
    using arg_token_vec_iter_t = typename arg_token_vec_t::const_iterator;

    enum class name_resolution : std::uint8_t {
        unresolved,
        statically_resolved,
        dynamically_resolved
    };

    struct parsing_state {
        parsing_state(argument_parser& parser, const bool parse_known_only = false)
        : active_parser(&parser),
          curr_arg(nullptr),
          curr_pos_arg_it(parser._positional_args.begin()),
          parse_known_only(parse_known_only) {}

        void set_parser(argument_parser& parser) {
            this->active_parser = &parser;
            this->curr_arg = nullptr;
            this->curr_pos_arg_it = parser._positional_args.begin();
        }

        argument_parser* active_parser;
        arg_ptr_t curr_arg;
        arg_ptr_vec_iter_t curr_pos_arg_it;
        const bool parse_known_only;
        std::vector<std::string> unknown_args;
    };

    struct parse_result {
        argument_parser* active_parser = nullptr;
        std::vector<std::string> unknown_args;
    };

    argument_parser(
        const std::string_view name, const std::string_view parent_name, const bool dynamic
    )
    : _name(name),
      _full_name(
          dynamic
              ? ""
              : std::format("{}{}{}", parent_name, std::string(not parent_name.empty(), ' '), name)
      ),
      _name_res(dynamic ? name_resolution::unresolved : name_resolution::statically_resolved),
      _gr_positional_args(add_group("Positional Arguments")),
      _gr_optional_args(add_group("Optional Arguments")) {
        if (this->_name_res == name_resolution::statically_resolved) {
            if (name.empty())
                throw invalid_configuration("The program name cannot be empty!");

            if (util::contains_whitespaces(name))
                throw invalid_configuration(
                    "The program name cannot contain whitespace characters!"
                );
        }
    }

    void _resolve_name(std::string_view path) {
        if (this->_name_res != name_resolution::unresolved)
            return;

        const auto pos = path.find_last_of("/\\");
        this->_name = path.substr(pos == std::string_view::npos ? 0 : pos + 1);

        if (this->_name.empty())
            this->_name = "unknown";

        this->_full_name = this->_name;
        this->_name_res = name_resolution::dynamically_resolved;

        for (auto& sub : this->_subparsers)
            sub->_update_name(this->_full_name);
    }

    // TODO: properly set the state of the parser's name resolution
    // Consider passing an additional state param to the function
    void _update_name(std::string_view parent_name) {
        this->_full_name = std::format("{} {}", parent_name, this->_name);
        for (auto& sub : this->_subparsers)
            sub->_update_name(this->_full_name);
    }

    void _verify_arg_name_pattern(const std::string_view arg_name) const {
        if (arg_name.empty())
            throw invalid_configuration::invalid_argument_name(
                arg_name, "An argument name cannot be empty."
            );

        if (util::contains_whitespaces(arg_name))
            throw invalid_configuration::invalid_argument_name(
                arg_name, "An argument name cannot contain whitespaces."
            );

        if (arg_name.front() == this->_flag_char)
            throw invalid_configuration::invalid_argument_name(
                arg_name,
                std::format(
                    "An argument name cannot begin with a flag prefix character ({}).",
                    this->_flag_char
                )
            );

        if (std::isdigit(arg_name.front()))
            throw invalid_configuration::invalid_argument_name(
                arg_name, "An argument name cannot begin with a digit."
            );
    }

    [[nodiscard]] auto _name_match_predicate(
        const std::string_view arg_name,
        const argument_name::match_type m_type = argument_name::m_any
    ) const noexcept {
        return [=](const arg_ptr_t& arg) { return arg->name().match(arg_name, m_type); };
    }

    [[nodiscard]] auto _name_match_predicate(const argument_name& arg_name) const noexcept {
        return [&arg_name](const arg_ptr_t& arg) { return arg->name().match(arg_name); };
    }

    [[nodiscard]] bool _is_arg_name_used(const argument_name& arg_name) const noexcept {
        const auto predicate = this->_name_match_predicate(arg_name);

        if (std::ranges::find_if(this->_positional_args, predicate) != this->_positional_args.end())
            return true;

        if (std::ranges::find_if(this->_optional_args, predicate) != this->_optional_args.end())
            return true;

        return false;
    }

    void _validate_group(const argument_group& group) {
        if (group._parser != this)
            throw std::logic_error(
                std::format(
                    "An argument group '{}' does not belong to the given parser.", group._name
                )
            );
    }

    static void _invoke_handler(argument_parser& resolved) {
        if (resolved._handler)
            resolved._handler(resolved);
    }

    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    parse_result _parse(const ArgvRange& argv_rng, const bool parse_known_only) {
        if (this->_name_res == name_resolution::unresolved)
            throw std::logic_error(
                "Dynamic program name must be resolved before calling parsing "
                "the program's arguments"
            );

        parsing_state state(*this, parse_known_only);
        this->_parse_args_impl(std::ranges::begin(argv_rng), std::ranges::end(argv_rng), state);

        if (not parse_known_only and not state.unknown_args.empty())
            throw parsing_failure(
                std::format(
                    "Failed to deduce the argument for values [{}]", util::join(state.unknown_args)
                )
            );

        return {
            .active_parser = state.active_parser, .unknown_args = std::move(state.unknown_args)
        };
    }

    template <traits::c_forward_range_of<std::string, traits::type_validator::convertible> ArgvRange>
    parse_result _try_parse(const ArgvRange& argv_rng, const bool parse_known_only) {
        try {
            return this->_parse(argv_rng, parse_known_only);
        }
        catch (const argon::argument_parser_exception& err) {
            std::cerr << "[argon::error] " << err.what() << '\n' << this->resolved_parser() << '\n';
            std::exit(EXIT_FAILURE);
        }
    }

    template <traits::c_forward_iterator_of<std::string, traits::type_validator::convertible> AIt>
    void _parse_args_impl(AIt args_begin, const AIt args_end, parsing_state& state) {
        this->_invoked = true;

        if (args_begin != args_end) {
            // try to match a subparser
            const auto subparser_it =
                std::ranges::find(this->_subparsers, *args_begin, [](const auto& subparser) {
                    return subparser->_name;
                });
            if (subparser_it != this->_subparsers.end()) {
                auto& subparser = **subparser_it;
                this->_last_resolved = &subparser;
                state.set_parser(subparser);
                subparser._parse_args_impl(++args_begin, args_end, state);
                return;
            }
        }

        this->_last_resolved = nullptr;

        // process command-line arguments within the current parser
        this->_validate_argument_configuration();
        for (const auto& tok : this->_tokenize(args_begin, args_end, state))
            this->_parse_token(tok, state);
        this->_verify_final_state();
        this->_finalized = true;
    }

    void _validate_argument_configuration() const {
        // step 1
        arg_ptr_t non_required_arg = nullptr;
        for (const auto& arg : this->_positional_args) {
            if (not arg->is_required()) {
                non_required_arg = arg;
                continue;
            }

            if (non_required_arg and arg->is_required())
                throw invalid_configuration(
                    std::format(
                        "Required positional argument [{}] cannot be defined after a non-required "
                        "positional argument [{}].",
                        arg->name().str(),
                        non_required_arg->name().str()
                    )
                );
        }
    }

    template <traits::c_forward_iterator_of<std::string, traits::type_validator::convertible> AIt>
    [[nodiscard]] arg_token_vec_t _tokenize(
        AIt args_begin, const AIt args_end, const parsing_state& state
    ) {
        arg_token_vec_t toks;
        toks.reserve(static_cast<std::size_t>(std::ranges::distance(args_begin, args_end)));
        std::ranges::for_each(args_begin, args_end, [&](const auto& arg_value) {
            this->_tokenize_arg(arg_value, toks, state);
        });
        return toks;
    }

    void _tokenize_arg(
        const std::string_view arg_value, arg_token_vec_t& toks, const parsing_state& state
    ) {
        std::string_view flag_str = arg_value;
        std::optional<std::string_view> inline_value = std::nullopt;

        // Split the token if it starts with a flag and contains the assignment character
        if (arg_value.starts_with(this->_flag_char)) {
            if (const auto assign_pos = arg_value.find(_assign_char);
                assign_pos != std::string_view::npos) {
                flag_str = arg_value.substr(0, assign_pos);
                inline_value = arg_value.substr(assign_pos + 1);
            }
        }

        detail::argument_token tok{
            .type = this->_deduce_token_type(flag_str), .value = std::string(flag_str), .args = {}
        };

        if (not tok.is_flag_token() or this->_validate_flag_token(tok)) {
            toks.emplace_back(std::move(tok));
            if (inline_value.has_value()) { // push the additional value token
                toks.emplace_back(
                    detail::argument_token{
                        .type = detail::argument_token::t_value,
                        .value = std::string(inline_value.value()),
                        .args = {}
                    }
                );
            }
            return;
        }

        // not a value token -> flag token
        // flag token could not be validated -> unknown flag
        if (state.parse_known_only) { // do nothing (will be handled during parsing)
            tok.value = std::string(arg_value); // Restore the original argument value
            toks.emplace_back(std::move(tok));
            return;
        }

        switch (this->_unknown_policy) {
        case unknown_policy::fail:
            throw parsing_failure::unknown_argument(arg_value);
        case unknown_policy::warn:
            std::cerr << "[argon::warning] Unknown argument '" << arg_value << "' will be ignored."
                      << '\n';
            [[fallthrough]];
        case unknown_policy::ignore:
            return;
        case unknown_policy::as_values:
            tok.type = detail::argument_token::t_value;
            tok.value = std::string(arg_value);
            toks.emplace_back(std::move(tok));
            break;
        }
    }

    // The token's *initial* type is deduced using the following rules:
    // - `t_value`: an argument contains whitespace characters or cannot be a flag token
    // - `t_flag_primary`: an argument begins with a primary flag prefix (`--`)
    // - `t_flag_secondary`: an argument begins with a secondary flag prefix (`-`)
    // - `t_flag_compound`: INITIALLY a token can NEVER have a compound flag type (may only be set when a flag token is validated)
    [[nodiscard]] detail::argument_token::token_type _deduce_token_type(
        const std::string_view arg_value
    ) const noexcept {
        if (util::contains_whitespaces(arg_value))
            return detail::argument_token::t_value;

        if (arg_value.starts_with(this->_primary_flag_prefix))
            return detail::argument_token::t_flag_primary;

        if (arg_value.starts_with(this->_flag_char))
            return detail::argument_token::t_flag_secondary;

        return detail::argument_token::t_value;
    }

    // 1. Checks if a flag token is valid based on its value.
    // 2. Extends the `args` member of the token if an argument(s) with the given name (token's value) is present.
    [[nodiscard]] bool _validate_flag_token(detail::argument_token& tok) noexcept {
        const auto opt_arg_it = this->_find_opt_arg(tok);
        if (opt_arg_it == this->_optional_args.end())
            return this->_validate_compound_flag_token(tok);

        tok.args.emplace_back(*opt_arg_it);
        return true;
    }

    // NOTE: If the token is a valid compound flag, its type is changed to `t_flag_compound`
    //       and its `args` list is extended with all the arguments the token represents.
    bool _validate_compound_flag_token(detail::argument_token& tok) noexcept {
        if (tok.type != detail::argument_token::t_flag_secondary)
            return false;

        const auto actual_tok_value = this->_strip_flag_prefix(tok);

        // Iterate over all argument groups to check for matching affixes
        for (const auto& group : this->_argument_groups) {
            // The token must be long enough to contain the affixes and at least one compound character
            if (actual_tok_value.length() <= group->_prefix.length() + group->_suffix.length())
                continue;

            // The token must correctly start and end with the group's affixes
            if (not(actual_tok_value.starts_with(group->_prefix)
                    and actual_tok_value.ends_with(group->_suffix)))
                continue;

            // Extract the middle characters which represent the actual compound flag
            const std::string_view flag = actual_tok_value.substr(
                group->_prefix.length(),
                actual_tok_value.length() - group->_prefix.length() - group->_suffix.length()
            );

            tok.args.clear();
            tok.args.reserve(flag.length());

            bool all_match = true;
            std::string expected_secondary_name;
            expected_secondary_name.reserve(
                group->_prefix.length() + 1ull + group->_suffix.length()
            );

            for (const char c : flag) {
                // Reconstruct the expected secondary name
                expected_secondary_name = group->_prefix;
                expected_secondary_name += c;
                expected_secondary_name += group->_suffix;

                const auto opt_arg_it = std::ranges::find_if(
                    this->_optional_args,
                    this->_name_match_predicate(expected_secondary_name, argument_name::m_secondary)
                );

                if (opt_arg_it == this->_optional_args.end()) {
                    all_match = false;
                    break;
                }

                tok.args.emplace_back(*opt_arg_it);
            }

            // If every reconstructed character matched an argument in this group, it's valid
            if (all_match) {
                tok.type = detail::argument_token::t_flag_compound;
                return true;
            }
        }

        // If no group matched entirely, clear arguments and fail
        tok.args.clear();
        return false;
    }

    [[nodiscard]] arg_ptr_vec_iter_t _find_opt_arg(detail::argument_token& flag_tok) noexcept {
        if (not flag_tok.is_flag_token())
            return this->_optional_args.end();

        const auto actual_tok_value = this->_strip_flag_prefix(flag_tok);

        if (flag_tok.type == detail::argument_token::t_flag_primary) {
            // Match by primary name
            auto it = std::ranges::find_if(
                this->_optional_args,
                this->_name_match_predicate(actual_tok_value, argument_name::m_primary)
            );
            if (it != this->_optional_args.end())
                return it;

            // Match by negative name if it can't be matched by primary
            it = std::ranges::find_if(
                this->_optional_args,
                this->_name_match_predicate(actual_tok_value, argument_name::m_negative)
            );
            if (it != this->_optional_args.end()) {
                flag_tok.type = detail::argument_token::t_flag_negative;
                return it;
            }

            // Not found
            return this->_optional_args.end();
        }

        // Secondary and compound flags cannot have a negative prefix
        return std::ranges::find_if(
            this->_optional_args,
            this->_name_match_predicate(actual_tok_value, argument_name::m_secondary)
        );
    }

    [[nodiscard]] std::string_view _strip_flag_prefix(
        const detail::argument_token& tok
    ) const noexcept {
        switch (tok.type) {
        case detail::argument_token::t_flag_primary:
            return std::string_view(tok.value).substr(_primary_flag_prefix_length);
        case detail::argument_token::t_flag_secondary:
            return std::string_view(tok.value).substr(_secondary_flag_prefix_length);
        default:
            return tok.value;
        }
    }

    void _parse_token(const detail::argument_token& tok, parsing_state& state) {
        if (state.curr_arg and state.curr_arg->is_greedy()) {
            this->_set_argument_value(tok.value, state);
            return;
        }

        if (tok.is_flag_token())
            this->_parse_flag_token(tok, state);
        else
            this->_parse_value_token(tok, state);
    }

    void _parse_flag_token(const detail::argument_token& tok, parsing_state& state) {
        if (not tok.is_valid_flag_token()) {
            if (state.parse_known_only) {
                state.curr_arg.reset();
                state.unknown_args.emplace_back(tok.value);
                return;
            }
            else {
                // should never happen as unknown flags are filtered out during tokenization
                throw parsing_failure::unknown_argument(tok.value);
            }
        }

        for (const auto& arg : tok.args) {
            const bool accepts_values =
                (tok.type == detail::argument_token::t_flag_negative)
                    ? arg->mark_negative_used()
                    : arg->mark_used();

            if (accepts_values)
                state.curr_arg = arg;
            else
                state.curr_arg.reset();
        }
    }

    void _parse_value_token(const detail::argument_token& tok, parsing_state& state) {
        if (not state.curr_arg) {
            if (state.curr_pos_arg_it == this->_positional_args.end()) {
                state.unknown_args.emplace_back(tok.value);
                return;
            }

            state.curr_arg = *state.curr_pos_arg_it;
        }

        this->_set_argument_value(tok.value, state);
    }

    // NOTE: This function assumes that the current argument is set (i.e. `state.curr_arg != nullptr`)
    void _set_argument_value(const std::string_view value, parsing_state& state) {
        if (state.curr_arg->set_value(std::string(value)))
            return; // argument still accepts values

        // advance to the next positional argument if possible
        if (state.curr_arg->is_positional()
            and state.curr_pos_arg_it != this->_positional_args.end())
            ++state.curr_pos_arg_it;

        state.curr_arg.reset();
    }

    void _verify_final_state() const {
        const auto [supress_group_checks, suppress_arg_checks] = this->_are_checks_suppressed();
        for (const auto& group : this->_argument_groups)
            this->_verify_group_requirements(*group, supress_group_checks, suppress_arg_checks);
    }

    // NOTE: Returns pair: <are-group-checks-suppressed, are-argument-checks-suppressed>
    [[nodiscard]] std::pair<bool, bool> _are_checks_suppressed() const noexcept {
        bool suppress_group_checks = false;
        bool suppress_arg_checks = false;

        auto check_arg = [&](const arg_ptr_t& arg) {
            if (arg->is_used()) {
                if (arg->suppresses_group_checks())
                    suppress_group_checks = true;
                if (arg->suppresses_arg_checks())
                    suppress_arg_checks = true;
            }
        };

        // TODO: use std::views::concat after the transition to C++26
        std::ranges::for_each(this->_positional_args, check_arg);
        std::ranges::for_each(this->_optional_args, check_arg);
        return {suppress_group_checks, suppress_arg_checks};
    }

    void _verify_group_requirements(
        const argument_group& group,
        const bool suppress_group_checks,
        const bool suppress_arg_checks
    ) const {
        if (group._arguments.empty())
            return;

        if (not suppress_group_checks) {
            const auto n_used_args = static_cast<std::size_t>(std::ranges::count_if(
                group._arguments, [](const auto& arg) { return arg->is_used(); }
            ));

            if (group._mutually_exclusive) {
                if (n_used_args > 1ull)
                    throw parsing_failure(
                        std::format(
                            "At most one argument from the mutually exclusive group '{}' can be "
                            "used",
                            group._name
                        )
                    );

                const auto used_arg_it = std::ranges::find_if(
                    group._arguments, [](const auto& arg) { return arg->is_used(); }
                );

                if (used_arg_it != group._arguments.end()) {
                    // only the one used argument has to be validated
                    this->_verify_argument_requirements(*used_arg_it, suppress_arg_checks);
                    return;
                }
            }

            if (group._required and n_used_args == 0ull)
                throw parsing_failure(
                    std::format(
                        "At least one argument from the required group '{}' must be used",
                        group._name
                    )
                );
        }

        // all arguments in the group have to be validated
        for (const auto& arg : group._arguments)
            this->_verify_argument_requirements(arg, suppress_arg_checks);
    }

    void _verify_argument_requirements(const arg_ptr_t& arg, const bool suppress_arg_checks) const {
        if (suppress_arg_checks)
            return;

        if (arg->is_required() and not arg->has_value())
            throw parsing_failure(
                std::format("No values parsed for a required argument [{}]", arg->name().str())
            );
        if (const auto nv_ord = arg->nvalues_ordering(); not std::is_eq(nv_ord))
            throw parsing_failure::invalid_nvalues(arg->name(), nv_ord);
    }

    // NOTE: Throws if not found
    [[nodiscard]] arg_ptr_t _get_argument(std::string_view arg_name) const {
        const auto predicate = this->_name_match_predicate(arg_name);

        if (auto pos_arg_it = std::ranges::find_if(this->_positional_args, predicate);
            pos_arg_it != this->_positional_args.end()) {
            return *pos_arg_it;
        }

        if (auto opt_arg_it = std::ranges::find_if(this->_optional_args, predicate);
            opt_arg_it != this->_optional_args.end()) {
            return *opt_arg_it;
        }

        throw lookup_failure::argument_not_found(arg_name);
    }

    void _print_subparsers(std::ostream& os) const noexcept {
        if (this->_subparsers.empty())
            return;

        os << '\n' << detail::apply_style("Commands:", this->_format_cfg.header_style) << '\n';

        std::vector<detail::help_builder> builders;
        builders.reserve(this->_subparsers.size());

        for (const auto& subparser : this->_subparsers)
            builders.emplace_back(subparser->_name, subparser->_description);

        std::size_t max_subparser_name_length = 0ull;
        for (const auto& bld : builders)
            max_subparser_name_length = std::max(max_subparser_name_length, bld.name.length());

        for (const auto& bld : builders)
            os << '\n' << bld.build_base(this->_format_cfg, max_subparser_name_length);

        os << '\n';
    }

    // NOTE: A group is only printed if it's not hidden and has at least one visible argument
    void _print_group(
        std::ostream& os, const argument_group& group, const bool verbose
    ) const noexcept {
        if (group._hidden)
            return;

        auto visible_args = std::views::filter(group._arguments, [](const auto& arg) {
            return not arg->is_hidden();
        });

        if (std::ranges::empty(visible_args))
            return;

        os << '\n' << detail::apply_style(group._name + ':', this->_format_cfg.header_style);

        std::vector<std::string_view> group_attrs;
        if (group._required)
            group_attrs.emplace_back("required");
        if (group._mutually_exclusive)
            group_attrs.emplace_back("mutually exclusive");
        if (not group_attrs.empty()) {
            os << detail::apply_style(
                " (" + util::join(group_attrs) + ')', this->_format_cfg.base_style
            );
        }
        os << '\n';

        if (not group._description.empty()) {
            os << '\n'
               << detail::apply_style(
                      util::align_text(
                          group._description,
                          this->_format_cfg.indent_width,
                          this->_format_cfg.max_line_width
                      ),
                      this->_format_cfg.base_style
                  )
               << '\n';
        }

        if (verbose) {
            for (const auto& arg : visible_args)
                os << '\n' << arg->help_builder(verbose).build(this->_format_cfg);

            os << '\n';
        }
        else {
            std::vector<detail::help_builder> builders;
            builders.reserve(group._arguments.size());

            for (const auto& arg : visible_args)
                builders.emplace_back(arg->help_builder(verbose));

            std::size_t max_arg_name_length = 0ull;
            for (const auto& bld : builders)
                max_arg_name_length = std::max(max_arg_name_length, bld.name.length());

            for (const auto& bld : builders)
                os << '\n' << bld.build_base(this->_format_cfg, max_arg_name_length);

            os << '\n';
        }
    }

    // --- attributes ---

    std::string _name;
    std::string _full_name; // Format: "<parent-parser-names>... <program-name>".
    std::string _description;
    std::string _version;

    unknown_policy _unknown_policy = unknown_policy::fail;

    char _flag_char = '-';
    std::string _primary_flag_prefix = "--";

    format_config _format_cfg{};
    handler_type _handler;

    // --- parsing cfg & state ---

    name_resolution _name_res = name_resolution::unresolved;
    arg_ptr_vec_t _positional_args;
    arg_ptr_vec_t _optional_args;
    arg_group_ptr_vec_t _argument_groups;
    argument_group& _gr_positional_args;
    argument_group& _gr_optional_args;
    arg_parser_ptr_vec_t _subparsers;
    argument_parser* _last_resolved = nullptr;

    // --- cfg flags ---

    bool _verbose : 1 = false;

    // --- parsing state flags ---

    bool _invoked : 1 = false; // Indicates whether the parser has been invoked to parse arguments
    bool _finalized : 1 = false; // Indicates whether the parsing process has been finalized.

    // --- constants ---

    static constexpr char _assign_char = '=';
    static constexpr std::uint8_t _primary_flag_prefix_length = 2u;
    static constexpr std::uint8_t _secondary_flag_prefix_length = 1u;
};

// --- argument_group method implementations ---

inline bool argument_group::is_used(std::string_view arg_base_name) const noexcept {
    return this->_parser->is_used(this->_format_arg_name(arg_base_name));
}

inline std::size_t argument_group::count(std::string_view arg_base_name) const noexcept {
    return this->_parser->count(this->_format_arg_name(arg_base_name));
}

inline bool argument_group::has_value(std::string_view arg_base_name) const noexcept {
    return this->_parser->has_value(this->_format_arg_name(arg_base_name));
}

template <traits::c_argument_value_type T>
inline traits::argument_result_type<T> argument_group::value(std::string_view arg_base_name) const {
    return this->_parser->value<T>(this->_format_arg_name(arg_base_name));
}

template <traits::c_argument_value_type T, std::convertible_to<T> U>
inline T argument_group::value_or(std::string_view arg_base_name, U&& fallback_value) const {
    return this->_parser->value_or<T>(
        this->_format_arg_name(arg_base_name), std::forward<U>(fallback_value)
    );
}

template <traits::c_argument_value_type T>
inline const std::vector<T>& argument_group::values(std::string_view arg_base_name) const {
    return this->_parser->values<T>(this->_format_arg_name(arg_base_name));
}

namespace detail {

inline void add_default_argument(
    const default_argument arg_discriminator, argument_parser& arg_parser
) noexcept {
    switch (arg_discriminator) {
    case default_argument::p_input:
        arg_parser.add_positional_argument("input")
            .actions(action::check_file_exists())
            .help("Input file path");
        break;

    case default_argument::p_output:
        arg_parser.add_positional_argument("output").help("Output file path");
        break;

    case default_argument::o_help:
        arg_parser.add_optional_argument<none_type>("help", "h")
            .actions<action::on_flag>(action::print_help(arg_parser, EXIT_SUCCESS))
            .help("Display the help message");
        break;

    case default_argument::o_version:
        arg_parser.add_optional_argument<none_type>("version", "v")
            .actions<action::on_flag>([&arg_parser]() {
                arg_parser.print_version();
                std::exit(EXIT_SUCCESS);
            })
            .help("Display program's version info");
        break;

    case default_argument::o_input:
        arg_parser.add_optional_argument("input", "i")
            .nargs(1ull)
            .actions(action::check_file_exists())
            .help("Input file path");
        break;

    case default_argument::o_output:
        arg_parser.add_optional_argument("output", "o").nargs(1ull).help("Output file path");
        break;

    case default_argument::o_multi_input:
        arg_parser.add_optional_argument("input", "i")
            .nargs(argon::nargs::at_least(1ull))
            .actions(action::check_file_exists())
            .help("Input files paths");
        break;

    case default_argument::o_multi_output:
        arg_parser.add_optional_argument("output", "o")
            .nargs(argon::nargs::at_least(1ull))
            .help("Output files paths");
        break;
    }
}

} // namespace detail
} // namespace argon
