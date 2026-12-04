

# Struct argon::action::util::apply\_visitor

**template &lt;traits::c\_argument\_value\_type T&gt;**



[**ClassList**](annotated.md) **>** [**util**](namespaceargon_1_1action_1_1util.md) **>** [**apply\_visitor**](structargon_1_1action_1_1util_1_1apply__visitor.md)



_A visitor structure used to apply_ _value_ _actions._[More...](#detailed-description)

* `#include <argon/action/util.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef T | [**value\_type**](#typedef-value_type)  <br> |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  value\_type & | [**value**](#variable-value)  <br>_A reference to the argument's value for which the action will be applied._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**operator()**](#function-operator) (const std::function&lt; void(const value\_type &)&gt; & action) const<br>_The call operator overload for the_ _observe_ _action type._ |
|  void | [**operator()**](#function-operator_1) (const std::function&lt; void(value\_type &)&gt; & action) const<br>_The call operator overload for the_ _modify_ _action type._ |




























## Detailed Description




**Template parameters:**


* `T` The argument's value type 




    
## Public Types Documentation




### typedef value\_type 

```cpp
using argon::action::util::apply_visitor< T >::value_type =  T;
```




<hr>
## Public Attributes Documentation




### variable value 

_A reference to the argument's value for which the action will be applied._ 
```cpp
value_type& argon::action::util::apply_visitor< T >::value;
```




<hr>
## Public Functions Documentation




### function operator() 

_The call operator overload for the_ _observe_ _action type._
```cpp
inline void util::apply_visitor::operator() (
    const std::function< void(const value_type &)> & action
) const
```




<hr>



### function operator() 

_The call operator overload for the_ _modify_ _action type._
```cpp
inline void util::apply_visitor::operator() (
    const std::function< void(value_type &)> & action
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/action/util.hpp`

