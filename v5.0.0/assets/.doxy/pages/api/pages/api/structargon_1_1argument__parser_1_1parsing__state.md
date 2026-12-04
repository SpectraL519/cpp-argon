

# Struct argon::argument\_parser::parsing\_state



[**ClassList**](annotated.md) **>** [**parsing\_state**](structargon_1_1argument__parser_1_1parsing__state.md)


























## Public Attributes

| Type | Name |
| ---: | :--- |
|  arg\_ptr\_t | [**curr\_arg**](#variable-curr_arg)  <br> |
|  arg\_ptr\_vec\_iter\_t | [**curr\_pos\_arg\_it**](#variable-curr_pos_arg_it)  <br> |
|  const bool | [**parse\_known\_only**](#variable-parse_known_only)  <br> |
|  std::vector&lt; std::string &gt; | [**unknown\_args**](#variable-unknown_args)  = `{}`<br> |
















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**parsing\_state**](#function-parsing_state) ([**argument\_parser**](classargon_1_1argument__parser.md) & parser, const bool parse\_known\_only=false) <br> |
|  void | [**set\_parser**](#function-set_parser) ([**argument\_parser**](classargon_1_1argument__parser.md) & parser) <br> |




























## Public Attributes Documentation




### variable curr\_arg 

```cpp
arg_ptr_t argon::argument_parser::parsing_state::curr_arg;
```




<hr>



### variable curr\_pos\_arg\_it 

```cpp
arg_ptr_vec_iter_t argon::argument_parser::parsing_state::curr_pos_arg_it;
```




<hr>



### variable parse\_known\_only 

```cpp
const bool argon::argument_parser::parsing_state::parse_known_only;
```




<hr>



### variable unknown\_args 

```cpp
std::vector<std::string> argon::argument_parser::parsing_state::unknown_args = {};
```




<hr>
## Public Functions Documentation




### function parsing\_state 

```cpp
inline parsing_state::parsing_state (
    argument_parser & parser,
    const bool parse_known_only=false
) 
```




<hr>



### function set\_parser 

```cpp
inline void parsing_state::set_parser (
    argument_parser & parser
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `include/argon/argument_parser.hpp`

