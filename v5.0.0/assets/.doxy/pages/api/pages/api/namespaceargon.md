

# Namespace argon



[**Namespace List**](namespaces.md) **>** [**argon**](namespaceargon.md)


















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**action**](namespaceargon_1_1action.md) <br> |
| namespace | [**nargs**](namespaceargon_1_1nargs.md) <br> |
| namespace | [**traits**](namespaceargon_1_1traits.md) <br> |
| namespace | [**util**](namespaceargon_1_1util.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**argument**](classargon_1_1argument.md) &lt;ArgT, T&gt;<br>_Represents a command-line argument, either positional or optional._  |
| class | [**argument\_base**](classargon_1_1argument__base.md) <br>_Argument class interface._  |
| class | [**argument\_group**](classargon_1_1argument__group.md) <br>_Represents a group of arguments._  |
| class | [**argument\_name**](classargon_1_1argument__name.md) <br>_Class holding the argument's name._  |
| class | [**argument\_parser**](classargon_1_1argument__parser.md) <br>_The main argument parser class._  |
| struct | [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md) <br>_Base type for the argument parser functionality errors/exceptions._  |
| struct | [**dynamic\_name\_t**](structargon_1_1dynamic__name__t.md) <br>_Tag type used to enable dynamic program name deduction._  |
| struct | [**format\_config**](structargon_1_1format__config.md) <br>_Configuration options for formatting the parser's help output._  |
| struct | [**invalid\_configuration**](structargon_1_1invalid__configuration.md) <br>_Exception type used for invalid configuration of an argument parser or its arguments._  |
| struct | [**lookup\_failure**](structargon_1_1lookup__failure.md) <br>_Exception type used for element lookup errors._  |
| struct | [**none\_type**](structargon_1_1none__type.md) <br>_A type representing the absence of a value. This type is used for arguments that should not store any values or as a fallback type for conditionally defined types._  |
| struct | [**parsing\_failure**](structargon_1_1parsing__failure.md) <br>_Exception type used for errors encountered during the argument parsing operation._  |
| struct | [**rgb\_color**](structargon_1_1rgb__color.md) <br>_Represents a 24-bit RGB color for terminal styling._  |
| struct | [**text\_style**](structargon_1_1text__style.md) <br>_Styling options for text elements in the parser's help output._  |
| struct | [**type\_error**](structargon_1_1type__error.md) <br>_Exception type used for type-related errors._  |
| class | [**typed\_argument\_base**](classargon_1_1typed__argument__base.md) &lt;T&gt;<br>_Strongly-typed intermediate argument interface._  |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**argument**](classargon_1_1argument.md)&lt; argument\_type::optional, T &gt; | [**optional\_argument**](#typedef-optional_argument)  <br>_Optional argument alias._  |
| typedef [**argument**](classargon_1_1argument.md)&lt; argument\_type::positional, T &gt; | [**positional\_argument**](#typedef-positional_argument)  <br>_Positional argument alias._  |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator) (std::ostream & os, const [**argument\_parser**](classargon_1_1argument__parser.md) & parser) noexcept<br> |




























## Public Types Documentation




### typedef optional\_argument 

_Optional argument alias._ 
```cpp
template<traits::c_argument_value_type T>
using argon::optional_argument = typedef argument<argument_type::optional, T>;
```





**Template parameters:**


* `T` The value type accepted by the argument (defaults to std::string). 



**See also:** [**argon::argument**](classargon_1_1argument.md) 



        

<hr>



### typedef positional\_argument 

_Positional argument alias._ 
```cpp
template<traits::c_argument_value_type T>
using argon::positional_argument = typedef argument<argument_type::positional, T>;
```





**Template parameters:**


* `T` The value type accepted by the argument (defaults to std::string). 



**See also:** [**argon::argument**](classargon_1_1argument.md) 



        

<hr>
## Public Functions Documentation




### function operator&lt;&lt; 

```cpp
std::ostream & argon::operator<< (
    std::ostream & os,
    const argument_parser & parser
) noexcept
```



An `os << parser` operation is equivalent to a `parser.print_help(_verbose, os)` call, where `_verbose` is the inner verbosity mode, which can be set with the verbose function.




**Parameters:**


* `os` The output stream. 
* `parser` The argument parser to print. 



**Returns:**

The modified output stream. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/action/predefined.hpp`

