

# Struct argon::invalid\_configuration



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**invalid\_configuration**](structargon_1_1invalid__configuration.md)



_Exception type used for invalid configuration of an argument parser or its arguments._ 

* `#include <argon/exceptions.hpp>`



Inherits the following classes: [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**invalid\_configuration**](#function-invalid_configuration) (const std::string & message) <br> |


## Public Functions inherited from argon::argument_parser_exception

See [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)

| Type | Name |
| ---: | :--- |
|   | [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md#function-argument_parser_exception) (const std::string & message) <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**invalid\_configuration**](structargon_1_1invalid__configuration.md) | [**invalid\_argument\_name**](#function-invalid_argument_name) (const std::string\_view arg\_name, const std::string\_view reason) noexcept<br> |
|  [**invalid\_configuration**](structargon_1_1invalid__configuration.md) | [**argument\_name\_used**](#function-argument_name_used) (const [**argument\_name**](classargon_1_1argument__name.md) & arg\_name) noexcept<br> |




















































## Public Functions Documentation




### function invalid\_configuration 

```cpp
inline explicit argon::invalid_configuration::invalid_configuration (
    const std::string & message
) 
```




<hr>
## Public Static Functions Documentation




### function invalid\_argument\_name 

```cpp
static inline invalid_configuration argon::invalid_configuration::invalid_argument_name (
    const std::string_view arg_name,
    const std::string_view reason
) noexcept
```




<hr>



### function argument\_name\_used 

```cpp
static inline invalid_configuration argon::invalid_configuration::argument_name_used (
    const argument_name & arg_name
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/exceptions.hpp`

