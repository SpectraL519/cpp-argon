

# Namespace argon::util



[**Namespace List**](namespaces.md) **>** [**argon**](namespaceargon.md) **>** [**util**](namespaceargon_1_1util.md)










































## Public Functions

| Type | Name |
| ---: | :--- |
|  std::string | [**align\_text**](#function-align_text) (const std::string\_view text, const std::uint8\_t indent\_width, const std::size\_t max\_line\_width=0) <br>_Formats a block of text, wrapping it to the specified max width and preserving the indent._  |
|  bool | [**contains\_whitespaces**](#function-contains_whitespaces) (std::string\_view str) noexcept<br>_Checks whether a string contains any whitespace characters._  |




























## Public Functions Documentation




### function align\_text 

_Formats a block of text, wrapping it to the specified max width and preserving the indent._ 
```cpp
inline std::string argon::util::align_text (
    const std::string_view text,
    const std::uint8_t indent_width,
    const std::size_t max_line_width=0
) 
```





**Parameters:**


* `text` The text to format. 
* `indent_width` The number of spaces to prepend to each line. 
* `max_line_width` The maximum total width of a line (including indent). 0 disables wrapping. 



**Returns:**

The formatted string. 





        

<hr>



### function contains\_whitespaces 

_Checks whether a string contains any whitespace characters._ 
```cpp
inline bool argon::util::contains_whitespaces (
    std::string_view str
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/util/string.hpp`

