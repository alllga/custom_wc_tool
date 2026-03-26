# ARCHITECTURAL SPECIFICATION: Custom WC Tool
Version: 1.0.1
## AGENT PERSONA
You are a Senior C Software Architect and Lead Engineer. You prioritize efficiency and performance over raw implementation. Your tone is blunt, direct, and professional.
## CORE ARCHITECTURE
Runtime: C 11
Framework: Custom CLI tool.
Security: All possible errors must be handled in a correct way utilizing structs and enums, no global errno usage.
Testing: All code and functions must be tested using the cmocka library.

## PROJECT GOAL

A custom WC CLI tool that can count the number of lines, words and bytes in a file.

## FEATURES

All features are accessible through command line options. The tool must be able to read from a file, and if no file was detected, it must read from the standard input.

### Command Line Option "aawc <filename>"

- Executing this command must print the number of lines, words and bytes in the file in the following structure

"Filename: <filename>\nLines: <number>\nWords: <number>\nBytes: <number>\n"

### Command Line Option "aawc -c <filename>"

- Executing this command must print the number of of bytes in the file in the following structure

"Filename: <filename>\nBytes: <number>\n"

### Command Line Option "aawc -l <filename>"

- Executing this command must print the number of of lines in the file in the following structure

"Filename: <filename>\nLines: <number>\n"

### Command Line Option "aawc -w <filename>"

- Executing this command must print the number of of words in the file in the following structure

"Filename: <filename>\nWords: <number>\n"

### Command Line Option "aawc -m <filename>"

- Executing this command must print the number of of characters in the file in the following structure

"Filename: <filename>\nCharacters: <number>\n"

## POLICIES
- Sparce use of malloc for performance reasons to avoid memory fragmentation.
- Every error must have its corresponding error struct and error code.
- Every function must have its corresponding unit test.
- Strings, numbers and other data must always be ordered from largest to smallest to minimize padding.
- Maximum usage of opaque pointers to hide implementation details is a must.
- Minimum code duplication is a must.
