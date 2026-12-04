

# Group argon-exceptions



[**Modules**](modules.md) **>** [**argon-exceptions**](group__argon-exceptions.md)



_Library exception hierarchy for configuration, parsing, type, and lookup errors._ [More...](#detailed-description)
















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**argon::argument\_parser\_exception**](structargon_1_1argument__parser__exception.md) <br>_Base type for the argument parser functionality errors/exceptions._  |
| struct | [**argon::invalid\_configuration**](structargon_1_1invalid__configuration.md) <br>_Exception type used for invalid configuration of an argument parser or its arguments._  |
| struct | [**argon::lookup\_failure**](structargon_1_1lookup__failure.md) <br>_Exception type used for element lookup errors._  |
| struct | [**argon::parsing\_failure**](structargon_1_1parsing__failure.md) <br>_Exception type used for errors encountered during the argument parsing operation._  |
| struct | [**argon::type\_error**](structargon_1_1type__error.md) <br>_Exception type used for type-related errors._  |


















































## Detailed Description


Defines the exception types emitted by CPP-ARGON for invalid parser or argument setup, malformed command-line input, type mismatches, and missing argument lookups, all sharing a common base exception type for uniform error handling. 


    

------------------------------


