
# Class List


Here are the classes, structs, unions and interfaces with brief descriptions:

* **namespace** [**argon**](namespaceargon.md)     
    * **namespace** [**action**](namespaceargon_1_1action.md)     
        * **struct** [**discard\_all\_t**](structargon_1_1action_1_1discard__all__t.md) _Tag type used to discard an argument's parsed, default, and implicit values._ 
        * **struct** [**discard\_parsed\_t**](structargon_1_1action_1_1discard__parsed__t.md) _Tag type used to discard an argument's parsed values._ 
        * **struct** [**on\_flag**](structargon_1_1action_1_1on__flag.md) _Action category tag for_ _on-flag_ _state actions (executed when an optional flag is encountered)._    
        * **struct** [**store\_t**](structargon_1_1action_1_1store__t.md) _A type used to store/insert values for an argument by an argument action._     
        * **namespace** [**util**](namespaceargon_1_1action_1_1util.md)     
            * **struct** [**apply\_visitor**](structargon_1_1action_1_1util_1_1apply__visitor.md) _A visitor structure used to apply_ _value_ _actions._    
        * **struct** [**value**](structargon_1_1action_1_1value.md) _Action category tag for_ _value_ _actions (executed sequentially when parsing a value)._
    * **class** [**argument**](classargon_1_1argument.md) _Represents a command-line argument, either positional or optional._     
    * **class** [**argument\_base**](classargon_1_1argument__base.md) _Argument class interface._     
    * **class** [**argument\_group**](classargon_1_1argument__group.md) _Represents a group of arguments._     
    * **class** [**argument\_name**](classargon_1_1argument__name.md) _Class holding the argument's name._     
    * **class** [**argument\_parser**](classargon_1_1argument__parser.md) _The main argument parser class._     
    * **struct** [**argument\_parser\_exception**](structargon_1_1argument__parser__exception.md) _Base type for the argument parser functionality errors/exceptions._     
    * **struct** [**dynamic\_name\_t**](structargon_1_1dynamic__name__t.md) _Tag type used to enable dynamic program name deduction._     
    * **struct** [**format\_config**](structargon_1_1format__config.md) _Configuration options for formatting the parser's help output._     
    * **struct** [**invalid\_configuration**](structargon_1_1invalid__configuration.md) _Exception type used for invalid configuration of an argument parser or its arguments._     
    * **struct** [**lookup\_failure**](structargon_1_1lookup__failure.md) _Exception type used for element lookup errors._     
    * **namespace** [**nargs**](namespaceargon_1_1nargs.md)     
        * **class** [**range**](classargon_1_1nargs_1_1range.md) _Argument's number of values managing class._     
    * **struct** [**none\_type**](structargon_1_1none__type.md) _A type representing the absence of a value. This type is used for arguments that should not store any values or as a fallback type for conditionally defined types._ 
    * **struct** [**parsing\_failure**](structargon_1_1parsing__failure.md) _Exception type used for errors encountered during the argument parsing operation._     
    * **struct** [**rgb\_color**](structargon_1_1rgb__color.md) _Represents a 24-bit RGB color for terminal styling._     
    * **struct** [**text\_style**](structargon_1_1text__style.md) _Styling options for text elements in the parser's help output._     
    * **namespace** [**traits**](namespaceargon_1_1traits.md)     
        * **struct** [**is\_instantiation\_of**](structargon_1_1traits_1_1is__instantiation__of.md) _Type trait to check if a type is an instantiation of a specific class template._ 
        * **struct** [**is\_instantiation\_of&lt; U&lt; Args... &gt;, U &gt;**](structargon_1_1traits_1_1is__instantiation__of_3_01U_3_01Args_8_8_8_01_4_00_01U_01_4.md) _Specialization of the_ [_**is\_instantiation\_of**_](structargon_1_1traits_1_1is__instantiation__of.md) _trait for when the type is an instantiation of the provided class template._
    * **struct** [**type\_error**](structargon_1_1type__error.md) _Exception type used for type-related errors._     
    * **class** [**typed\_argument\_base**](classargon_1_1typed__argument__base.md) _Strongly-typed intermediate argument interface._     
    * **namespace** [**util**](namespaceargon_1_1util.md)     
* **struct** [**parsing\_state**](structargon_1_1argument__parser_1_1parsing__state.md)     

