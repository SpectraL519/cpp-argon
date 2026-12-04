

# Struct argon::text\_style



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**text\_style**](structargon_1_1text__style.md)



_Styling options for text elements in the parser's help output._ 

* `#include <argon/types.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  std::optional&lt; [**rgb\_color**](structargon_1_1rgb__color.md) &gt; | [**fg**](#variable-fg)  = `std::nullopt`<br>_Foreground RGB color._  |
|  std::optional&lt; [**rgb\_color**](structargon_1_1rgb__color.md) &gt; | [**bg**](#variable-bg)  = `std::nullopt`<br>_Background RGB color._  |
|  bool | [**bold**](#variable-bold)  <br>_Render text in bold._  |
|  bool | [**italic**](#variable-italic)  <br>_Render text in italic._  |
|  bool | [**underline**](#variable-underline)  <br>_Render text with underline._  |
|  bool | [**dim**](#variable-dim)  <br>_Render text with dim/faint intensity._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr bool | [**empty**](#function-empty) () noexcept const<br> |
|  constexpr bool | [**operator==**](#function-operator) (const [**text\_style**](structargon_1_1text__style.md) &) noexcept const<br> |




























## Public Attributes Documentation




### variable fg 

_Foreground RGB color._ 
```cpp
std::optional<rgb_color> argon::text_style::fg = std::nullopt;
```




<hr>



### variable bg 

_Background RGB color._ 
```cpp
std::optional<rgb_color> argon::text_style::bg = std::nullopt;
```




<hr>



### variable bold 

_Render text in bold._ 
```cpp
bool argon::text_style::bold;
```




<hr>



### variable italic 

_Render text in italic._ 
```cpp
bool argon::text_style::italic;
```




<hr>



### variable underline 

_Render text with underline._ 
```cpp
bool argon::text_style::underline;
```




<hr>



### variable dim 

_Render text with dim/faint intensity._ 
```cpp
bool argon::text_style::dim;
```




<hr>
## Public Functions Documentation




### function empty 

```cpp
inline constexpr bool argon::text_style::empty () noexcept const
```





**Returns:**

`true` if no color or text decoration options are set. 





        

<hr>



### function operator== 

```cpp
constexpr bool argon::text_style::operator== (
    const text_style &
) noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/types.hpp`

