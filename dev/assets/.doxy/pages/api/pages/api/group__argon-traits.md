

# Group argon-traits



[**Modules**](modules.md) **>** [**argon-traits**](group__argon-traits.md)



_Type traits, template constraints, and compile-time metaprogramming utilities._ [More...](#detailed-description)
















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**argon::traits::is\_instantiation\_of**](structargon_1_1traits_1_1is__instantiation__of.md) &lt;T, Template&gt;<br>_Type trait to check if a type is an instantiation of a specific class template._  |
| struct | [**argon::traits::is\_instantiation\_of&lt; U&lt; Args... &gt;, U &gt;**](structargon_1_1traits_1_1is__instantiation__of_3_01U_3_01Args_8_8_8_01_4_00_01U_01_4.md) &lt;U, Args&gt;<br>_Specialization of the_ [_**is\_instantiation\_of**_](structargon_1_1traits_1_1is__instantiation__of.md) _trait for when the type is an instantiation of the provided class template._ |


## Public Types

| Type | Name |
| ---: | :--- |
| enum bool | [**type\_validator**](#enum-type_validator)  <br>_Specifies the type validation rule._  |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  constexpr bool | [**is\_instantiation\_of\_v**](#variable-is_instantiation_of_v)  &lt;T, U&gt; = `is_instantiation_of<T, U>::value`<br>_Helper variable template for_ [_**is\_instantiation\_of**_](structargon_1_1traits_1_1is__instantiation__of.md) _trait._ |
|  constexpr bool | [**is\_valid\_type\_v**](#variable-is_valid_type_v)  &lt;T, U, TV&gt; = `false`<br>_Checks if two types satisfy a given_ `type_validator` _rule._ |












































## Detailed Description


Encapsulating the `argon::traits` namespace, these components form the strict conceptual backbone of the library. They are used extensively to constrain template parameters, verify argument value types at compile time, and enforce valid contracts across the API.


## Detailed Concept Specifications



For a detailed list of all CPP-ARGON concepts and their formal requirements, please refer to the [ARGON Concepts Documentation](concepts.md#argon-concepts-documentation) page. 



    
## Public Types Documentation




### enum type\_validator 

_Specifies the type validation rule._ 
```cpp
enum type_validator {
    same,
    convertible
};
```




<hr>
## Public Attributes Documentation




### variable is\_instantiation\_of\_v 

_Helper variable template for_ [_**is\_instantiation\_of**_](structargon_1_1traits_1_1is__instantiation__of.md) _trait._
```cpp
template<typename T, template< typename... > typename U>
constexpr bool argon::traits::is_instantiation_of_v = is_instantiation_of<T, U>::value;
```





**Template parameters:**


* `T` The type to check. 
* `U` The class template to match against. 




        

<hr>



### variable is\_valid\_type\_v 

_Checks if two types satisfy a given_ `type_validator` _rule._
```cpp
template<typename T, typename U, type_validator TV>
constexpr bool argon::traits::is_valid_type_v = false;
```



The primary template of the `is_valid_type_v` helper variable, which does not perform any logic and defaults to `false`.




**Template parameters:**


* `T` The type to check. 
* `U` The type to check agains. 
* `TV` The validation rule. 




        

<hr>

------------------------------


