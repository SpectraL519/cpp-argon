

# Class argon::argument

**template &lt;[**argument\_type**](group__argon-core.md#enum-argument_type) ArgT, traits::c\_argument\_value\_type T&gt;**



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**argument**](classargon_1_1argument.md)



_Represents a command-line argument, either positional or optional._ [More...](#detailed-description)

* `#include <argon/argument.hpp>`



Inherits the following classes: [argon::typed\_argument\_base](classargon_1_1typed__argument__base.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef T | [**value\_type**](#typedef-value_type)  <br>_The argument's value type alias._  |
| typedef nargs::count\_type | [**count\_type**](#typedef-count_type)  <br>_The argument's count type alias._  |


















## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  constexpr [**argument\_type**](group__argon-core.md#enum-argument_type) | [**type**](#variable-type)  = `ArgT`<br>_The argument's type discriminator._  |










































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**argument**](#function-argument-13) () = delete<br> |
|   | [**argument**](#function-argument-23) ([**argument\_name**](classargon_1_1argument__name.md) name) <br>_Positional argument constructor._  |
|   | [**argument**](#function-argument-33) ([**argument\_name**](classargon_1_1argument__name.md) name) <br>_Optional argument constructor._  |
| virtual bool | [**is\_positional**](#function-is_positional) () noexcept override const<br>_Checks if the argument is positional._  |
| virtual bool | [**is\_optional**](#function-is_optional) () noexcept override const<br>_Checks if the argument is optional._  |
| virtual const [**argon::argument\_name**](classargon_1_1argument__name.md) & | [**name**](#function-name) () noexcept override const<br> |
| virtual const std::string & | [**help**](#function-help-12) () noexcept override const<br> |
| virtual bool | [**is\_hidden**](#function-is_hidden) () noexcept override const<br> |
| virtual bool | [**is\_required**](#function-is_required) () noexcept override const<br> |
| virtual bool | [**suppresses\_arg\_checks**](#function-suppresses_arg_checks) () noexcept override const<br> |
| virtual bool | [**suppresses\_group\_checks**](#function-suppresses_group_checks) () noexcept override const<br> |
| virtual bool | [**is\_greedy**](#function-is_greedy) () noexcept override const<br> |
|  [**argument**](classargon_1_1argument.md) & | [**help**](#function-help-22) (std::string\_view help\_msg) noexcept<br>_Set the help message for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**hidden**](#function-hidden) (const bool h=true) noexcept<br>_Set the_ `hidden` _attribute for the argument._ |
|  [**argument**](classargon_1_1argument.md) & | [**required**](#function-required) (const bool value=true) <br>_Set the_ `required` _attribute of the argument._ |
|  [**argument**](classargon_1_1argument.md) & | [**suppress\_arg\_checks**](#function-suppress_arg_checks) (const bool value=true) <br>_Enable/disable suppressing argument checks for other arguments._  |
|  [**argument**](classargon_1_1argument.md) & | [**suppress\_group\_checks**](#function-suppress_group_checks) (const bool value=true) <br>_Enable/disable suppressing argument group checks._  |
|  [**argument**](classargon_1_1argument.md) & | [**greedy**](#function-greedy) (const bool value=true) noexcept<br>_Set the_ `greedy` _attribute of the argument._ |
|  [**argument**](classargon_1_1argument.md) & | [**nargs**](#function-nargs-13) (const [**nargs::range**](classargon_1_1nargs_1_1range.md) & range) noexcept<br>_Set the nargs range for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**nargs**](#function-nargs-23) (const [**count\_type**](classargon_1_1argument.md#typedef-count_type) n) noexcept<br>_Set the nargs range for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**nargs**](#function-nargs-33) (const [**count\_type**](classargon_1_1argument.md#typedef-count_type) lower, const [**count\_type**](classargon_1_1argument.md#typedef-count_type) upper) noexcept<br>_Set the nargs range for the optional argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**actions**](#function-actions-12) (Fs &&... value\_actions) noexcept<br>_Set multiple_ _value_ _actions for the argument._ |
|  [**argument**](classargon_1_1argument.md) & | [**actions**](#function-actions-22) (Fs &&... state\_actions) <br>_Set multiple_ _on-flag_ _actions for the argument._ |
|  [**argument**](classargon_1_1argument.md) & | [**negative**](#function-negative) (std::string\_view prefix, Actions &&... state\_actions) <br>_Set the negative prefix and associated state actions for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**choices**](#function-choices-13) (const CR & choices) noexcept<br>_Add the choices for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**choices**](#function-choices-23) (std::initializer\_list&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; choices) noexcept<br>_Add the choices for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**choices**](#function-choices-33) (const std::convertible\_to&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; auto &... choices) noexcept<br>_Add the choices for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**default\_values**](#function-default_values-13) (const CR & values) noexcept<br>_Add default values for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**default\_values**](#function-default_values-23) (std::initializer\_list&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; values) noexcept<br>_Add default values for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**default\_values**](#function-default_values-33) (const std::convertible\_to&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; auto &... values) noexcept<br>_Add default values for the argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**implicit\_values**](#function-implicit_values-13) (const CR & values) noexcept<br>_Add implicit values for the optional argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**implicit\_values**](#function-implicit_values-23) (std::initializer\_list&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; values) noexcept<br>_Add implicit values for the optional argument._  |
|  [**argument**](classargon_1_1argument.md) & | [**implicit\_values**](#function-implicit_values-33) (const std::convertible\_to&lt; [**value\_type**](classargon_1_1argument.md#typedef-value_type) &gt; auto &... values) noexcept<br>_Add a implicit values for the optional argument._  |
| virtual bool | [**is\_used**](#function-is_used) () noexcept override const<br> |
| virtual std::size\_t | [**count**](#function-count) () noexcept override const<br> |
| virtual bool | [**has\_value**](#function-has_value) () noexcept override const<br> |
| virtual bool | [**has\_parsed\_values**](#function-has_parsed_values) () noexcept override const<br> |
| virtual bool | [**has\_predefined\_values**](#function-has_predefined_values) () noexcept override const<br> |
| virtual [**traits::argument\_result\_type**](namespaceargon_1_1traits.md#typedef-argument_result_type)&lt; T &gt; | [**value**](#function-value) () override const<br> |
|  [**value\_type**](classargon_1_1argument.md#typedef-value_type) | [**value\_or**](#function-value_or) (U && fallback\_value) const<br>_Get the value of the argument, if it has any, or a fallback value, if not._  |
| virtual const std::vector&lt; T &gt; & | [**values**](#function-values) () override const<br> |


## Public Functions inherited from argon::typed_argument_base

See [argon::typed\_argument\_base](classargon_1_1typed__argument__base.md)

| Type | Name |
| ---: | :--- |
| virtual [**traits::argument\_result\_type**](namespaceargon_1_1traits.md#typedef-argument_result_type)&lt; T &gt; | [**value**](classargon_1_1typed__argument__base.md#function-value) () const = 0<br> |
| virtual const std::vector&lt; T &gt; & | [**values**](classargon_1_1typed__argument__base.md#function-values) () const = 0<br> |


## Public Functions inherited from argon::argument_base

See [argon::argument\_base](classargon_1_1argument__base.md)

| Type | Name |
| ---: | :--- |
| virtual  | [**~argument\_base**](classargon_1_1argument__base.md#function-argument_base) () = default<br> |
| virtual bool | [**is\_positional**](classargon_1_1argument__base.md#function-is_positional) () noexcept const = 0<br> |
| virtual bool | [**is\_optional**](classargon_1_1argument__base.md#function-is_optional) () noexcept const = 0<br> |
| virtual const [**argument\_name**](classargon_1_1argument__name.md) & | [**name**](classargon_1_1argument__base.md#function-name) () noexcept const = 0<br> |
| virtual const std::string & | [**help**](classargon_1_1argument__base.md#function-help) () noexcept const = 0<br> |
| virtual bool | [**is\_hidden**](classargon_1_1argument__base.md#function-is_hidden) () noexcept const = 0<br> |
| virtual bool | [**is\_required**](classargon_1_1argument__base.md#function-is_required) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_arg\_checks**](classargon_1_1argument__base.md#function-suppresses_arg_checks) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_group\_checks**](classargon_1_1argument__base.md#function-suppresses_group_checks) () noexcept const = 0<br> |
| virtual bool | [**is\_greedy**](classargon_1_1argument__base.md#function-is_greedy) () noexcept const = 0<br> |
| virtual bool | [**is\_used**](classargon_1_1argument__base.md#function-is_used) () noexcept const = 0<br> |
| virtual std::size\_t | [**count**](classargon_1_1argument__base.md#function-count) () noexcept const = 0<br> |
| virtual bool | [**has\_value**](classargon_1_1argument__base.md#function-has_value) () noexcept const = 0<br> |
| virtual bool | [**has\_parsed\_values**](classargon_1_1argument__base.md#function-has_parsed_values) () noexcept const = 0<br> |
| virtual bool | [**has\_predefined\_values**](classargon_1_1argument__base.md#function-has_predefined_values) () noexcept const = 0<br> |








































































## Protected Functions inherited from argon::argument_base

See [argon::argument\_base](classargon_1_1argument__base.md)

| Type | Name |
| ---: | :--- |
| virtual void | [**reset**](classargon_1_1argument__base.md#function-reset) () noexcept = 0<br>_Reset the argument's state, clearing parsed values and resetting counters._  |
| virtual detail::help\_builder | [**help\_builder**](classargon_1_1argument__base.md#function-help_builder) (const bool verbose) noexcept const = 0<br> |
| virtual bool | [**mark\_used**](classargon_1_1argument__base.md#function-mark_used) () = 0<br>_Mark the argument as used._  |
| virtual bool | [**mark\_negative\_used**](classargon_1_1argument__base.md#function-mark_negative_used) () = 0<br>_Mark the argument's negative flag as used._  |
| virtual bool | [**set\_value**](classargon_1_1argument__base.md#function-set_value) (const std::string & value) = 0<br>_Set the value for the argument._  |
| virtual std::weak\_ordering | [**nvalues\_ordering**](classargon_1_1argument__base.md#function-nvalues_ordering) () noexcept const = 0<br> |








## Detailed Description


This class defines the behaviour of command-line arguments - both positional and optional, depending on the given type discriminator.




**Note:**

This class is not intended to be constructed directly, but rather throught the 




**Note:**

- `add_positional_argument` 




**Note:**

- `add_optional_argument` 




**Note:**

- `add_flag` 




**Note:**

methods of [**argon::argument\_parser**](classargon_1_1argument__parser.md). 




**Attention:**

Some member functions are conditionally enabled/disabled depending on the argument type and value type.


Example usage: 
```cpp
argon::argument_parser parser;
parser.add_positional_argument("input", "i")
      .help("An input file path");
parser.add_optional_argument("output", "o")
      .default_values("out.txt")
      .help("An output file path");
```





**Template parameters:**


* `ArgT` The argument type, either argon::argument\_type::positional or argon::argument\_type::optional. 
* `T` The value type accepted by the argument (defaults to std::string). 




    
## Public Types Documentation




### typedef value\_type 

_The argument's value type alias._ 
```cpp
using argon::argument< ArgT, T >::value_type =  T;
```




<hr>



### typedef count\_type 

_The argument's count type alias._ 
```cpp
using argon::argument< ArgT, T >::count_type =  nargs::count_type;
```




<hr>
## Public Static Attributes Documentation




### variable type 

_The argument's type discriminator._ 
```cpp
constexpr argument_type argon::argument< ArgT, T >::type = ArgT;
```




<hr>
## Public Functions Documentation




### function argument [1/3]

```cpp
argon::argument::argument () = delete
```




<hr>



### function argument [2/3]

_Positional argument constructor._ 
```cpp
inline argon::argument::argument (
    argument_name name
) 
```





**Parameters:**


* `name` The name of the positional argument. 



**Note:**

The constructor is enabled only if `type` is `argument_type::positional`. 





        

<hr>



### function argument [3/3]

_Optional argument constructor._ 
```cpp
inline argon::argument::argument (
    argument_name name
) 
```





**Parameters:**


* `name` The name of the optional argument. 



**Note:**

The constructor is enabled only if `type` is `argument_type::optional`. 





        

<hr>



### function is\_positional 

_Checks if the argument is positional._ 
```cpp
inline virtual bool argon::argument::is_positional () noexcept override const
```





**Returns:**

`true` if the argument's `type` is `argument_type::positional`, `false` otherwise. 





        
Implements [*argon::argument\_base::is\_positional*](classargon_1_1argument__base.md#function-is_positional)


<hr>



### function is\_optional 

_Checks if the argument is optional._ 
```cpp
inline virtual bool argon::argument::is_optional () noexcept override const
```





**Returns:**

`true` if the argument's `type` is `argument_type::optional`, `false` otherwise. 





        
Implements [*argon::argument\_base::is\_optional*](classargon_1_1argument__base.md#function-is_optional)


<hr>



### function name 

```cpp
inline virtual const argon::argument_name & argon::argument::name () noexcept override const
```





**Returns:**

Reference the name of the positional argument. 





        
Implements [*argon::argument\_base::name*](classargon_1_1argument__base.md#function-name)


<hr>



### function help [1/2]

```cpp
inline virtual const std::string & argon::argument::help () noexcept override const
```





**Returns:**

The help message for the argument. 





        
Implements [*argon::argument\_base::help*](classargon_1_1argument__base.md#function-help)


<hr>



### function is\_hidden 

```cpp
inline virtual bool argon::argument::is_hidden () noexcept override const
```





**Returns:**

`true` if the argument is hidden, `false` otherwise 





        
Implements [*argon::argument\_base::is\_hidden*](classargon_1_1argument__base.md#function-is_hidden)


<hr>



### function is\_required 

```cpp
inline virtual bool argon::argument::is_required () noexcept override const
```





**Returns:**

`true` if the argument is required, `false` otherwise 





        
Implements [*argon::argument\_base::is\_required*](classargon_1_1argument__base.md#function-is_required)


<hr>



### function suppresses\_arg\_checks 

```cpp
inline virtual bool argon::argument::suppresses_arg_checks () noexcept override const
```





**Returns:**

`true` if argument checks suppressing is enabled for the argument, `false` otherwise. 





        
Implements [*argon::argument\_base::suppresses\_arg\_checks*](classargon_1_1argument__base.md#function-suppresses_arg_checks)


<hr>



### function suppresses\_group\_checks 

```cpp
inline virtual bool argon::argument::suppresses_group_checks () noexcept override const
```





**Returns:**

`true` if argument group checks suppressing is enabled for the argument, `false` otherwise. 





        
Implements [*argon::argument\_base::suppresses\_group\_checks*](classargon_1_1argument__base.md#function-suppresses_group_checks)


<hr>



### function is\_greedy 

```cpp
inline virtual bool argon::argument::is_greedy () noexcept override const
```





**Returns:**

`true` if the argument is greedy, `false` otherwise. 





        
Implements [*argon::argument\_base::is\_greedy*](classargon_1_1argument__base.md#function-is_greedy)


<hr>



### function help [2/2]

_Set the help message for the argument._ 
```cpp
inline argument & argon::argument::help (
    std::string_view help_msg
) noexcept
```





**Parameters:**


* `help_msg` The help message to set. 



**Returns:**

Reference to the argument instance. 





        

<hr>



### function hidden 

_Set the_ `hidden` _attribute for the argument._
```cpp
inline argument & argon::argument::hidden (
    const bool h=true
) noexcept
```





**Parameters:**


* `h` The attribute value. 



**Returns:**

Reference to the argument instance. 





        

<hr>



### function required 

_Set the_ `required` _attribute of the argument._
```cpp
inline argument & argon::argument::required (
    const bool value=true
) 
```





**Parameters:**


* `value` The attribute value (default: `true`). 



**Returns:**

Reference to the argument instance. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument is configured to suppress argument/group checks. 




        

<hr>



### function suppress\_arg\_checks 

_Enable/disable suppressing argument checks for other arguments._ 
```cpp
inline argument & argon::argument::suppress_arg_checks (
    const bool value=true
) 
```





**Parameters:**


* `value` The attribute value (default: `true`). 



**Returns:**

Reference to the argument instance. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument is configured to be required. 




        

<hr>



### function suppress\_group\_checks 

_Enable/disable suppressing argument group checks._ 
```cpp
inline argument & argon::argument::suppress_group_checks (
    const bool value=true
) 
```





**Parameters:**


* `value` The attribute value (default: `true`). 



**Returns:**

Reference to the argument instance. 




**Exception:**


* [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) if the argument is configured to be required. 




        

<hr>



### function greedy 

_Set the_ `greedy` _attribute of the argument._
```cpp
inline argument & argon::argument::greedy (
    const bool value=true
) noexcept
```





**Parameters:**


* `value` The attribute value (default: `true`). 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function nargs [1/3]

_Set the nargs range for the argument._ 
```cpp
inline argument & argon::argument::nargs (
    const nargs::range & range
) noexcept
```





**Parameters:**


* `range` The attribute value. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function nargs [2/3]

_Set the nargs range for the argument._ 
```cpp
inline argument & argon::argument::nargs (
    const count_type n
) noexcept
```





**Parameters:**


* `n` The exact bound for the nargs range attribute. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function nargs [3/3]

_Set the nargs range for the optional argument._ 
```cpp
inline argument & argon::argument::nargs (
    const count_type lower,
    const count_type upper
) noexcept
```





**Parameters:**


* `lower` The lower bound for the nargs range attribute. 
* `upper` The upper bound for the nargs range attribute. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function actions [1/2]

_Set multiple_ _value_ _actions for the argument._
```cpp
template<traits::c_action_category AC, typename... Fs>
inline argument & argon::argument::actions (
    Fs &&... value_actions
) noexcept
```





**Template parameters:**


* `AC` The action category type (defaults to `argon::action::value`). 
* `Fs` The raw callable types. 



**Parameters:**


* `value_actions` A variadic list of callables to be executed sequentially after the argument's value is parsed. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function actions [2/2]

_Set multiple_ _on-flag_ _actions for the argument._
```cpp
template<traits::c_action_category AC, traits::c_state_action... Fs>
inline argument & argon::argument::actions (
    Fs &&... state_actions
) 
```





**Template parameters:**


* `AC` The action category type (must be explicitly set to `argon::action::on_flag`). 
* `Fs` The types of the state action callables or predefined action tags. 



**Parameters:**


* `state_actions` A variadic list of predefined tags (e.g., `action::discard_parsed`, `action::store`) or generic invocable callables. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only for optional arguments. 




**Note:**

On-flag actions are executed immediately after parsing the argument's flag, before parsing any subsequent values. 





        

<hr>



### function negative 

_Set the negative prefix and associated state actions for the argument._ 
```cpp
template<traits::c_state_action... Actions>
inline argument & argon::argument::negative (
    std::string_view prefix,
    Actions &&... state_actions
) 
```





**Template parameters:**


* `Actions` The types of the state action callables or predefined action tags. 



**Parameters:**


* `prefix` The negative prefix string (e.g., "no-", "disable-"). 
* `state_actions` A variadic list of predefined tags (like `action::discard_parsed`) or generic invocable callables executed when the negative flag is used. If left empty, sensible defaults are automatically applied. 



**Returns:**

Reference to the argument instance. 




**Note:**

If no actions are provided, the default behavior is storing the logical inverse of the positive flag for booleans (via `action::discard_parsed` and `action::store`), and clearing all values (via `action::discard_all`) for others. 




**Note:**

The method is enabled only for optional arguments. 





        

<hr>



### function choices [1/3]

_Add the choices for the argument._ 
```cpp
template<traits::c_range_of< value_type , traits::type_validator::convertible > CR>
inline argument & argon::argument::choices (
    const CR & choices
) noexcept
```





**Template parameters:**


* `CR` The choices range type. 



**Parameters:**


* `choices` The range of valid choices for the argument. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if: 




**Note:**

- `value_type` must not be `none_type` and must be equality comparable 




**Note:**

- `CR` must be a range such that its value type is convertible to the argument's `value_type` 





        

<hr>



### function choices [2/3]

_Add the choices for the argument._ 
```cpp
inline argument & argon::argument::choices (
    std::initializer_list< value_type > choices
) noexcept
```





**Parameters:**


* `choices` The list of valid choices for the argument. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type` and is equality comparable. 





        

<hr>



### function choices [3/3]

_Add the choices for the argument._ 
```cpp
inline argument & argon::argument::choices (
    const std::convertible_to< value_type > auto &... choices
) noexcept
```





**Template parameters:**


* `Args` The types of the choices. 



**Parameters:**


* `choices` The list of valid choices for the argument. 



**Returns:**

Reference to the argument instance. 




**Note:**

The method is enabled only if `value_type` is not `none_type` and is equality comparable. 





        

<hr>



### function default\_values [1/3]

_Add default values for the argument._ 
```cpp
template<traits::c_range_of< value_type , traits::type_validator::convertible > CR>
inline argument & argon::argument::default_values (
    const CR & values
) noexcept
```





**Parameters:**


* `values` The default values to add. 



**Returns:**

Reference to the argument instance. 




**Attention:**

Setting the default values resets the `required` attribute to `false`. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function default\_values [2/3]

_Add default values for the argument._ 
```cpp
inline argument & argon::argument::default_values (
    std::initializer_list< value_type > values
) noexcept
```





**Parameters:**


* `values` The default values to add. 



**Returns:**

Reference to the argument instance. 




**Attention:**

Setting the default values resets the `required` attribute to `false`. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function default\_values [3/3]

_Add default values for the argument._ 
```cpp
inline argument & argon::argument::default_values (
    const std::convertible_to< value_type > auto &... values
) noexcept
```





**Parameters:**


* `values` The default values to add. 



**Returns:**

Reference to the argument instance. 




**Attention:**

Setting the default values resets the `required` attribute to `false`. 




**Note:**

The method is enabled only if `value_type` is not `none_type`. 





        

<hr>



### function implicit\_values [1/3]

_Add implicit values for the optional argument._ 
```cpp
template<traits::c_range_of< value_type , traits::type_validator::convertible > CR>
inline argument & argon::argument::implicit_values (
    const CR & values
) noexcept
```





**Template parameters:**


* `CR` The choices range type. 



**Parameters:**


* `values` The range of implicit values to set. 



**Returns:**

Reference to the optional argument instance. 




**Note:**

The method is enabled only for optional arguments and if `value_type` is not `none_type`. 





        

<hr>



### function implicit\_values [2/3]

_Add implicit values for the optional argument._ 
```cpp
inline argument & argon::argument::implicit_values (
    std::initializer_list< value_type > values
) noexcept
```





**Parameters:**


* `values` The initializer list of implicit values to set. 



**Returns:**

Reference to the optional argument instance. 




**Note:**

The method is enabled only for optional arguments and if `value_type` is not `none_type`. 





        

<hr>



### function implicit\_values [3/3]

_Add a implicit values for the optional argument._ 
```cpp
inline argument & argon::argument::implicit_values (
    const std::convertible_to< value_type > auto &... values
) noexcept
```





**Parameters:**


* `values` The implicit values to set. 



**Returns:**

Reference to the optional argument instance. 




**Note:**

The method is enabled only for optional arguments and if `value_type` is not `none_type`. 





        

<hr>



### function is\_used 

```cpp
inline virtual bool argon::argument::is_used () noexcept override const
```





**Returns:**

`true` if the argument is used, `false` otherwise. 





        
Implements [*argon::argument\_base::is\_used*](classargon_1_1argument__base.md#function-is_used)


<hr>



### function count 

```cpp
inline virtual std::size_t argon::argument::count () noexcept override const
```





**Returns:**

The number of times the argument has been used. 




**Note:**

- For positional arguments, the count is either `0` (not used) or `1` (used). 




**Note:**

- For optional arguments, the count reflects the number of times the argument's flag has been used. 





        
Implements [*argon::argument\_base::count*](classargon_1_1argument__base.md#function-count)


<hr>



### function has\_value 

```cpp
inline virtual bool argon::argument::has_value () noexcept override const
```





**Returns:**

`true` if the argument has a value, `false` otherwise. 




**Note:**

An argument is considered to have a value if it has parsed values or predefined values (default/implicit). 





        
Implements [*argon::argument\_base::has\_value*](classargon_1_1argument__base.md#function-has_value)


<hr>



### function has\_parsed\_values 

```cpp
inline virtual bool argon::argument::has_parsed_values () noexcept override const
```





**Returns:**

`true` if parsed values are available for the argument, `false` otherwise. 





        
Implements [*argon::argument\_base::has\_parsed\_values*](classargon_1_1argument__base.md#function-has_parsed_values)


<hr>



### function has\_predefined\_values 

```cpp
inline virtual bool argon::argument::has_predefined_values () noexcept override const
```





**Returns:**

`true` if the argument has predefined values, `false` otherwise. 





        
Implements [*argon::argument\_base::has\_predefined\_values*](classargon_1_1argument__base.md#function-has_predefined_values)


<hr>



### function value 

```cpp
inline virtual traits::argument_result_type < T > argon::argument::value () override const
```





**Returns:**

Reference to the stored value of the argument. 




**Note:**

If multiple values are available, the first one is returned. 




**Exception:**


* `std::logic_error` if no values are available. 




        
Implements [*argon::typed\_argument\_base::value*](classargon_1_1typed__argument__base.md#function-value)


<hr>



### function value\_or 

_Get the value of the argument, if it has any, or a fallback value, if not._ 
```cpp
template<std::convertible_to< value_type > U>
inline value_type argon::argument::value_or (
    U && fallback_value
) const
```





**Template parameters:**


* `U` The fallback value type. 



**Parameters:**


* `fallback_value` The fallback value. 



**Returns:**

The value of the argument. 





        

<hr>



### function values 

```cpp
inline virtual const std::vector< T > & argon::argument::values () override const
```





**Returns:**

Reference to the vector of parsed values for the argument. 





        
Implements [*argon::typed\_argument\_base::values*](classargon_1_1typed__argument__base.md#function-values)


<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument.hpp`

