

# Class argon::argument\_base



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**argument\_base**](classargon_1_1argument__base.md)



_Argument class interface._ 

* `#include <argon/argument_base.hpp>`





Inherited by the following classes: [argon::typed\_argument\_base](classargon_1_1typed__argument__base.md),  [argon::typed\_argument\_base](classargon_1_1typed__argument__base.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual  | [**~argument\_base**](#function-argument_base) () = default<br> |
| virtual bool | [**is\_positional**](#function-is_positional) () noexcept const = 0<br> |
| virtual bool | [**is\_optional**](#function-is_optional) () noexcept const = 0<br> |
| virtual const [**argument\_name**](classargon_1_1argument__name.md) & | [**name**](#function-name) () noexcept const = 0<br> |
| virtual const std::string & | [**help**](#function-help) () noexcept const = 0<br> |
| virtual bool | [**is\_hidden**](#function-is_hidden) () noexcept const = 0<br> |
| virtual bool | [**is\_required**](#function-is_required) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_arg\_checks**](#function-suppresses_arg_checks) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_group\_checks**](#function-suppresses_group_checks) () noexcept const = 0<br> |
| virtual bool | [**is\_greedy**](#function-is_greedy) () noexcept const = 0<br> |
| virtual bool | [**is\_used**](#function-is_used) () noexcept const = 0<br> |
| virtual std::size\_t | [**count**](#function-count) () noexcept const = 0<br> |
| virtual bool | [**has\_value**](#function-has_value) () noexcept const = 0<br> |
| virtual bool | [**has\_parsed\_values**](#function-has_parsed_values) () noexcept const = 0<br> |
| virtual bool | [**has\_predefined\_values**](#function-has_predefined_values) () noexcept const = 0<br> |
























## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual void | [**reset**](#function-reset) () noexcept = 0<br>_Reset the argument's state, clearing parsed values and resetting counters._  |
| virtual detail::help\_builder | [**help\_builder**](#function-help_builder) (const bool verbose) noexcept const = 0<br> |
| virtual bool | [**mark\_used**](#function-mark_used) () = 0<br>_Mark the argument as used._  |
| virtual bool | [**mark\_negative\_used**](#function-mark_negative_used) () = 0<br>_Mark the argument's negative flag as used._  |
| virtual bool | [**set\_value**](#function-set_value) (const std::string & value) = 0<br>_Set the value for the argument._  |
| virtual std::weak\_ordering | [**nvalues\_ordering**](#function-nvalues_ordering) () noexcept const = 0<br> |




## Public Functions Documentation




### function ~argument\_base 

```cpp
virtual argon::argument_base::~argument_base () = default
```




<hr>



### function is\_positional 

```cpp
virtual bool argon::argument_base::is_positional () noexcept const = 0
```





**Returns:**

`true` if the argument is a positional argument instance, `false` otherwise. 





        

<hr>



### function is\_optional 

```cpp
virtual bool argon::argument_base::is_optional () noexcept const = 0
```





**Returns:**

`true` if the argument is an optional argument instance, `false` otherwise. 





        

<hr>



### function name 

```cpp
virtual const argument_name & argon::argument_base::name () noexcept const = 0
```





**Returns:**

Returns the argument's name. 





        

<hr>



### function help 

```cpp
virtual const std::string & argon::argument_base::help () noexcept const = 0
```





**Returns:**

Returns the argument's help message. 





        

<hr>



### function is\_hidden 

```cpp
virtual bool argon::argument_base::is_hidden () noexcept const = 0
```





**Returns:**

`true` if the argument is hidden from help output, `false` otherwise. 





        

<hr>



### function is\_required 

```cpp
virtual bool argon::argument_base::is_required () noexcept const = 0
```





**Returns:**

`true` if the argument is required, `false` otherwise. 





        

<hr>



### function suppresses\_arg\_checks 

```cpp
virtual bool argon::argument_base::suppresses_arg_checks () noexcept const = 0
```





**Returns:**

`true` if argument checks suppressing is enabled for the argument, `false` otherwise. 





        

<hr>



### function suppresses\_group\_checks 

```cpp
virtual bool argon::argument_base::suppresses_group_checks () noexcept const = 0
```





**Returns:**

`true` if argument group checks suppressing is enabled for the argument, `false` otherwise. 





        

<hr>



### function is\_greedy 

```cpp
virtual bool argon::argument_base::is_greedy () noexcept const = 0
```





**Returns:**

`true` if the argument is greedy, `false` otherwise. 





        

<hr>



### function is\_used 

```cpp
virtual bool argon::argument_base::is_used () noexcept const = 0
```





**Returns:**

`true` if the argument has been used, `false` otherwise. 





        

<hr>



### function count 

```cpp
virtual std::size_t argon::argument_base::count () noexcept const = 0
```





**Returns:**

The number of times an argument has been used. 





        

<hr>



### function has\_value 

```cpp
virtual bool argon::argument_base::has_value () noexcept const = 0
```





**Returns:**

`true` if the argument has a value, `false` otherwise. 





        

<hr>



### function has\_parsed\_values 

```cpp
virtual bool argon::argument_base::has_parsed_values () noexcept const = 0
```





**Returns:**

`true` if the argument has parsed values., `false` otherwise. 





        

<hr>



### function has\_predefined\_values 

```cpp
virtual bool argon::argument_base::has_predefined_values () noexcept const = 0
```





**Returns:**

`true` if the argument has predefined values, `false` otherwise. 





        

<hr>
## Protected Functions Documentation




### function reset 

_Reset the argument's state, clearing parsed values and resetting counters._ 
```cpp
virtual void argon::argument_base::reset () noexcept = 0
```




<hr>



### function help\_builder 

```cpp
virtual detail::help_builder argon::argument_base::help_builder (
    const bool verbose
) noexcept const = 0
```





**Parameters:**


* `verbose` The verbosity mode value. If `true` all non-default parameters will be included in the output. 



**Returns:**

A help message builder object for the argument. 





        

<hr>



### function mark\_used 

_Mark the argument as used._ 
```cpp
virtual bool argon::argument_base::mark_used () = 0
```





**Returns:**

`true` if the argument accepts further values, `false` otherwise. 





        

<hr>



### function mark\_negative\_used 

_Mark the argument's negative flag as used._ 
```cpp
virtual bool argon::argument_base::mark_negative_used () = 0
```





**Returns:**

`true` if the argument accepts further values, `false` otherwise. 





        

<hr>



### function set\_value 

_Set the value for the argument._ 
```cpp
virtual bool argon::argument_base::set_value (
    const std::string & value
) = 0
```





**Parameters:**


* `value` The string representation of the value. 



**Returns:**

`true` if the argument accepts further values, `false` otherwise. 





        

<hr>



### function nvalues\_ordering 

```cpp
virtual std::weak_ordering argon::argument_base::nvalues_ordering () noexcept const = 0
```





**Returns:**

The ordering relationship of argument range. 





        

<hr>## Friends Documentation





### friend argument\_parser 

```cpp
class argon::argument_base::argument_parser (
    ::argon::argument_parser
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_base.hpp`

