

# Class argon::argument\_name



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**argument\_name**](classargon_1_1argument__name.md)



_Class holding the argument's name._ 

* `#include <argon/argument_name.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| enum std::uint8\_t | [**match\_type**](#enum-match_type)  <br>_Specifies the type of argument name match._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  constexpr char | [**flag\_char\_sentinel**](#variable-flag_char_sentinel)  = `'\0'`<br>_Sentinel value for the flag character._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**argument\_name**](#function-argument_name-14) () = delete<br> |
|   | [**argument\_name**](#function-argument_name-24) (const [**argument\_name**](classargon_1_1argument__name.md) &) = default<br> |
|   | [**argument\_name**](#function-argument_name-34) ([**argument\_name**](classargon_1_1argument__name.md) &&) = default<br> |
|  [**argument\_name**](classargon_1_1argument__name.md) & | [**operator=**](#function-operator) (const [**argument\_name**](classargon_1_1argument__name.md) &) = default<br> |
|  [**argument\_name**](classargon_1_1argument__name.md) & | [**operator=**](#function-operator_1) ([**argument\_name**](classargon_1_1argument__name.md) &&) = default<br> |
|   | [**argument\_name**](#function-argument_name-44) (std::string primary, std::string secondary="", char flag\_char=[**flag\_char\_sentinel**](classargon_1_1argument__name.md#variable-flag_char_sentinel)) <br>_Primary and secondary name constructor._  |
|   | [**~argument\_name**](#function-argument_name) () = default<br>_Class destructor._  |
|  bool | [**operator==**](#function-operator_2) (const [**argument\_name**](classargon_1_1argument__name.md) & other) noexcept const<br>_Equality comparison operator._  |
|  bool | [**has\_primary**](#function-has_primary) () noexcept const<br>_Checks if the argument name instance has a primary name._  |
|  bool | [**has\_secondary**](#function-has_secondary) () noexcept const<br>_Checks if the argument name instance has a secondary name._  |
|  bool | [**has\_negative**](#function-has_negative) () noexcept const<br>_Checks if the argument name instance has a negative prefix._  |
|  const std::string & | [**primary**](#function-primary) () noexcept const<br> |
|  const std::string & | [**secondary**](#function-secondary) () noexcept const<br> |
|  const std::string & | [**negative\_prefix**](#function-negative_prefix-12) () noexcept const<br> |
|  char | [**flag\_char**](#function-flag_char) () noexcept const<br> |
|  [**argument\_name**](classargon_1_1argument__name.md) & | [**negative\_prefix**](#function-negative_prefix-22) (std::string\_view prefix) <br>_Sets the negative prefix for the argument name._  |
|  bool | [**match**](#function-match-12) (std::string\_view arg\_name, const [**match\_type**](classargon_1_1argument__name.md#enum-match_type) m\_type=m\_any) noexcept const<br>_Matches the given string to the_ [_**argument\_name**_](classargon_1_1argument__name.md) _instance._ |
|  bool | [**match**](#function-match-22) (const [**argument\_name**](classargon_1_1argument__name.md) & arg\_name) noexcept const<br>_Matches the given argument name to the_ [_**argument\_name**_](classargon_1_1argument__name.md) _instance._ |
|  std::string | [**str**](#function-str) () noexcept const<br>_Get a string representation of the_ [_**argument\_name**_](classargon_1_1argument__name.md) _._ |




























## Public Types Documentation




### enum match\_type 

_Specifies the type of argument name match._ 
```cpp
enum argon::argument_name::match_type {
    m_any,
    m_primary,
    m_secondary,
    m_negative
};
```




<hr>
## Public Static Attributes Documentation




### variable flag\_char\_sentinel 

_Sentinel value for the flag character._ 
```cpp
constexpr char argon::argument_name::flag_char_sentinel = '\0';
```




<hr>
## Public Functions Documentation




### function argument\_name [1/4]

```cpp
argon::argument_name::argument_name () = delete
```




<hr>



### function argument\_name [2/4]

```cpp
argon::argument_name::argument_name (
    const argument_name &
) = default
```




<hr>



### function argument\_name [3/4]

```cpp
argon::argument_name::argument_name (
    argument_name &&
) = default
```




<hr>



### function operator= 

```cpp
argument_name & argon::argument_name::operator= (
    const argument_name &
) = default
```




<hr>



### function operator= 

```cpp
argument_name & argon::argument_name::operator= (
    argument_name &&
) = default
```




<hr>



### function argument\_name [4/4]

_Primary and secondary name constructor._ 
```cpp
inline explicit argon::argument_name::argument_name (
    std::string primary,
    std::string secondary="",
    char flag_char=flag_char_sentinel
) 
```





**Parameters:**


* `primary` The primary name of the argument. 
* `secondary` The secondary (short) name of the argument. 
* `flag_char` The flag character (used for optional argument names). 




        

<hr>



### function ~argument\_name 

_Class destructor._ 
```cpp
argon::argument_name::~argument_name () = default
```




<hr>



### function operator== 

_Equality comparison operator._ 
```cpp
inline bool argon::argument_name::operator== (
    const argument_name & other
) noexcept const
```





**Parameters:**


* `other` The [**argument\_name**](classargon_1_1argument__name.md) instance to compare with. 



**Returns:**

Equality of argument names. 





        

<hr>



### function has\_primary 

_Checks if the argument name instance has a primary name._ 
```cpp
inline bool argon::argument_name::has_primary () noexcept const
```




<hr>



### function has\_secondary 

_Checks if the argument name instance has a secondary name._ 
```cpp
inline bool argon::argument_name::has_secondary () noexcept const
```




<hr>



### function has\_negative 

_Checks if the argument name instance has a negative prefix._ 
```cpp
inline bool argon::argument_name::has_negative () noexcept const
```




<hr>



### function primary 

```cpp
inline const std::string & argon::argument_name::primary () noexcept const
```





**Returns:**

The primary name of the argument. 





        

<hr>



### function secondary 

```cpp
inline const std::string & argon::argument_name::secondary () noexcept const
```





**Returns:**

The secondary (short) name of the argument. 





        

<hr>



### function negative\_prefix [1/2]

```cpp
inline const std::string & argon::argument_name::negative_prefix () noexcept const
```





**Returns:**

The negative prefix of the argument. 





        

<hr>



### function flag\_char 

```cpp
inline char argon::argument_name::flag_char () noexcept const
```





**Returns:**

The flag character (used for optional argument names). 





        

<hr>



### function negative\_prefix [2/2]

_Sets the negative prefix for the argument name._ 
```cpp
inline argument_name & argon::argument_name::negative_prefix (
    std::string_view prefix
) 
```





**Parameters:**


* `prefix` The negative prefix string. 



**Returns:**

Reference to the argument name instance. 




**Exception:**


* `std::logic_error` if the argument does not have a primary name. 




        

<hr>



### function match [1/2]

_Matches the given string to the_ [_**argument\_name**_](classargon_1_1argument__name.md) _instance._
```cpp
inline bool argon::argument_name::match (
    std::string_view arg_name,
    const match_type m_type=m_any
) noexcept const
```





**Parameters:**


* `arg_name` The name string to match. 
* `m_type` The match type used to find the argument. 



**Returns:**

`true` if the given name matches the primary/secondary/negative name (depending on the match type). 





        

<hr>



### function match [2/2]

_Matches the given argument name to the_ [_**argument\_name**_](classargon_1_1argument__name.md) _instance._
```cpp
inline bool argon::argument_name::match (
    const argument_name & arg_name
) noexcept const
```





**Parameters:**


* `arg_name` The [**argument\_name**](classargon_1_1argument__name.md) instance to match. 



**Returns:**

True if arg\_name's primary, secondary, or negative value matches the [**argument\_name**](classargon_1_1argument__name.md) instance. 





        

<hr>



### function str 

_Get a string representation of the_ [_**argument\_name**_](classargon_1_1argument__name.md) _._
```cpp
inline std::string argon::argument_name::str () noexcept const
```




<hr>## Friends Documentation





### friend operator&lt;&lt; 

_Stream insertion operator for argument names._ 
```cpp
inline std::ostream & argon::argument_name::operator<< (
    std::ostream & os,
    const argument_name & arg_name
) noexcept
```





**Parameters:**


* `os` The output stream. 
* `arg_name` The argument name to be inserted into the stream. 



**Returns:**

The modified output stream. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_name.hpp`

