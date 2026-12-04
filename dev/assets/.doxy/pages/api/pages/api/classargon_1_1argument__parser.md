

# Class argon::argument\_parser



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**argument\_parser**](classargon_1_1argument__parser.md)



_The main argument parser class._ [More...](#detailed-description)

* `#include <argon/argument_parser.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**argument\_parser**](#function-argument_parser-15) (const [**argument\_parser**](classargon_1_1argument__parser.md) &) = delete<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**operator=**](#function-operator) (const [**argument\_parser**](classargon_1_1argument__parser.md) &) = delete<br> |
|   | [**argument\_parser**](#function-argument_parser-25) ([**argument\_parser**](classargon_1_1argument__parser.md) &&) = delete<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**operator=**](#function-operator_1) ([**argument\_parser**](classargon_1_1argument__parser.md) &&) = delete<br> |
|   | [**argument\_parser**](#function-argument_parser-35) (const std::string\_view name) <br>_Constructs a parser with the given name._  |
|   | [**argument\_parser**](#function-argument_parser-45) ([**dynamic\_name\_t**](structargon_1_1dynamic__name__t.md)) <br>_Constructs a parser with the name dynamically deduced from argv[0]._  |
|   | [**~argument\_parser**](#function-argument_parser) () = default<br> |
|  std::string\_view | [**name**](#function-name) () noexcept const<br>_Returns the parser's name._  |
|  std::string\_view | [**full\_name**](#function-full_name) () noexcept const<br>_Returns the parser's full name._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**version**](#function-version-12) (std::string\_view version) <br>_Set the program version._  |
|  const std::string & | [**version**](#function-version-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**description**](#function-description-12) (std::string\_view description) noexcept<br>_Set the program description._  |
|  const std::string & | [**description**](#function-description-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**verbose**](#function-verbose) (const bool v=true) noexcept<br>_Set the verbosity mode._  |
|  bool | [**is\_verbose**](#function-is_verbose) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**unknown\_arguments\_policy**](#function-unknown_arguments_policy-12) (const [**unknown\_policy**](group__argon-core.md#enum-unknown_policy) policy) noexcept<br>_Set the unknown argument flags handling policy._  |
|  [**unknown\_policy**](group__argon-core.md#enum-unknown_policy) | [**unknown\_arguments\_policy**](#function-unknown_arguments_policy-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**flag\_char**](#function-flag_char-12) (const char chr) <br>_Set the flag character._  |
|  char | [**flag\_char**](#function-flag_char-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**formatting**](#function-formatting-12) (const [**format\_config**](structargon_1_1format__config.md) & cfg) noexcept<br>_Set the formatting configuration for the help output._  |
|  const [**format\_config**](structargon_1_1format__config.md) & | [**formatting**](#function-formatting-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**handler**](#function-handler-12) (std::function&lt; void([**argument\_parser**](classargon_1_1argument__parser.md) &)&gt; fn) noexcept<br>_Set a handler callback to be invoked automatically after parsing finishes for this parser._  |
|  const std::function&lt; void([**argument\_parser**](classargon_1_1argument__parser.md) &)&gt; & | [**handler**](#function-handler-22) () noexcept const<br> |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**default\_arguments**](#function-default_arguments-13) (const ArgvRange & arg\_discriminators) noexcept<br>_Add default arguments to the argument parser._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**default\_arguments**](#function-default_arguments-23) (const std::initializer\_list&lt; [**default\_argument**](group__argon-core.md#enum-default_argument) &gt; & arg\_discriminators) noexcept<br>_Add default arguments to the argument parser._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**default\_arguments**](#function-default_arguments-33) (const std::same\_as&lt; [**default\_argument**](group__argon-core.md#enum-default_argument) &gt; auto... arg\_discriminators) noexcept<br>_Add default arguments to the argument parser._  |
|  [**positional\_argument**](namespaceargon.md#typedef-positional_argument)&lt; T &gt; & | [**add\_positional\_argument**](#function-add_positional_argument-12) (const std::string\_view base\_name) <br>_Adds a positional argument to the parser's configuration._  |
|  [**positional\_argument**](namespaceargon.md#typedef-positional_argument)&lt; T &gt; & | [**add\_positional\_argument**](#function-add_positional_argument-22) ([**argument\_group**](classargon_1_1argument__group.md) & group, const std::string\_view base\_name) <br>_Adds a positional argument to the parser's configuration and binds it to the given group._  |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; T &gt; & | [**add\_optional\_argument**](#function-add_optional_argument-14) (const std::string\_view base\_name, const [**argument\_name\_discriminator**](group__argon-core.md#enum-argument_name_discriminator) name\_discr=n\_primary) <br>_Adds an optional argument to the parser's configuration._  |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; T &gt; & | [**add\_optional\_argument**](#function-add_optional_argument-24) (const std::string\_view base\_primary\_name, const std::string\_view base\_secondary\_name) <br>_Adds an optional argument to the parser's configuration._  |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; T &gt; & | [**add\_optional\_argument**](#function-add_optional_argument-34) ([**argument\_group**](classargon_1_1argument__group.md) & group, const std::string\_view base\_name, const [**argument\_name\_discriminator**](group__argon-core.md#enum-argument_name_discriminator) name\_discr=n\_primary) <br>_Adds an optional argument to the parser's configuration and binds it to the given group._  |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; T &gt; & | [**add\_optional\_argument**](#function-add_optional_argument-44) ([**argument\_group**](classargon_1_1argument__group.md) & group, const std::string\_view base\_primary\_name, const std::string\_view base\_secondary\_name) <br>_Adds an optional argument to the parser's configuration and binds it to the given group._  |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; bool &gt; & | [**add\_flag**](#function-add_flag-14) (const std::string\_view base\_name, const [**argument\_name\_discriminator**](group__argon-core.md#enum-argument_name_discriminator) name\_discr=n\_primary) <br>_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration._ |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; bool &gt; & | [**add\_flag**](#function-add_flag-24) (const std::string\_view base\_primary\_name, const std::string\_view base\_secondary\_name) <br>_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration._ |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; bool &gt; & | [**add\_flag**](#function-add_flag-34) ([**argument\_group**](classargon_1_1argument__group.md) & group, const std::string\_view base\_name, const [**argument\_name\_discriminator**](group__argon-core.md#enum-argument_name_discriminator) name\_discr=n\_primary) <br>_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration and binds it to the given group._ |
|  [**optional\_argument**](namespaceargon.md#typedef-optional_argument)&lt; bool &gt; & | [**add\_flag**](#function-add_flag-44) ([**argument\_group**](classargon_1_1argument__group.md) & group, const std::string\_view base\_primary\_name, const std::string\_view base\_secondary\_name) <br>_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration and binds it to the given group._ |
|  const [**argument\_base**](classargon_1_1argument__base.md) & | [**argument**](#function-argument) (std::string\_view arg\_name) const<br>_Retrieves an argument's base configuration interface by its name._  |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**add\_group**](#function-add_group) (const std::string\_view name) noexcept<br>_Adds an argument group with the given name to the parser's configuration._  |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**group**](#function-group-12) (std::string\_view name) <br>_Retrieves an argument group by its name._  |
|  const [**argument\_group**](classargon_1_1argument__group.md) & | [**group**](#function-group-22) (std::string\_view name) const<br>_Retrieves an argument group by its name._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**add\_subparser**](#function-add_subparser) (const std::string\_view name) <br>_Adds an subparser with the given name to the parser's configuration._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**subparser**](#function-subparser-12) (std::string\_view name) <br>_Retrieves a subparser by its name._  |
|  const [**argument\_parser**](classargon_1_1argument__parser.md) & | [**subparser**](#function-subparser-22) (std::string\_view name) const<br>_Retrieves a subparser by its name._  |
|  void | [**parse\_args**](#function-parse_args-12) (int argc, char \* argv) <br>_Parses the command-line arguments._  |
|  void | [**parse\_args**](#function-parse_args-22) (const ArgvRange & argv\_rng) <br>_Parses the command-line arguments._  |
|  void | [**try\_parse\_args**](#function-try_parse_args-12) (int argc, char \* argv) <br>_Parses the command-line arguments and exits on error._  |
|  void | [**try\_parse\_args**](#function-try_parse_args-22) (const ArgvRange & argv\_rng) <br>_Parses the command-line arguments and exits on error._  |
|  std::vector&lt; std::string &gt; | [**parse\_known\_args**](#function-parse_known_args-12) (int argc, char \* argv) <br>_Parses the known command-line arguments._  |
|  std::vector&lt; std::string &gt; | [**parse\_known\_args**](#function-parse_known_args-22) (const ArgvRange & argv\_rng) <br>_Parses the known command-line arguments._  |
|  std::vector&lt; std::string &gt; | [**try\_parse\_known\_args**](#function-try_parse_known_args-12) (int argc, char \* argv) <br>_Parses the known command-line arguments and exits on error._  |
|  std::vector&lt; std::string &gt; | [**try\_parse\_known\_args**](#function-try_parse_known_args-22) (const ArgvRange & argv\_rng) <br>_Parses known the command-line arguments and exits on error._  |
|  bool | [**invoked**](#function-invoked) () noexcept const<br>_Check whether this parser was invoked._  |
|  bool | [**finalized**](#function-finalized) () noexcept const<br>_Check whether the parser has finalized parsing its own arguments._  |
|  [**argument\_parser**](classargon_1_1argument__parser.md) & | [**resolved\_parser**](#function-resolved_parser) () noexcept<br>_Returns the_ _deepest invoked parser_ _._ |
|  bool | [**is\_used**](#function-is_used) (std::string\_view arg\_name) const<br>_Check if a specific argument was used in the command-line._  |
|  bool | [**has\_value**](#function-has_value) (std::string\_view arg\_name) const<br>_Check if the given argument has a value._  |
|  std::size\_t | [**count**](#function-count) (std::string\_view arg\_name) const<br>_Get the given argument's usage count._  |
|  [**traits::argument\_result\_type**](namespaceargon_1_1traits.md#typedef-argument_result_type)&lt; T &gt; | [**value**](#function-value) (std::string\_view arg\_name) const<br>_Get the value of the given argument._  |
|  T | [**value\_or**](#function-value_or) (std::string\_view arg\_name, U && fallback\_value) const<br>_Get the value of the given argument, if it has any, or a fallback value, if not._  |
|  const std::vector&lt; T &gt; & | [**values**](#function-values) (std::string\_view arg\_name) const<br>_Get all values of the given argument._  |
|  void | [**reset**](#function-reset) () noexcept<br>_Reset the state of the parser._  |
|  void | [**print\_help**](#function-print_help) (const bool verbose, std::ostream & os=std::cout) noexcept const<br>_Prints the argument parser's help message to an output stream._  |
|  void | [**print\_version**](#function-print_version) (std::ostream & os=std::cout) noexcept const<br>_Prints the argument parser's version info to an output stream._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  constexpr char | [**assign\_char**](#function-assign_char) () noexcept<br> |


























## Detailed Description


This class provides methods to define positional and optional arguments, set parser options, and parse the command-line input.


### Basic Usage:




```cpp
#include <argon/argument_parser.hpp>

int main(int argc, char* argv[]) {
    // Create the argument parser instance
    argon::argument_parser parser("fcopy");
    parser.version("v0.1.0")
          .description("A simple file copy utility.")
          .default_arguments(
            argon::default_argument::o_help,
            argon::default_argument::o_input,
            argon::default_argument::o_output
          )
          .verbose()
          .unknown_arguments_policy(argon::unknown_policy::ignore)
          .try_parse_args(argc, argv);

    // Access parsed argument values
    const std::string& input_file = parser.value("input");
    const std::string& output_file = parser.value("output");

    // Application logic here
    std::cout << "Copying from " << input_file << " to " << output_file << std::endl;

    return 0;
}
```
 



    
## Public Functions Documentation




### function argument\_parser [1/5]

```cpp
argon::argument_parser::argument_parser (
    const argument_parser &
) = delete
```




<hr>



### function operator= 

```cpp
argument_parser & argon::argument_parser::operator= (
    const argument_parser &
) = delete
```




<hr>



### function argument\_parser [2/5]

```cpp
argon::argument_parser::argument_parser (
    argument_parser &&
) = delete
```




<hr>



### function operator= 

```cpp
argument_parser & argon::argument_parser::operator= (
    argument_parser &&
) = delete
```




<hr>



### function argument\_parser [3/5]

_Constructs a parser with the given name._ 
```cpp
inline explicit argon::argument_parser::argument_parser (
    const std::string_view name
) 
```




<hr>



### function argument\_parser [4/5]

_Constructs a parser with the name dynamically deduced from argv[0]._ 
```cpp
inline explicit argon::argument_parser::argument_parser (
    dynamic_name_t
) 
```





**Parameters:**


* `tag` The [**argon::dynamic\_name**](group__argon-core.md#variable-dynamic_name) tag. 




        

<hr>



### function ~argument\_parser 

```cpp
argon::argument_parser::~argument_parser () = default
```




<hr>



### function name 

_Returns the parser's name._ 
```cpp
inline std::string_view argon::argument_parser::name () noexcept const
```




<hr>



### function full\_name 

_Returns the parser's full name._ 
```cpp
inline std::string_view argon::argument_parser::full_name () noexcept const
```




* For top-level parsers, this is the same as the parser's name.
* For subparsers, the name is prefixed with its parent parser names:




Example:
* Top-level parser: `git`
* Subparser: `git submodule`
* Nested subparser : `git submodule init` 




        

<hr>



### function version [1/2]

_Set the program version._ 
```cpp
inline argument_parser & argon::argument_parser::version (
    std::string_view version
) 
```





**Parameters:**


* `version` The version of the program. 



**Returns:**

Reference to the argument parser. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the given version string contains whitespaces. 




        

<hr>



### function version [2/2]

```cpp
inline const std::string & argon::argument_parser::version () noexcept const
```





**Returns:**

The program version if set, empty string otherwise. 





        

<hr>



### function description [1/2]

_Set the program description._ 
```cpp
inline argument_parser & argon::argument_parser::description (
    std::string_view description
) noexcept
```





**Parameters:**


* `description` The description of the program. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function description [2/2]

```cpp
inline const std::string & argon::argument_parser::description () noexcept const
```





**Returns:**

The program description if set, empty string otherwise. 





        

<hr>



### function verbose 

_Set the verbosity mode._ 
```cpp
inline argument_parser & argon::argument_parser::verbose (
    const bool v=true
) noexcept
```





**Note:**

The default verbosity mode value is `false`. 




**Parameters:**


* `v` The verbosity mode value. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function is\_verbose 

```cpp
inline bool argon::argument_parser::is_verbose () noexcept const
```





**Returns:**

The configured verbosity mode flag. 





        

<hr>



### function unknown\_arguments\_policy [1/2]

_Set the unknown argument flags handling policy._ 
```cpp
inline argument_parser & argon::argument_parser::unknown_arguments_policy (
    const unknown_policy policy
) noexcept
```





**Parameters:**


* `policy` The unknown arguments policy value. 



**Returns:**

Reference to the argument parser. 




**Note:**

The default unknown arguments policy value is `argon::unknown_policy::fail`. 





        

<hr>



### function unknown\_arguments\_policy [2/2]

```cpp
inline unknown_policy argon::argument_parser::unknown_arguments_policy () noexcept const
```





**Returns:**

The configured unknown arguments policy. 





        

<hr>



### function flag\_char [1/2]

_Set the flag character._ 
```cpp
inline argument_parser & argon::argument_parser::flag_char (
    const char chr
) 
```





**Parameters:**


* `chr` The flag character. 



**Returns:**

Reference to the argument parser. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the flag character is not a printable ASCII character or if any arguments have already been added to the parser. 



**Note:**

The default flag character is -'`. 





        

<hr>



### function flag\_char [2/2]

```cpp
inline char argon::argument_parser::flag_char () noexcept const
```





**Returns:**

The configured flag character. 





        

<hr>



### function formatting [1/2]

_Set the formatting configuration for the help output._ 
```cpp
inline argument_parser & argon::argument_parser::formatting (
    const format_config & cfg
) noexcept
```





**Parameters:**


* `cfg` The formatting configuration object. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function formatting [2/2]

```cpp
inline const format_config & argon::argument_parser::formatting () noexcept const
```





**Returns:**

The configured help formatting options. 





        

<hr>



### function handler [1/2]

_Set a handler callback to be invoked automatically after parsing finishes for this parser._ 
```cpp
inline argument_parser & argon::argument_parser::handler (
    std::function< void( argument_parser &)> fn
) noexcept
```



When parsing completes, only the handler of the deepest invoked parser (i.e. `resolved_parser()`) is called, if defined. Passing `nullptr` or an empty `std::function` clears the handler.




**Parameters:**


* `fn` The handler callable with signature `void( argument_parser &)`. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function handler [2/2]

```cpp
inline const std::function< void( argument_parser &)> & argon::argument_parser::handler () noexcept const
```





**Returns:**

The configured post-parsing handler callback. 





        

<hr>



### function default\_arguments [1/3]

_Add default arguments to the argument parser._ 
```cpp
template<traits::c_range_of< default_argument > ArgvRange>
inline argument_parser & argon::argument_parser::default_arguments (
    const ArgvRange & arg_discriminators
) noexcept
```





**Template parameters:**


* `ArgvRange` Type of the positional argument discriminator range. 



**Parameters:**


* `arg_discriminators` A range of default positional argument discriminators. 



**Note:**

`arg_discriminators` must be a `std::ranges::range` with the `argon::default_argument` value type. 




**Returns:**

Reference to the argument parser. 





        

<hr>



### function default\_arguments [2/3]

_Add default arguments to the argument parser._ 
```cpp
inline argument_parser & argon::argument_parser::default_arguments (
    const std::initializer_list< default_argument > & arg_discriminators
) noexcept
```





**Parameters:**


* `arg_discriminators` A list of default positional argument discriminators. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function default\_arguments [3/3]

_Add default arguments to the argument parser._ 
```cpp
inline argument_parser & argon::argument_parser::default_arguments (
    const std::same_as< default_argument > auto... arg_discriminators
) noexcept
```





**Parameters:**


* `arg_discriminators` A list of default positional argument discriminators. 



**Returns:**

Reference to the argument parser. 





        

<hr>



### function add\_positional\_argument [1/2]

_Adds a positional argument to the parser's configuration._ 
```cpp
template<traits::c_argument_value_type T>
inline positional_argument < T > & argon::argument_parser::add_positional_argument (
    const std::string_view base_name
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `base_name` The base name of the argument. 



**Returns:**

Reference to the added positional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 




        

<hr>



### function add\_positional\_argument [2/2]

_Adds a positional argument to the parser's configuration and binds it to the given group._ 
```cpp
template<traits::c_argument_value_type T>
inline positional_argument < T > & argon::argument_parser::add_positional_argument (
    argument_group & group,
    const std::string_view base_name
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `base_name` The base name of the argument. 



**Returns:**

Reference to the added positional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 
* `std::logic_error` if the argument group doesn't belong to the parser. 




        

<hr>



### function add\_optional\_argument [1/4]

_Adds an optional argument to the parser's configuration._ 
```cpp
template<traits::c_argument_value_type T>
inline optional_argument < T > & argon::argument_parser::add_optional_argument (
    const std::string_view base_name,
    const argument_name_discriminator name_discr=n_primary
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `base_name` The base name of the argument. 
* `name_discr` The discriminator value specifying whether the given name should be treated as primary or secondary. 



**Returns:**

Reference to the added optional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 




        

<hr>



### function add\_optional\_argument [2/4]

_Adds an optional argument to the parser's configuration._ 
```cpp
template<traits::c_argument_value_type T>
inline optional_argument < T > & argon::argument_parser::add_optional_argument (
    const std::string_view base_primary_name,
    const std::string_view base_secondary_name
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `base_primary_name` The base primary name of the argument. 
* `base_secondary_name` The base secondary name of the argument. 



**Returns:**

Reference to the added optional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 




        

<hr>



### function add\_optional\_argument [3/4]

_Adds an optional argument to the parser's configuration and binds it to the given group._ 
```cpp
template<traits::c_argument_value_type T>
inline optional_argument < T > & argon::argument_parser::add_optional_argument (
    argument_group & group,
    const std::string_view base_name,
    const argument_name_discriminator name_discr=n_primary
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `group` The argument group to bind the new argument to. 
* `base_name` The base name of the argument. 
* `name_discr` The discriminator value specifying whether the given name should be treated as primary or secondary. 



**Returns:**

Reference to the added optional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 
* `std::logic_error` if the argument group doesn't belong to the parser. 




        

<hr>



### function add\_optional\_argument [4/4]

_Adds an optional argument to the parser's configuration and binds it to the given group._ 
```cpp
template<traits::c_argument_value_type T>
inline optional_argument < T > & argon::argument_parser::add_optional_argument (
    argument_group & group,
    const std::string_view base_primary_name,
    const std::string_view base_secondary_name
) 
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `group` The argument group to bind the new argument to. 
* `base_primary_name` The base primary name of the argument. 
* `base_secondary_name` The base secondary name of the argument. 



**Returns:**

Reference to the added optional argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 
* `std::logic_error` if the argument group doesn't belong to the parser. 




        

<hr>



### function add\_flag [1/4]

_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration._
```cpp
template<bool StoreImplicitly>
inline optional_argument < bool > & argon::argument_parser::add_flag (
    const std::string_view base_name,
    const argument_name_discriminator name_discr=n_primary
) 
```





**Template parameters:**


* `StoreImplicitly` A boolean value used as the `implicit_values` parameter of the argument. 



**Note:**

The argument's `default_values` attribute will be set to `not StoreImplicitly`. 




**Parameters:**


* `base_name` The primary base name of the flag. 
* `name_discr` The discriminator value specifying whether the given name should be treated as primary or secondary. 



**Returns:**

Reference to the added boolean flag argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 




        

<hr>



### function add\_flag [2/4]

_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration._
```cpp
template<bool StoreImplicitly>
inline optional_argument < bool > & argon::argument_parser::add_flag (
    const std::string_view base_primary_name,
    const std::string_view base_secondary_name
) 
```





**Template parameters:**


* `StoreImplicitly` A boolean value used as the `implicit_values` parameter of the argument. 



**Note:**

The argument's `default_values` attribute will be set to `not StoreImplicitly`. 




**Parameters:**


* `base_primary_name` The base primary name of the flag. 
* `base_secondary_name` The base secondary name of the flag. 



**Returns:**

Reference to the added boolean flag argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 




        

<hr>



### function add\_flag [3/4]

_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration and binds it to the given group._
```cpp
template<bool StoreImplicitly>
inline optional_argument < bool > & argon::argument_parser::add_flag (
    argument_group & group,
    const std::string_view base_name,
    const argument_name_discriminator name_discr=n_primary
) 
```





**Template parameters:**


* `StoreImplicitly` A boolean value used as the `implicit_values` parameter of the argument. 



**Note:**

The argument's `default_values` attribute will be set to `not StoreImplicitly`. 




**Parameters:**


* `group` The argument group to bind the new argument to. 
* `base_name` The base name of the flag. 
* `name_discr` The discriminator value specifying whether the given name should be treated as primary or secondary. 



**Returns:**

Reference to the added boolean flag argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 
* `std::logic_error` if the argument group doesn't belong to the parser. 




        

<hr>



### function add\_flag [4/4]

_Adds a boolean flag argument (an optional argument with_ `value_type = bool` _) to the parser's configuration and binds it to the given group._
```cpp
template<bool StoreImplicitly>
inline optional_argument < bool > & argon::argument_parser::add_flag (
    argument_group & group,
    const std::string_view base_primary_name,
    const std::string_view base_secondary_name
) 
```





**Template parameters:**


* `StoreImplicitly` A boolean value used as the `implicit_values` parameter of the argument. 



**Note:**

The argument's `default_values` attribute will be set to `not StoreImplicitly`. 




**Parameters:**


* `group` The argument group to bind the new argument to. 
* `base_primary_name` The base primary name of the flag. 
* `base_secondary_name` The base secondary name of the flag. 



**Returns:**

Reference to the added boolean flag argument. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument name is already used or if the argument name pattern is invalid. 
* `std::logic_error` if the argument group doesn't belong to the parser. 




        

<hr>



### function argument 

_Retrieves an argument's base configuration interface by its name._ 
```cpp
inline const argument_base & argon::argument_parser::argument (
    std::string_view arg_name
) const
```





**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

Constant reference to the argument base. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if an argument with the given name cannot be found. 




        

<hr>



### function add\_group 

_Adds an argument group with the given name to the parser's configuration._ 
```cpp
inline argument_group & argon::argument_parser::add_group (
    const std::string_view name
) noexcept
```





**Parameters:**


* `name` Name of the group. 



**Returns:**

Reference to the added argument group. 





        

<hr>



### function group [1/2]

_Retrieves an argument group by its name._ 
```cpp
inline argument_group & argon::argument_parser::group (
    std::string_view name
) 
```





**Parameters:**


* `name` The name of the group. 



**Returns:**

Reference to the argument group. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if a group with the given name does not exist. 




        

<hr>



### function group [2/2]

_Retrieves an argument group by its name._ 
```cpp
inline const argument_group & argon::argument_parser::group (
    std::string_view name
) const
```





**Parameters:**


* `name` The name of the group. 



**Returns:**

Constant reference to the argument group. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if a group with the given name does not exist. 




        

<hr>



### function add\_subparser 

_Adds an subparser with the given name to the parser's configuration._ 
```cpp
inline argument_parser & argon::argument_parser::add_subparser (
    const std::string_view name
) 
```





**Parameters:**


* `name` Name of the subparser. 



**Returns:**

Reference to the added subparser. 





        

<hr>



### function subparser [1/2]

_Retrieves a subparser by its name._ 
```cpp
inline argument_parser & argon::argument_parser::subparser (
    std::string_view name
) 
```





**Parameters:**


* `name` The name of the subparser. 



**Returns:**

Reference to the subparser. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if a subparser with the given name does not exist. 




        

<hr>



### function subparser [2/2]

_Retrieves a subparser by its name._ 
```cpp
inline const argument_parser & argon::argument_parser::subparser (
    std::string_view name
) const
```





**Parameters:**


* `name` The name of the subparser. 



**Returns:**

Constant reference to the subparser. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if a subparser with the given name does not exist. 




        

<hr>



### function parse\_args [1/2]

_Parses the command-line arguments._ 
```cpp
inline void argon::argument_parser::parse_args (
    int argc,
    char * argv
) 
```



Roughly equivalent to: 
```cpp
parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
```





**Parameters:**


* `argc` Number of command-line arguments. 
* `argv` Array of command-line argument values. 



**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the parser is not properly configured. 
* [**argon::parsing\_failure**](structargon_1_1parsing__failure.md) if the parsing fails due to invalid argument values or unknown arguments. 




        

<hr>



### function parse\_args [2/2]

_Parses the command-line arguments._ 
```cpp
template<traits::c_forward_range_of< std::string, traits::type_validator::convertible > ArgvRange>
inline void argon::argument_parser::parse_args (
    const ArgvRange & argv_rng
) 
```





**Template parameters:**


* `ArgvRange` The argument range type. 



**Parameters:**


* `argv_rng` A range of command-line argument values. 



**Note:**

`argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`. 




**Attention:**

This overload of the `parse_args` function assumes that the program name argument has already been discarded. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the parser is not properly configured. 
* [**argon::parsing\_failure**](structargon_1_1parsing__failure.md) if the parsing fails due to invalid argument values or unknown arguments. 
* `std::logic_error` if the program name has not been resolved before calling this function. 




        

<hr>



### function try\_parse\_args [1/2]

_Parses the command-line arguments and exits on error._ 
```cpp
inline void argon::argument_parser::try_parse_args (
    int argc,
    char * argv
) 
```



Roughly equivalent to: 
```cpp
try_parse_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
```





**Parameters:**


* `argc` Number of command-line arguments. 
* `argv` Array of command-line argument values. 




        

<hr>



### function try\_parse\_args [2/2]

_Parses the command-line arguments and exits on error._ 
```cpp
template<traits::c_forward_range_of< std::string, traits::type_validator::convertible > ArgvRange>
inline void argon::argument_parser::try_parse_args (
    const ArgvRange & argv_rng
) 
```



Calls `parse_args(argv_rng)` in a try-catch block. If an error is thrown, then its message and the parser are printed to `std::cerr` and the function exists with `EXIT_FAILURE` status.




**Template parameters:**


* `ArgvRange` The argument range type. 



**Parameters:**


* `argv_rng` A range of command-line argument values. 



**Note:**

`argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`. 




**Attention:**

This overload of the `try_parse_args` function assumes that the program name argument has already been discarded. 





        

<hr>



### function parse\_known\_args [1/2]

_Parses the known command-line arguments._ 
```cpp
inline std::vector< std::string > argon::argument_parser::parse_known_args (
    int argc,
    char * argv
) 
```



Roughly equivalent to: 
```cpp
try_parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
```



An argument is considered "known" if it was defined using the parser's argument declaraion methods:
* `add_positional_argument`
* `add_optional_argument`
* `add_flag`






**Parameters:**


* `argc` Number of command-line arguments. 
* `argv` Array of command-line argument values. 



**Returns:**

A vector of unknown argument values. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the parser is not properly configured. 
* [**argon::parsing\_failure**](structargon_1_1parsing__failure.md) if the parsing fails due to invalid argument values. 




        

<hr>



### function parse\_known\_args [2/2]

_Parses the known command-line arguments._ 
```cpp
template<traits::c_forward_range_of< std::string, traits::type_validator::convertible > ArgvRange>
inline std::vector< std::string > argon::argument_parser::parse_known_args (
    const ArgvRange & argv_rng
) 
```




* An argument is considered "known" if it was defined using the parser's argument declaraion methods:
* `add_positional_argument`
* `add_optional_argument`
* `add_flag`






**Template parameters:**


* `ArgvRange` The argument range type. 



**Parameters:**


* `argv_rng` A range of command-line argument values. 



**Note:**

`argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`. 




**Attention:**

This overload of the `parse_known_args` function assumes that the program name argument already been discarded. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the parser is not properly configured. 
* [**argon::parsing\_failure**](structargon_1_1parsing__failure.md) if the parsing fails due to invalid argument values. 
* `std::logic_error` if the program name has not been resolved before calling this function. 




        

<hr>



### function try\_parse\_known\_args [1/2]

_Parses the known command-line arguments and exits on error._ 
```cpp
inline std::vector< std::string > argon::argument_parser::try_parse_known_args (
    int argc,
    char * argv
) 
```



Roughly equivalent to: 
```cpp
try_parse_known_args(std::span(argv + 1, static_cast<std::size_t>(argc - 1)))
```





**Parameters:**


* `argc` Number of command-line arguments. 
* `argv` Array of command-line argument values. 



**Returns:**

A vector of unknown argument values. 





        

<hr>



### function try\_parse\_known\_args [2/2]

_Parses known the command-line arguments and exits on error._ 
```cpp
template<traits::c_forward_range_of< std::string, traits::type_validator::convertible > ArgvRange>
inline std::vector< std::string > argon::argument_parser::try_parse_known_args (
    const ArgvRange & argv_rng
) 
```



Calls `parse_known_args(argv_rng)` in a try-catch block. If an error is thrown, then its message and the parser are printed to `std::cerr` and the function exists with `EXIT_FAILURE` status. Otherwise the result of `parse_known_args(argv_rng)` is returned.




**Template parameters:**


* `ArgvRange` The argument range type. 



**Parameters:**


* `argv_rng` A range of command-line argument values. 



**Note:**

`argv_rng` must be a `std::ranges::forward_range` with a value type convertible to `std::string`. 




**Returns:**

A vector of unknown argument values. 




**Attention:**

This overload of the `try_parse_known_args` function assumes that the program name argument has already been discarded. 





        

<hr>



### function invoked 

_Check whether this parser was invoked._ 
```cpp
inline bool argon::argument_parser::invoked () noexcept const
```





**Returns:**

`true` if the parser was selected when parsing the command-line arguments, `false` otherwise. 




**Note:**

A parser is _invoked_ as soon as the parser is selected during parsing, even if parsing is later delegated to one of its subparsers. 





        

<hr>



### function finalized 

_Check whether the parser has finalized parsing its own arguments._ 
```cpp
inline bool argon::argument_parser::finalized () noexcept const
```





**Returns:**

`true` if parsing was completed for the parser, `false` otherwise. 





        

<hr>



### function resolved\_parser 

_Returns the_ _deepest invoked parser_ _._
```cpp
inline argument_parser & argon::argument_parser::resolved_parser () noexcept
```





**Returns:**

Reference to the finalized parser that ultimately processed the arguments. 





        

<hr>



### function is\_used 

_Check if a specific argument was used in the command-line._ 
```cpp
inline bool argon::argument_parser::is_used (
    std::string_view arg_name
) const
```





**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

`true` if the argument was used on the command line, `false` otherwise. 





        

<hr>



### function has\_value 

_Check if the given argument has a value._ 
```cpp
inline bool argon::argument_parser::has_value (
    std::string_view arg_name
) const
```





**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

`true` if the argument has a value, `false` otherwise. 





        

<hr>



### function count 

_Get the given argument's usage count._ 
```cpp
inline std::size_t argon::argument_parser::count (
    std::string_view arg_name
) const
```





**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

The number of times the argument has been used. 





        

<hr>



### function value 

_Get the value of the given argument._ 
```cpp
template<traits::c_argument_value_type T>
inline traits::argument_result_type < T > argon::argument_parser::value (
    std::string_view arg_name
) const
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

The value of the argument. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) 




        

<hr>



### function value\_or 

_Get the value of the given argument, if it has any, or a fallback value, if not._ 
```cpp
template<traits::c_argument_value_type T, std::convertible_to< T > U>
inline T argon::argument_parser::value_or (
    std::string_view arg_name,
    U && fallback_value
) const
```





**Template parameters:**


* `T` Type of the argument value. 
* `U` The default value type. 



**Parameters:**


* `arg_name` The name of the argument. 
* `fallback_value` The fallback value. 



**Returns:**

The value of the argument. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) 




        

<hr>



### function values 

_Get all values of the given argument._ 
```cpp
template<traits::c_argument_value_type T>
inline const std::vector< T > & argon::argument_parser::values (
    std::string_view arg_name
) const
```





**Template parameters:**


* `T` Type of the argument values. 



**Parameters:**


* `arg_name` The name of the argument. 



**Returns:**

The values of the argument as a vector. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) 




        

<hr>



### function reset 

_Reset the state of the parser._ 
```cpp
inline void argon::argument_parser::reset () noexcept
```





**Note:**

This function resets the state of the parser and all its arguments and subparsers, but does not reset the parser's configuration. 





        

<hr>



### function print\_help 

_Prints the argument parser's help message to an output stream._ 
```cpp
inline void argon::argument_parser::print_help (
    const bool verbose,
    std::ostream & os=std::cout
) noexcept const
```





**Parameters:**


* `verbose` The verbosity mode value. 
* `os` The output stream. 




        

<hr>



### function print\_version 

_Prints the argument parser's version info to an output stream._ 
```cpp
inline void argon::argument_parser::print_version (
    std::ostream & os=std::cout
) noexcept const
```



If no version was specified for the parser, `(version unspecified)` will be printed.




**Parameters:**


* `os` The output stream. 




        

<hr>
## Public Static Functions Documentation




### function assign\_char 

```cpp
static inline constexpr char argon::argument_parser::assign_char () noexcept
```





**Returns:**

The universal assignment character used to assign values inline. 





        

<hr>## Friends Documentation





### friend operator&lt;&lt; 

_Prints the argument parser's details to an output stream._ 
```cpp
inline std::ostream & argon::argument_parser::operator<< (
    std::ostream & os,
    const argument_parser & parser
) noexcept
```



An `os << parser` operation is equivalent to a `parser.print_help(_verbose, os)` call, where `_verbose` is the inner verbosity mode, which can be set with the [**verbose**](classargon_1_1argument__parser.md#function-verbose) function.




**Parameters:**


* `os` The output stream. 
* `parser` The argument parser to print. 



**Returns:**

The modified output stream. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_parser.hpp`

