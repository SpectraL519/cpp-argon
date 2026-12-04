

# Class argon::typed\_argument\_base

**template &lt;traits::c\_argument\_value\_type T&gt;**



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**typed\_argument\_base**](classargon_1_1typed__argument__base.md)



_Strongly-typed intermediate argument interface._ 

* `#include <argon/argument_base.hpp>`



Inherits the following classes: [argon::argument\_base](classargon_1_1argument__base.md)


Inherited by the following classes: [argon::argument](classargon_1_1argument.md)




















































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual [**traits::argument\_result\_type**](namespaceargon_1_1traits.md#typedef-argument_result_type)&lt; T &gt; | [**value**](#function-value) () const = 0<br> |
| virtual const std::vector&lt; T &gt; & | [**values**](#function-values) () const = 0<br> |


## Public Functions inherited from argon::argument_base

See [argon::argument\_base](classargon_1_1argument__base.md)

| Type | Name |
| ---: | :--- |
| virtual  | [**~argument\_base**](classargon_1_1argument__base.md#function-argument_base) () = default<br> |
| virtual bool | [**is\_positional**](classargon_1_1argument__base.md#function-is_positional) () noexcept const = 0<br> |
| virtual bool | [**is\_optional**](classargon_1_1argument__base.md#function-is_optional) () noexcept const = 0<br> |
| virtual const [**argument\_name**](classargon_1_1argument__name.md) & | [**name**](classargon_1_1argument__base.md#function-name) () noexcept const = 0<br> |
| virtual const std::string & | [**help**](classargon_1_1argument__base.md#function-help) () noexcept const = 0<br> |
| virtual bool | [**is\_hidden**](classargon_1_1argument__base.md#function-is_hidden) () noexcept const = 0<br> |
| virtual bool | [**is\_required**](classargon_1_1argument__base.md#function-is_required) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_arg\_checks**](classargon_1_1argument__base.md#function-suppresses_arg_checks) () noexcept const = 0<br> |
| virtual bool | [**suppresses\_group\_checks**](classargon_1_1argument__base.md#function-suppresses_group_checks) () noexcept const = 0<br> |
| virtual bool | [**is\_greedy**](classargon_1_1argument__base.md#function-is_greedy) () noexcept const = 0<br> |
| virtual bool | [**is\_used**](classargon_1_1argument__base.md#function-is_used) () noexcept const = 0<br> |
| virtual std::size\_t | [**count**](classargon_1_1argument__base.md#function-count) () noexcept const = 0<br> |
| virtual bool | [**has\_value**](classargon_1_1argument__base.md#function-has_value) () noexcept const = 0<br> |
| virtual bool | [**has\_parsed\_values**](classargon_1_1argument__base.md#function-has_parsed_values) () noexcept const = 0<br> |
| virtual bool | [**has\_predefined\_values**](classargon_1_1argument__base.md#function-has_predefined_values) () noexcept const = 0<br> |
















































## Protected Functions inherited from argon::argument_base

See [argon::argument\_base](classargon_1_1argument__base.md)

| Type | Name |
| ---: | :--- |
| virtual void | [**reset**](classargon_1_1argument__base.md#function-reset) () noexcept = 0<br>_Reset the argument's state, clearing parsed values and resetting counters._  |
| virtual detail::help\_builder | [**help\_builder**](classargon_1_1argument__base.md#function-help_builder) (const bool verbose) noexcept const = 0<br> |
| virtual bool | [**mark\_used**](classargon_1_1argument__base.md#function-mark_used) () = 0<br>_Mark the argument as used._  |
| virtual bool | [**mark\_negative\_used**](classargon_1_1argument__base.md#function-mark_negative_used) () = 0<br>_Mark the argument's negative flag as used._  |
| virtual bool | [**set\_value**](classargon_1_1argument__base.md#function-set_value) (const std::string & value) = 0<br>_Set the value for the argument._  |
| virtual std::weak\_ordering | [**nvalues\_ordering**](classargon_1_1argument__base.md#function-nvalues_ordering) () noexcept const = 0<br> |






## Public Functions Documentation




### function value 

```cpp
virtual traits::argument_result_type < T > argon::typed_argument_base::value () const = 0
```





**Returns:**

Reference to the stored value of the argument. 





        

<hr>



### function values 

```cpp
virtual const std::vector< T > & argon::typed_argument_base::values () const = 0
```





**Returns:**

Reference to the vector of parsed values of the argument. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_base.hpp`

