

# Struct argon::lookup\_failure



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**lookup\_failure**](structargon_1_1lookup__failure.md)



_Exception type used for element lookup errors._ 

* `#include <argon/exceptions.hpp>`



Inherits the following classes: [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**lookup\_failure**](#function-lookup_failure) (const std::string & message) <br> |


## Public Functions inherited from argon::argument_parser_exception

See [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)

| Type | Name |
| ---: | :--- |
|   | [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md#function-argument_parser_exception) (const std::string & message) <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**lookup\_failure**](structargon_1_1lookup__failure.md) | [**argument\_not\_found**](#function-argument_not_found) (const std::string\_view & arg\_name) noexcept<br> |




















































## Public Functions Documentation




### function lookup\_failure 

```cpp
inline explicit argon::lookup_failure::lookup_failure (
    const std::string & message
) 
```




<hr>
## Public Static Functions Documentation




### function argument\_not\_found 

```cpp
static inline lookup_failure argon::lookup_failure::argument_not_found (
    const std::string_view & arg_name
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/exceptions.hpp`

