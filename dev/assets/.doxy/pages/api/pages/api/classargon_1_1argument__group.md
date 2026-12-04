

# Class argon::argument\_group



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**argument\_group**](classargon_1_1argument__group.md)



_Represents a group of arguments._ [More...](#detailed-description)

* `#include <argon/argument_group.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**argument\_group**](#function-argument_group-12) () = delete<br> |
|  const std::string & | [**name**](#function-name) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**description**](#function-description-12) (std::string\_view description) noexcept<br>_Set the description for the argument group._  |
|  const std::string & | [**description**](#function-description-22) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**hidden**](#function-hidden) (const bool h=true) noexcept<br>_Set the_ `hidden` _attribute of the group._ |
|  bool | [**is\_hidden**](#function-is_hidden) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**required**](#function-required) (const bool r=true) noexcept<br>_Set the_ `required` _attribute of the group._ |
|  bool | [**is\_required**](#function-is_required) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**mutually\_exclusive**](#function-mutually_exclusive) (const bool me=true) noexcept<br>_Set the_ `mutually_exclusive` _attribute of the group._ |
|  bool | [**is\_mutually\_exclusive**](#function-is_mutually_exclusive) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**with\_prefix**](#function-with_prefix) (std::string\_view prefix) noexcept<br>_Set the_ `prefix` _attribute of the group._ |
|  const std::string & | [**prefix**](#function-prefix) () noexcept const<br> |
|  [**argument\_group**](classargon_1_1argument__group.md) & | [**with\_suffix**](#function-with_suffix) (std::string\_view suffix) noexcept<br>_Set the_ `suffix` _attribute of the group._ |
|  const std::string & | [**suffix**](#function-suffix) () noexcept const<br> |
|  bool | [**is\_used**](#function-is_used) (std::string\_view arg\_base\_name) noexcept const<br>_Check if a specific argument in the group was used in the command-line._  |
|  std::size\_t | [**count**](#function-count) (std::string\_view arg\_base\_name) noexcept const<br>_Get the usage count of the given argument in the group._  |
|  bool | [**has\_value**](#function-has_value) (std::string\_view arg\_base\_name) noexcept const<br>_Check if the given argument in the group has a value._  |
|  [**traits::argument\_result\_type**](namespaceargon_1_1traits.md#typedef-argument_result_type)&lt; T &gt; | [**value**](#function-value) (std::string\_view arg\_base\_name) const<br>_Get the value of the given argument in the group._  |
|  T | [**value\_or**](#function-value_or) (std::string\_view arg\_base\_name, U && fallback\_value) const<br>_Get the value of the given argument in the group, if it has any, or a fallback value if not._  |
|  const std::vector&lt; T &gt; & | [**values**](#function-values) (std::string\_view arg\_base\_name) const<br>_Get all values of the given argument in the group._  |




























## Detailed Description


Groups allow arguments to be organized under a dedicated section in the parser's help message.


A group can be marked as:
* required: **at least one** argument from the group must be used in the command-line
* mutually exclusive: **at most one** argument from the group can be used in the command-line






**Note:**

- This class is not intended to be constructed directly, but rather through the `add_group` method of [**argon::argument\_parser**](classargon_1_1argument__parser.md). 




**Note:**

- User defined groups may contain only optional arguments (and flags).


Example usage: 
```cpp
argon::argument_parser parser("myprog");
auto& out_opts = parser.add_group("Output Options").mutually_exclusive();

group.add_optional_argument(out_opts, "output", "o")
     .nargs(1)
     .help("Print output to the given file");

group.add_optional_argument<argon::none_type>(out_opts, "print", "p")
     .help("Print output to the console");
```
 Here `out_opts` is a mutually exclusive group, so using both arguments at the same time would cause an error. 


    
## Public Functions Documentation




### function argument\_group [1/2]

```cpp
argon::argument_group::argument_group () = delete
```




<hr>



### function name 

```cpp
inline const std::string & argon::argument_group::name () noexcept const
```





**Returns:**

The name of the argument group. 





        

<hr>



### function description [1/2]

_Set the description for the argument group._ 
```cpp
inline argument_group & argon::argument_group::description (
    std::string_view description
) noexcept
```





**Parameters:**


* `description` The description to set. 



**Returns:**

Reference to the argument group instance. 





        

<hr>



### function description [2/2]

```cpp
inline const std::string & argon::argument_group::description () noexcept const
```





**Returns:**

The description of the argument group. 





        

<hr>



### function hidden 

_Set the_ `hidden` _attribute of the group._
```cpp
inline argument_group & argon::argument_group::hidden (
    const bool h=true
) noexcept
```




* If set to true, the group will be hidden from the help output.
* Groups are NOT hidden by default.






**Parameters:**


* `h` The value to set for the attribute (default: true). 



**Returns:**

Reference to the group instance. 





        

<hr>



### function is\_hidden 

```cpp
inline bool argon::argument_group::is_hidden () noexcept const
```





**Returns:**

`true` if the group is hidden from the help output, `false` otherwise. 





        

<hr>



### function required 

_Set the_ `required` _attribute of the group._
```cpp
inline argument_group & argon::argument_group::required (
    const bool r=true
) noexcept
```




* If set to true, the parser will require at least one argument from the group to be used in the command-line.
* If no arguments from the group are used, an exception will be thrown.
* Argument groups are NOT required by default.






**Parameters:**


* `r` The value to set for the attribute (default: true). 



**Returns:**

Reference to the group instance. 





        

<hr>



### function is\_required 

```cpp
inline bool argon::argument_group::is_required () noexcept const
```





**Returns:**

`true` if the group is required, `false` otherwise. 





        

<hr>



### function mutually\_exclusive 

_Set the_ `mutually_exclusive` _attribute of the group._
```cpp
inline argument_group & argon::argument_group::mutually_exclusive (
    const bool me=true
) noexcept
```




* If set to true, the parser will allow at most one argument from the group to be used in the command-line.
* If more than one argument from the group is used, an exception will be thrown.
* Argument groups are NOT mutually exclusive by default.






**Parameters:**


* `me` The value to set for the attribute (default: true). 



**Returns:**

Reference to the group instance. 





        

<hr>



### function is\_mutually\_exclusive 

```cpp
inline bool argon::argument_group::is_mutually_exclusive () noexcept const
```





**Returns:**

`true` if the group is mutually exclusive, `false` otherwise. 





        

<hr>



### function with\_prefix 

_Set the_ `prefix` _attribute of the group._
```cpp
inline argument_group & argon::argument_group::with_prefix (
    std::string_view prefix
) noexcept
```



If set, each argument added to the group will have the given value prepended to its name.




**Parameters:**


* `prefix` The value to set for the attribute. 



**Returns:**

Reference to the group instance. 





        

<hr>



### function prefix 

```cpp
inline const std::string & argon::argument_group::prefix () noexcept const
```





**Returns:**

The common prefix applied to arguments in this group. 





        

<hr>



### function with\_suffix 

_Set the_ `suffix` _attribute of the group._
```cpp
inline argument_group & argon::argument_group::with_suffix (
    std::string_view suffix
) noexcept
```



If set, each argument added to the group will have the given value appended to its name.




**Parameters:**


* `suffix` The value to set for the attribute. 



**Returns:**

Reference to the group instance. 





        

<hr>



### function suffix 

```cpp
inline const std::string & argon::argument_group::suffix () noexcept const
```





**Returns:**

The common suffix applied to arguments in this group. 





        

<hr>



### function is\_used 

_Check if a specific argument in the group was used in the command-line._ 
```cpp
inline bool argon::argument_group::is_used (
    std::string_view arg_base_name
) noexcept const
```





**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 



**Returns:**

`true` if the argument was used on the command line, `false` otherwise. 





        

<hr>



### function count 

_Get the usage count of the given argument in the group._ 
```cpp
inline std::size_t argon::argument_group::count (
    std::string_view arg_base_name
) noexcept const
```





**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 



**Returns:**

The number of times the argument has been used. 





        

<hr>



### function has\_value 

_Check if the given argument in the group has a value._ 
```cpp
inline bool argon::argument_group::has_value (
    std::string_view arg_base_name
) noexcept const
```





**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 



**Returns:**

`true` if the argument has a value, `false` otherwise. 





        

<hr>



### function value 

_Get the value of the given argument in the group._ 
```cpp
template<traits::c_argument_value_type T>
inline traits::argument_result_type < T > argon::argument_group::value (
    std::string_view arg_base_name
) const
```





**Template parameters:**


* `T` Type of the argument value. 



**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 



**Returns:**

The value of the argument. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if the argument cannot be found. 
* [**argon::type\_error**](structargon_1_1type__error.md) if the requested type does not match the argument's type. 




        

<hr>



### function value\_or 

_Get the value of the given argument in the group, if it has any, or a fallback value if not._ 
```cpp
template<traits::c_argument_value_type T, std::convertible_to< T > U>
inline T argon::argument_group::value_or (
    std::string_view arg_base_name,
    U && fallback_value
) const
```





**Template parameters:**


* `T` Type of the argument value. 
* `U` The fallback value type. 



**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 
* `fallback_value` The fallback value to return if the argument has no values. 



**Returns:**

The value of the argument, or the fallback value. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if the argument cannot be found. 
* [**argon::type\_error**](structargon_1_1type__error.md) if the requested type does not match the argument's type. 




        

<hr>



### function values 

_Get all values of the given argument in the group._ 
```cpp
template<traits::c_argument_value_type T>
inline const std::vector< T > & argon::argument_group::values (
    std::string_view arg_base_name
) const
```





**Template parameters:**


* `T` Type of the argument values. 



**Parameters:**


* `arg_base_name` The base name of the argument (without the group's prefix or suffix). 



**Returns:**

The values of the argument as a vector. 




**Exception:**


* [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) if the argument cannot be found. 
* [**argon::type\_error**](structargon_1_1type__error.md) if the requested type does not match the argument's type. 




        

<hr>## Friends Documentation





### friend argument\_parser 

```cpp
class argon::argument_group::argument_parser (
    argument_parser
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_group.hpp`

