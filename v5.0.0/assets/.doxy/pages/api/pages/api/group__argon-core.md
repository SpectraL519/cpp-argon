

# Group argon-core



[**Modules**](modules.md) **>** [**argon-core**](group__argon-core.md)



_Fundamental parser, argument, grouping, naming, and cardinality types._ [More...](#detailed-description)
















## Classes

| Type | Name |
| ---: | :--- |
| class | [**argon::argument**](classargon_1_1argument.md) &lt;ArgT, T&gt;<br>_Represents a command-line argument, either positional or optional._  |
| class | [**argon::argument\_base**](classargon_1_1argument__base.md) <br>_Argument class interface._  |
| class | [**argon::argument\_group**](classargon_1_1argument__group.md) <br>_Represents a group of arguments._  |
| class | [**argon::argument\_name**](classargon_1_1argument__name.md) <br>_Class holding the argument's name._  |
| class | [**argon::argument\_parser**](classargon_1_1argument__parser.md) <br>_The main argument parser class._  |
| struct | [**argon::dynamic\_name\_t**](structargon_1_1dynamic__name__t.md) <br>_Tag type used to enable dynamic program name deduction._  |
| struct | [**argon::format\_config**](structargon_1_1format__config.md) <br>_Configuration options for formatting the parser's help output._  |
| class | [**argon::nargs::range**](classargon_1_1nargs_1_1range.md) <br>_Argument's number of values managing class._  |
| struct | [**argon::none\_type**](structargon_1_1none__type.md) <br>_A type representing the absence of a value. This type is used for arguments that should not store any values or as a fallback type for conditionally defined types._  |
| struct | [**argon::rgb\_color**](structargon_1_1rgb__color.md) <br>_Represents a 24-bit RGB color for terminal styling._  |
| struct | [**argon::text\_style**](structargon_1_1text__style.md) <br>_Styling options for text elements in the parser's help output._  |
| class | [**argon::typed\_argument\_base**](classargon_1_1typed__argument__base.md) &lt;T&gt;<br>_Strongly-typed intermediate argument interface._  |


## Public Types

| Type | Name |
| ---: | :--- |
| enum bool | [**argument\_name\_discriminator**](#enum-argument_name_discriminator)  <br>_Argument name member discriminator. This discriminator type is used in the argument initializing methods of the_ `argument_parser` _class._ |
| enum bool | [**argument\_type**](#enum-argument_type)  <br>_A discriminator type used to specify the type of an argument within the_ [_**argon::argument**_](classargon_1_1argument.md) _class._ |
| enum std::uint8\_t | [**default\_argument**](#enum-default_argument)  <br>_The enumeration of default arguments provided by the library._  |
| enum std::uint8\_t | [**unknown\_policy**](#enum-unknown_policy)  <br>_The enumeration of policies for handling unknown arguments._  |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  constexpr dynamic\_name\_t | [**dynamic\_name**](#variable-dynamic_name)  = `{}`<br>_Tag value that enables dynamic deduction of the program name._  |
|  constexpr count\_type | [**max\_bound**](#variable-max_bound)  = `std::numeric_limits<count_type>::max()`<br>_The maximum bound for the_ `nargs::range` _class._ |
|  constexpr count\_type | [**min\_bound**](#variable-min_bound)  = `std::numeric_limits<count_type>::min()`<br>_The minimum bound for the_ `nargs::range` _class._ |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr range | [**any**](#function-any) () <br>`range` _class builder function. Creates a range [0, inf]._ |
|  constexpr range | [**at\_least**](#function-at_least) (const count\_type n) <br>`range` _class builder function. Creates a range [n, inf)._ |
|  constexpr range | [**less\_than**](#function-less_than) (const count\_type n) <br>`range` _class builder function. Creates a range [0, n - 1]._ |
|  constexpr range | [**more\_than**](#function-more_than) (const count\_type n) <br>`range` _class builder function. Creates a range [n + 1, inf)._ |
|  constexpr range | [**up\_to**](#function-up_to) (const count\_type n) <br>`range` _class builder function. Creates a range [0, n]._ |




























## Detailed Description


This group establishes the primary user-facing interface of the library, centered around [**argument\_parser**](classargon_1_1argument__parser.md) and [**argument**](classargon_1_1argument.md). It encompasses argument definitions, logical argument grouping, flag naming, value-count constraints, and the core configuration types that control parsing and help formatting. 


    
## Public Types Documentation




### enum argument\_name\_discriminator 

_Argument name member discriminator. This discriminator type is used in the argument initializing methods of the_ `argument_parser` _class._
```cpp
enum argument_name_discriminator {
    n_primary,
    n_secondary
};
```




<hr>



### enum argument\_type 

_A discriminator type used to specify the type of an argument within the_ [_**argon::argument**_](classargon_1_1argument.md) _class._
```cpp
enum argument_type {
    positional,
    optional
};
```




<hr>



### enum default\_argument 

_The enumeration of default arguments provided by the library._ 
```cpp
enum default_argument {
    p_input,
    p_output,
    o_help,
    o_version,
    o_input,
    o_output,
    o_multi_input,
    o_multi_output
};
```




<hr>



### enum unknown\_policy 

_The enumeration of policies for handling unknown arguments._ 
```cpp
enum unknown_policy {
    fail,
    warn,
    ignore,
    as_values
};
```




<hr>
## Public Attributes Documentation




### variable dynamic\_name 

_Tag value that enables dynamic deduction of the program name._ 
```cpp
constexpr dynamic_name_t argon::dynamic_name = {};
```




<hr>



### variable max\_bound 

_The maximum bound for the_ `nargs::range` _class._
```cpp
constexpr count_type argon::nargs::max_bound = std::numeric_limits<count_type>::max();
```




<hr>



### variable min\_bound 

_The minimum bound for the_ `nargs::range` _class._
```cpp
constexpr count_type argon::nargs::min_bound = std::numeric_limits<count_type>::min();
```




<hr>
## Public Functions Documentation




### function any 

`range` _class builder function. Creates a range [0, inf]._
```cpp
constexpr range any () 
```





**Returns:**

Built `range` class instance. 





        

<hr>



### function at\_least 

`range` _class builder function. Creates a range [n, inf)._
```cpp
constexpr range at_least (
    const count_type n
) 
```





**Parameters:**


* `n` The lower bound. 



**Returns:**

Built `range` class instance. 





        

<hr>



### function less\_than 

`range` _class builder function. Creates a range [0, n - 1]._
```cpp
constexpr range less_than (
    const count_type n
) 
```





**Parameters:**


* `n` The upper bound 



**Returns:**

Built `range` class instance. 





        

<hr>



### function more\_than 

`range` _class builder function. Creates a range [n + 1, inf)._
```cpp
constexpr range more_than (
    const count_type n
) 
```





**Parameters:**


* `n` The lower bound. 



**Returns:**

Built `range` class instance. 





        

<hr>



### function up\_to 

`range` _class builder function. Creates a range [0, n]._
```cpp
constexpr range up_to (
    const count_type n
) 
```





**Parameters:**


* `n` The upper bound 



**Returns:**

Built `range` class instance. 





        

<hr>

------------------------------


