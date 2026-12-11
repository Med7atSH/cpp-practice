# clsString (C++ string utility class)

An OOP course library: a class that stores a string and provides common text operations. `main.cpp` is a test program for it.

## Design
- **Encapsulation:** the text is stored in a private member, accessed through `SetValue` / `GetValue`.
- **Static + instance versions:** most operations exist twice, as a `static` function that takes a string, and as a member function that works on the stored value (e.g. `CountWords(string)` and `CountWords()`).

## Features
| Group | Functions |
|---|---|
| Counting | `length`, `CountWords`, `CountLetters`, `CountCapitallLetters`, `CountsmallLetters`, `CountSpecificLetter`, `CountVowels`, `IsVowel` |
| Case | `UpperFirstLetterOfEachWord`, `LowerFirstLetterOfEachWord`, `UpperAllLetters`, `LowerAllLetters`, `invertLetterCase`, `invertallLetterCase` |
| Split and join | `Split`, `JoidString` |
| Trimming | `LeftTrim`, `RightTrim`, `Trim` |
| Editing | `ReversWordInString`, `ReplaceWord`, `RmvPunct` |

## Files
- `clsString.h`: the class (header-only)
- `main.cpp`: test program
