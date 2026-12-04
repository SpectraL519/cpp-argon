

# Namespace argon::action::util



[**Namespace List**](namespaces.md) **>** [**argon**](namespaceargon.md) **>** [**action**](namespaceargon_1_1action.md) **>** [**util**](namespaceargon_1_1action_1_1util.md)




















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**apply\_visitor**](structargon_1_1action_1_1util_1_1apply__visitor.md) &lt;T&gt;<br>_A visitor structure used to apply_ _value_ _actions._ |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::variant&lt; std::function&lt; void(const T &)&gt;, std::function&lt; void(T &)&gt; &gt; | [**value\_action\_variant\_type**](#typedef-value_action_variant_type)  <br>_Variant type used to store different value action signatures._  |
















































## Public Types Documentation




### typedef value\_action\_variant\_type 

_Variant type used to store different value action signatures._ 
```cpp
template<traits::c_argument_value_type T>
using argon::action::util::value_action_variant_type = typedef std::variant< std::function<void(const T&)>, std::function<void(T&)> >;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/action/util.hpp`

