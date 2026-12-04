

# Struct argon::type\_error



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**type\_error**](structargon_1_1type__error.md)



_Exception type used for type-related errors._ 

* `#include <argon/exceptions.hpp>`



Inherits the following classes: [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**type\_error**](#function-type_error) (const std::string & message) <br> |


## Public Functions inherited from argon::argument_parser_exception

See [argon::argument\_parser\_exception](structargon_1_1argument__parser__exception.md)

| Type | Name |
| ---: | :--- |
|   | [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md#function-argument_parser_exception) (const std::string & message) <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**type\_error**](structargon_1_1type__error.md) | [**invalid\_value\_type**](#function-invalid_value_type-12) (const [**argument\_name**](classargon_1_1argument__name.md) & arg\_name, const std::type\_info & value\_type) noexcept<br> |
|  [**type\_error**](structargon_1_1type__error.md) | [**invalid\_value\_type**](#function-invalid_value_type-22) (const [**argument\_name**](classargon_1_1argument__name.md) & arg\_name) noexcept<br> |




















































## Public Functions Documentation




### function type\_error 

```cpp
inline explicit argon::type_error::type_error (
    const std::string & message
) 
```




<hr>
## Public Static Functions Documentation




### function invalid\_value\_type [1/2]

```cpp
static inline type_error argon::type_error::invalid_value_type (
    const argument_name & arg_name,
    const std::type_info & value_type
) noexcept
```




<hr>



### function invalid\_value\_type [2/2]

```cpp
template<typename InvalidType>
static inline type_error argon::type_error::invalid_value_type (
    const argument_name & arg_name
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/exceptions.hpp`

