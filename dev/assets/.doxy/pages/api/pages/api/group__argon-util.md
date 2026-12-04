

# Group argon-util



[**Modules**](modules.md) **>** [**argon-util**](group__argon-util.md)



_General-purpose string, type-inspection, and helper utilities._ [More...](#detailed-description)
















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**argon::action::util::apply\_visitor**](structargon_1_1action_1_1util_1_1apply__visitor.md) &lt;T&gt;<br>_A visitor structure used to apply_ _value_ _actions._ |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef typename action::on\_flag::type | [**state\_callable\_type**](#typedef-state_callable_type)  <br>_State action callable type alias._  |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  std::string | [**as\_string**](#function-as_string) (T && value) noexcept<br>_Converts a value to_ `std::string` _._ |
|  constexpr std::string\_view | [**demangled\_type\_name**](#function-demangled_type_name) () <br>_Retrieves the demangled name of a type_ `T` _._ |
|  std::string | [**join**](#function-join) (R && range, const std::string\_view delimiter=", ") <br>_Joins elements of a range into a single string with a delimiter._  |
|  std::vector&lt; std::string &gt; | [**wrap\_text**](#function-wrap_text) (const std::string\_view text, const std::size\_t max\_width) <br>_Wraps a block of text into multiple lines based on a maximum line width._  |




























## Detailed Description


Provides lightweight, reusable helpers for string conversion, compile-time type diagnostics, and internal dispatch support across the library. 


    
## Public Types Documentation




### typedef state\_callable\_type 

_State action callable type alias._ 
```cpp
using argon::action::util::state_callable_type = typedef typename action::on_flag::type;
```




<hr>
## Public Functions Documentation




### function as\_string 

_Converts a value to_ `std::string` _._
```cpp
template<traits::c_writable T>
std::string as_string (
    T && value
) noexcept
```





**Template parameters:**


* `T` The value type (must satisfy the [c\_writable](../argon_concepts/#argon-traits-c-writable) concept). 



**Parameters:**


* `value` The value to convert. 




        

<hr>



### function demangled\_type\_name 

_Retrieves the demangled name of a type_ `T` _._
```cpp
template<typename T>
constexpr std::string_view demangled_type_name () 
```





**Template parameters:**


* `T` The type to retrieve the name for. 



**Returns:**

A string view representing the demangled name of type `T`. 




**Note:**

- The function uses compiler-specific macros to extract the type name. 




**Note:**

- Supported compilers: GCC, Clang, MSVC. 





        

<hr>



### function join 

_Joins elements of a range into a single string with a delimiter._ 
```cpp
template<std::ranges::range R>
std::string join (
    R && range,
    const std::string_view delimiter=", "
) 
```





**Template parameters:**


* `R` The type of the value range. The value type of R must satisfy the [c\_writable](../argon_concepts/#argon-traits-c-writable) concept. 



**Parameters:**


* `range` The input range to join. 
* `delimiter` The separator string to insert between elements. 



**Returns:**

A single string with all elements joined by the delimiter. 




**Note:**

This function applies the `std::boolalpha` to the string stream used within it. 





        

<hr>



### function wrap\_text 

_Wraps a block of text into multiple lines based on a maximum line width._ 
```cpp
inline std::vector< std::string > wrap_text (
    const std::string_view text,
    const std::size_t max_width
) 
```



This function processes the text line by line, preserving any existing manual line breaks (`\n`). If a line exceeds the specified `max_width`, it is wrapped at word boundaries. If `max_width` is 0, automatic text wrapping is disabled.




**Parameters:**


* `text` The input text to be wrapped. 
* `max_width` The maximum number of characters allowed per line (0 disables wrapping). 



**Returns:**

A vector of strings, where each element represents a single line of the wrapped text. 





        

<hr>

------------------------------


