

# Group argon-actions



[**Modules**](modules.md) **>** [**argon-actions**](group__argon-actions.md)



_Action category tags, predefined state/value actions, and validation factories._ [More...](#detailed-description)
















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**argon::action::discard\_all\_t**](structargon_1_1action_1_1discard__all__t.md) <br>_Tag type used to discard an argument's parsed, default, and implicit values._  |
| struct | [**argon::action::discard\_parsed\_t**](structargon_1_1action_1_1discard__parsed__t.md) <br>_Tag type used to discard an argument's parsed values._  |
| struct | [**argon::action::on\_flag**](structargon_1_1action_1_1on__flag.md) <br>_Action category tag for_ _on-flag_ _state actions (executed when an optional flag is encountered)._ |
| struct | [**argon::action::store\_t**](structargon_1_1action_1_1store__t.md) &lt;V&gt;<br>_A type used to store/insert values for an argument by an argument action._  |
| struct | [**argon::action::value**](structargon_1_1action_1_1value.md) <br>_Action category tag for_ _value_ _actions (executed sequentially when parsing a value)._ |






## Public Attributes

| Type | Name |
| ---: | :--- |
|  constexpr action::discard\_all\_t | [**discard\_all**](#variable-discard_all)  = `{}`<br>_A predefined state action tag that discards all parsed, default, and implicit values._  |
|  constexpr action::discard\_parsed\_t | [**discard\_parsed**](#variable-discard_parsed)  = `{}`<br>_A predefined state action tag that discards the parsed values._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  auto | [**check\_file\_exists**](#function-check_file_exists) () noexcept<br>_Returns a value action callable which checks whether a file with the given path exists._  |
|  auto | [**geq**](#function-geq) (const T lower\_bound) noexcept<br>_Returns a value action callable which checks if a parsed value is greater than or equal to the given bound._  |
|  auto | [**gt**](#function-gt) (const T lower\_bound) noexcept<br>_Returns a value action callable which checks if a parsed value is greater than the given bound._  |
|  auto | [**leq**](#function-leq) (const T upper\_bound) noexcept<br>_Returns a value action callable which checks if a parsed value is less than or equal to the given bound._  |
|  auto | [**lt**](#function-lt) (const T upper\_bound) noexcept<br>_Returns a value action callable which checks if a parsed value is less than the given bound._  |
|  util::state\_callable\_type | [**print\_help**](#function-print_help) (const argument\_parser & parser, const std::optional&lt; int &gt; exit\_code=std::nullopt, std::ostream & os=std::cout) noexcept<br>_Returns an_ _on-flag_ _action which prints the argument parser's help message._ |
|  action::store\_t&lt; std::remove\_cvref\_t&lt; V &gt; &gt; | [**store**](#function-store) (V && val, Vs &&... vals) noexcept<br>_A factory function returning a state action tag that injects specific values._  |
|  and traits::c\_argument\_value\_type&lt; std::remove\_cvref\_t&lt; std::ranges::range\_value\_t&lt; R &gt; &gt; &gt; action::store\_t&lt; std::remove\_cvref\_t&lt; std::ranges::range\_value\_t&lt; R &gt; &gt; &gt; | [**store**](#function-store) (R && range) noexcept<br>_A factory function returning a state action tag that injects a range of values._  |
|  auto | [**within**](#function-within) (const T lower\_bound, const T upper\_bound) noexcept<br>_Returns a value action callable which checks if a parsed value falls within the specified interval._  |




























## Detailed Description


Actions allow users to attach custom behavior directly to arguments during parsing. This module defines the action category tags for per-value callbacks and flag-triggered state changes, alongside predefined specifiers and factories for common validation and control-flow tasks. 


    
## Public Attributes Documentation




### variable discard\_all 

_A predefined state action tag that discards all parsed, default, and implicit values._ 
```cpp
constexpr action::discard_all_t argon::action::discard_all = {};
```




<hr>



### variable discard\_parsed 

_A predefined state action tag that discards the parsed values._ 
```cpp
constexpr action::discard_parsed_t argon::action::discard_parsed = {};
```




<hr>
## Public Functions Documentation




### function check\_file\_exists 

_Returns a value action callable which checks whether a file with the given path exists._ 
```cpp
inline auto check_file_exists () noexcept
```




<hr>



### function geq 

_Returns a value action callable which checks if a parsed value is greater than or equal to the given bound._ 
```cpp
template<argon::traits::c_arithmetic T>
auto geq (
    const T lower_bound
) noexcept
```





**Template parameters:**


* `T` The _arithmetic_ value type. 



**Parameters:**


* `lower_bound` The inclusive lower bound to validate against. 




        

<hr>



### function gt 

_Returns a value action callable which checks if a parsed value is greater than the given bound._ 
```cpp
template<argon::traits::c_arithmetic T>
auto gt (
    const T lower_bound
) noexcept
```





**Template parameters:**


* `T` The _arithmetic_ value type. 



**Parameters:**


* `lower_bound` The exclusive lower bound to validate against. 




        

<hr>



### function leq 

_Returns a value action callable which checks if a parsed value is less than or equal to the given bound._ 
```cpp
template<argon::traits::c_arithmetic T>
auto leq (
    const T upper_bound
) noexcept
```





**Template parameters:**


* `T` The _arithmetic_ value type. 



**Parameters:**


* `upper_bound` The inclusive upper bound to validate against. 




        

<hr>



### function lt 

_Returns a value action callable which checks if a parsed value is less than the given bound._ 
```cpp
template<argon::traits::c_arithmetic T>
auto lt (
    const T upper_bound
) noexcept
```





**Template parameters:**


* `T` The _arithmetic_ value type. 



**Parameters:**


* `upper_bound` The exclusive upper bound to validate against. 




        

<hr>



### function print\_help 

_Returns an_ _on-flag_ _action which prints the argument parser's help message._
```cpp
inline util::state_callable_type print_help (
    const argument_parser & parser,
    const std::optional< int > exit_code=std::nullopt,
    std::ostream & os=std::cout
) noexcept
```





**Parameters:**


* `parser` Argument parser instance the help message of which will be printed. 
* `exit_code` The exit code with which `std::exit` will be called (if not `std::nullopt`). 
* `os` The output stream to which the help message will be printed. 




        

<hr>



### function store 

_A factory function returning a state action tag that injects specific values._ 
```cpp
template<typename V, typename... Vs>
inline action::store_t< std::remove_cvref_t< V > > store (
    V && val,
    Vs &&... vals
) noexcept
```





**Parameters:**


* `val` The primary value to store. 
* `vals` Additional variadic values to store. 




        

<hr>



### function store 

_A factory function returning a state action tag that injects a range of values._ 
```cpp
template<std::ranges::range R>
inline and traits::c_argument_value_type< std::remove_cvref_t< std::ranges::range_value_t< R > > > action::store_t< std::remove_cvref_t< std::ranges::range_value_t< R > > > store (
    R && range
) noexcept
```





**Parameters:**


* `range` A range of values to store. 




        

<hr>



### function within 

_Returns a value action callable which checks if a parsed value falls within the specified interval._ 
```cpp
template<traits::c_arithmetic T, bool LeftInclusive, bool RightInclusive>
auto within (
    const T lower_bound,
    const T upper_bound
) noexcept
```



The interval is defined by the given lower and upper bounds, with inclusivity controlled by the template parameters.




**Template parameters:**


* `T` The _arithmetic_ value type. 
* `LeftInclusive` Whether the lower bound is inclusive (`[`) or exclusive (`(`) - default: true. 
* `RightInclusive` Whether the upper bound is inclusive (`]`) or exclusive (`)`) - default: true. 



**Parameters:**


* `lower_bound` The lower bound of the interval. 
* `upper_bound` The upper bound of the interval. 




        

<hr>

------------------------------


