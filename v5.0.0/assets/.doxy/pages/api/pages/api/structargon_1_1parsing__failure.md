

# Struct argon::parsing\_failure



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**parsing\_failure**](structargon_1_1parsing__failure.md)



_Exception type used for errors encountered during the argument parsing operation._ 

* `#include <argon/exceptions.hpp>`



Inherits the following classes: [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**parsing\_failure**](#function-parsing_failure) (const std::string & message) <br> |


## Public Functions inherited from argon::argument_parser_exception

See [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)

| Type | Name |
| ---: | :--- |
|   | [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md#function-argument_parser_exception) (const std::string & message) <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**parsing\_failure**](structargon_1_1parsing__failure.md) | [**unknown\_argument**](#function-unknown_argument) (const std::string\_view arg\_name) noexcept<br> |
|  [**parsing\_failure**](structargon_1_1parsing__failure.md) | [**invalid\_nvalues**](#function-invalid_nvalues) (const [**argument\_name**](classargon_1_1argument__name.md) & arg\_name, const std::weak\_ordering ordering) noexcept<br> |




















































## Public Functions Documentation




### function parsing\_failure 

```cpp
inline explicit argon::parsing_failure::parsing_failure (
    const std::string & message
) 
```




<hr>
## Public Static Functions Documentation




### function unknown\_argument 

```cpp
static inline parsing_failure argon::parsing_failure::unknown_argument (
    const std::string_view arg_name
) noexcept
```




<hr>



### function invalid\_nvalues 

```cpp
static inline parsing_failure argon::parsing_failure::invalid_nvalues (
    const argument_name & arg_name,
    const std::weak_ordering ordering
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/exceptions.hpp`

