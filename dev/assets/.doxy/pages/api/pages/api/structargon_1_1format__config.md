

# Struct argon::format\_config



[**ClassList**](annotated.md) **>** [**argon**](namespaceargon.md) **>** [**format\_config**](structargon_1_1format__config.md)



_Configuration options for formatting the parser's help output._ 

* `#include <argon/types.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  std::uint8\_t | [**indent\_width**](#variable-indent_width)  = `2u`<br>_The number of spaces to prepend to sections._  |
|  std::size\_t | [**max\_line\_width**](#variable-max_line_width)  = `/* multi line expression */`<br>_The maximum line width for text wrapping (0 disables wrapping)._  |
|  [**text\_style**](structargon_1_1text__style.md) | [**base\_style**](#variable-base_style)  = `{}`<br>_Style applied to general help text and descriptions._  |
|  [**text\_style**](structargon_1_1text__style.md) | [**header\_style**](#variable-header_style)  = `{}`<br>_Style applied to section headers._  |
|  [**text\_style**](structargon_1_1text__style.md) | [**arg\_style**](#variable-arg_style)  = `{}`<br>_Style applied to argument and subparser names._  |
|  [**text\_style**](structargon_1_1text__style.md) | [**param\_style**](#variable-param_style)  = `{}`<br>_Style applied to argument parameter metadata._  |












































## Public Attributes Documentation




### variable indent\_width 

_The number of spaces to prepend to sections._ 
```cpp
std::uint8_t argon::format_config::indent_width = 2u;
```




<hr>



### variable max\_line\_width 

_The maximum line width for text wrapping (0 disables wrapping)._ 
```cpp
std::size_t argon::format_config::max_line_width = /* multi line expression */;
```




<hr>



### variable base\_style 

_Style applied to general help text and descriptions._ 
```cpp
text_style argon::format_config::base_style = {};
```




<hr>



### variable header\_style 

_Style applied to section headers._ 
```cpp
text_style argon::format_config::header_style = {};
```




<hr>



### variable arg\_style 

_Style applied to argument and subparser names._ 
```cpp
text_style argon::format_config::arg_style = {};
```




<hr>



### variable param\_style 

_Style applied to argument parameter metadata._ 
```cpp
text_style argon::format_config::param_style = {};
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/types.hpp`

