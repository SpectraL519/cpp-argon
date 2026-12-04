

# Class argon::nargs::range



[**ClassList**](annotated.md) **>** [**nargs**](namespaceargon_1_1nargs.md) **>** [**range**](classargon_1_1nargs_1_1range.md)



_Argument's number of values managing class._ 

* `#include <argon/nargs/range.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**range**](#function-range-13) () = default<br>_Default constructor: creates an unbound range._  |
|  constexpr | [**range**](#function-range-23) (const count\_type n) <br>_Exact count constructor: creates range [n, n]._  |
|  constexpr | [**range**](#function-range-33) (const count\_type lower, const count\_type upper) <br>_Concrete range constructor: creates range [lower, upper]._  |
|  constexpr bool | [**has\_explicit\_lower\_bound**](#function-has_explicit_lower_bound) () noexcept const<br>_Checks if the range has an explicit lower bound (greater than_ `min_bound` _)._ |
|  constexpr bool | [**has\_explicit\_upper\_bound**](#function-has_explicit_upper_bound) () noexcept const<br>_Checks if the range has an explicit upper bound (less than_ `max_bound` _)._ |
|  constexpr bool | [**is\_explicitly\_bound**](#function-is_explicitly_bound) () noexcept const<br>_Checks if the range has any explicit bounds (either lower or upper)._  |
|  constexpr bool | [**is\_exactly\_bound**](#function-is_exactly_bound) () noexcept const<br>_Checks if the range is exactly bound (lower bound equals upper bound)._  |
|  constexpr bool | [**operator==**](#function-operator) (const [**range**](classargon_1_1nargs_1_1range.md) & other) const<br> |




























## Public Functions Documentation




### function range [1/3]

_Default constructor: creates an unbound range._ 
```cpp
constexpr nargs::range::range () = default
```




<hr>



### function range [2/3]

_Exact count constructor: creates range [n, n]._ 
```cpp
inline explicit constexpr nargs::range::range (
    const count_type n
) 
```





**Parameters:**


* `n` Expected value count. 




        

<hr>



### function range [3/3]

_Concrete range constructor: creates range [lower, upper]._ 
```cpp
inline constexpr nargs::range::range (
    const count_type lower,
    const count_type upper
) 
```





**Parameters:**


* `lower` The lower bound. 
* `upper` The upper bound. 




        

<hr>



### function has\_explicit\_lower\_bound 

_Checks if the range has an explicit lower bound (greater than_ `min_bound` _)._
```cpp
inline constexpr bool nargs::range::has_explicit_lower_bound () noexcept const
```




<hr>



### function has\_explicit\_upper\_bound 

_Checks if the range has an explicit upper bound (less than_ `max_bound` _)._
```cpp
inline constexpr bool nargs::range::has_explicit_upper_bound () noexcept const
```




<hr>



### function is\_explicitly\_bound 

_Checks if the range has any explicit bounds (either lower or upper)._ 
```cpp
inline constexpr bool nargs::range::is_explicitly_bound () noexcept const
```




<hr>



### function is\_exactly\_bound 

_Checks if the range is exactly bound (lower bound equals upper bound)._ 
```cpp
inline constexpr bool nargs::range::is_exactly_bound () noexcept const
```




<hr>



### function operator== 

```cpp
constexpr bool nargs::range::operator== (
    const range & other
) const
```




<hr>## Friends Documentation





### friend operator&lt;=&gt; 

_Determines the ordering of the count against a range instance._ 
```cpp
inline constexpr std::weak_ordering nargs::range::operator<=> (
    const count_type n,
    const range & r
) noexcept
```



For a `[lower, upper]` range and the count `n` the returned value is:
* `less` if `n < lower`,
* `equivalent` if `n >= lower` and `n <= upper`,
* `greater` if `n > upper`.






**Parameters:**


* `n` The value count to order. 



**Returns:**

Ordering relationship between the count and the range. 





        

<hr>



### friend operator&lt;&lt; 

```cpp
inline std::ostream & nargs::range::operator<< (
    std::ostream & os,
    const range & r
) noexcept
```




<hr>



### friend at\_least 

`range` _class builder function. Creates a range [n, inf)._
```cpp
constexpr range nargs::range::at_least (
    const count_type n
) 
```





**Parameters:**


* `n` The lower bound. 



**Returns:**

Built `range` class instance. 





        

<hr>



### friend more\_than 

`range` _class builder function. Creates a range [n + 1, inf)._
```cpp
constexpr range nargs::range::more_than (
    const count_type n
) 
```





**Parameters:**


* `n` The lower bound. 



**Returns:**

Built `range` class instance. 





        

<hr>



### friend less\_than 

`range` _class builder function. Creates a range [0, n - 1]._
```cpp
constexpr range nargs::range::less_than (
    const count_type n
) 
```





**Parameters:**


* `n` The upper bound 



**Returns:**

Built `range` class instance. 





        

<hr>



### friend up\_to 

`range` _class builder function. Creates a range [0, n]._
```cpp
constexpr range nargs::range::up_to (
    const count_type n
) 
```





**Parameters:**


* `n` The upper bound 



**Returns:**

Built `range` class instance. 





        

<hr>



### friend any 

`range` _class builder function. Creates a range [0, inf]._
```cpp
constexpr range nargs::range::any () 
```





**Returns:**

Built `range` class instance. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/nargs/range.hpp`

