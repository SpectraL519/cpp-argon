

# Namespace argon::traits



[**Namespace List**](namespaces.md) **>** [**argon**](namespaceargon.md) **>** [**traits**](namespaceargon_1_1traits.md)




















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**is\_instantiation\_of**](structargon_1_1traits_1_1is__instantiation__of.md) &lt;T, Template&gt;<br>_Type trait to check if a type is an instantiation of a specific class template._  |
| struct | [**is\_instantiation\_of&lt; U&lt; Args... &gt;, U &gt;**](structargon_1_1traits_1_1is__instantiation__of_3_01U_3_01Args_8_8_8_01_4_00_01U_01_4.md) &lt;U, Args&gt;<br>_Specialization of the_ [_**is\_instantiation\_of**_](structargon_1_1traits_1_1is__instantiation__of.md) _trait for when the type is an instantiation of the provided class template._ |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::conditional\_t&lt; std::is\_trivially\_copyable\_v&lt; T &gt; and sizeof(T)&lt;=sizeof(void \*), T, const T & &gt; | [**argument\_result\_type**](#typedef-argument_result_type)  <br>_Defines the return type for argument value getters._  |
















































## Public Types Documentation




### typedef argument\_result\_type 

_Defines the return type for argument value getters._ 
```cpp
template<c_argument_value_type T>
using argon::traits::argument_result_type = typedef std::conditional_t<std::is_trivially_copyable_v<T> and sizeof(T) <= sizeof(void*), T, const T&>;
```



Resolves to `T` (by value) if the type is _small_ and trivially copyable. Otherwise, resolves to `const T&` (by const reference).




**Note:**

This trait was introduced to safely bypass the `std::vector<bool>` proxy reference trap, ensuring boolean values are always returned by value while complex types avoid deep copies. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/action/traits.hpp`

