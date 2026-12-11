#include <iostream>
#include <vector>
#include "clsString.h"
using namespace std;

void PrintVector(const vector<string> &v)
{
    for (const string &s : v)
        cout << "[" << s << "] ";
    cout << endl;
}

int main()
{
    // ===== Constructors / Set / Get =====
    cout << "===== Constructors / Set / Get =====\n";
    clsString S1;
    cout << "Default value: [" << S1.GetValue() << "]\n";
    S1.SetValue("  hello World, this is C++ !!  ");
    cout << "After SetValue: [" << S1.GetValue() << "]\n";
    clsString S2("Hello World");
    cout << "Param ctor: [" << S2.GetValue() << "]\n";

    // ===== length =====
    cout << "\n===== length =====\n";
    cout << "length(\"Hello\") = " << clsString::length("Hello") << "  (expected 5)\n";

    // ===== CountWords =====
    cout << "\n===== CountWords =====\n";
    cout << "Static: " << clsString::CountWords("one two three four") << "  (expected 4)\n";
    clsString S3("I love C++ programming");
    cout << "Member: " << S3.CountWords() << "  (expected 4)\n";

    // ===== UpperFirstLetterOfEachWord =====
    cout << "\n===== UpperFirstLetterOfEachWord =====\n";
    cout << "Static: " << clsString::UpperFirstLetterOfEachWord("hello big world") << "  (expected Hello Big World)\n";
    clsString S4("hello big world");
    S4.UpperFirstLetterOfEachWord();
    cout << "Member: " << S4.GetValue() << "\n";

    // ===== LowerFirstLetterOfEachWord =====
    cout << "\n===== LowerFirstLetterOfEachWord =====\n";
    cout << "Static: " << clsString::LowerFirstLetterOfEachWord("Hello Big World") << "  (expected hello big world)\n";
    clsString S5("Hello Big World");
    S5.LowerFirstLetterOfEachWord();
    cout << "Member: " << S5.GetValue() << "\n";

    // ===== UpperAllLetters =====
    cout << "\n===== UpperAllLetters =====\n";
    cout << "Static: " << clsString::UpperAllLetters("Hello World 123") << "  (expected HELLO WORLD 123)\n";
    clsString S6("Hello World 123");
    S6.UpperAllLetters();
    cout << "Member: " << S6.GetValue() << "\n";

    // ===== LowerAllLetters =====
    cout << "\n===== LowerAllLetters =====\n";
    cout << "Static: " << clsString::LowerAllLetters("Hello World 123") << "  (expected hello world 123)\n";
    clsString S7("Hello World 123");
    S7.LowerAllLetters();
    cout << "Member: " << S7.GetValue() << "\n";

    // ===== invertLetterCase / invertallLetterCase =====
    cout << "\n===== invertLetterCase / invertallLetterCase =====\n";
    cout << "invertLetterCase('a') = " << clsString::invertLetterCase('a') << "  (expected A)\n";
    cout << "invertLetterCase('Z') = " << clsString::invertLetterCase('Z') << "  (expected z)\n";
    cout << "Static: " << clsString::invertallLetterCase("Hello World") << "  (expected hELLO wORLD)\n";
    clsString S8("Hello World");
    S8.invertallLetterCase();
    cout << "Member: " << S8.GetValue() << "\n";

    // ===== CountLetters =====
    cout << "\n===== CountLetters =====\n";
    string T = "Hello World";
    cout << "All     : " << clsString::CountLetters(T) << "  (expected 11)\n";
    cout << "Capital : " << clsString::CountLetters(T, clsString::CapitalLetters) << "  (expected 2)\n";
    cout << "Small   : " << clsString::CountLetters(T, clsString::SmallLetters) << "  (expected 8)\n";

    // ===== CountCapitallLetters / CountsmallLetters =====
    cout << "\n===== CountCapitallLetters / CountsmallLetters =====\n";
    cout << "Static capital: " << clsString::CountCapitallLetters(T) << "  (expected 2)\n";
    cout << "Static small  : " << clsString::CountsmallLetters(T) << "  (expected 8)\n";
    clsString S9(T);
    cout << "Member capital: " << S9.CountCapitallLetters() << "\n";
    cout << "Member small  : " << S9.CountsmallLetters() << "\n";

    // ===== CountSpecificLetter =====
    cout << "\n===== CountSpecificLetter =====\n";
    cout << "Static 'l': " << clsString::CountSpecificLetter("Hello World", 'l') << "  (expected 3)\n";
    cout << "Member 'o': " << S9.CountSpecificLetter('o') << "  (expected 2)\n";

    // ===== IsVowel / CountVowels =====
    cout << "\n===== IsVowel / CountVowels =====\n";
    cout << "IsVowel('a'): " << clsString::IsVowel('a') << "  (expected 1)\n";
    cout << "IsVowel('E'): " << clsString::IsVowel('E') << "  (expected 1)\n";
    cout << "IsVowel('z'): " << clsString::IsVowel('z') << "  (expected 0)\n";
    cout << "Static CountVowels: " << clsString::CountVowels("Hello World") << "  (expected 3)\n";
    cout << "Member CountVowels: " << S9.CountVowels() << "\n";

    // ===== Split =====
    cout << "\n===== Split =====\n";
    cout << "Static: ";
    PrintVector(clsString::Split("hello world from cpp", " "));
    cout << "(expected [hello] [world] [from] [cpp])\n";
    clsString S10("a,b,c,d");
    cout << "Member: ";
    PrintVector(S10.Split(","));
    cout << "(expected [a] [b] [c] [d])\n";

    // ===== LeftTrim / RightTrim / Trim =====
    cout << "\n===== LeftTrim / RightTrim / Trim =====\n";
    cout << "LeftTrim : [" << clsString::LeftTrim("   hi   ") << "]  (expected [hi   ])\n";
    cout << "RightTrim: [" << clsString::RightTrim("   hi   ") << "]  (expected [   hi])\n";
    cout << "Trim     : [" << clsString::Trim("   hi   ") << "]  (expected [hi])\n";

    clsString S11("   hi   ");
    S11.LeftTrim();
    cout << "Member LeftTrim : [" << S11.GetValue() << "]\n";
    S11.SetValue("   hi   ");
    S11.RightTrim();
    cout << "Member RightTrim: [" << S11.GetValue() << "]\n";
    S11.SetValue("   hi   ");
    S11.Trim();
    cout << "Member Trim     : [" << S11.GetValue() << "]\n";

    // ===== JoidString =====
    cout << "\n===== JoidString =====\n";
    vector<string> vWords = {"Ali", "Omar", "Sara"};
    cout << clsString::JoidString(vWords, ", ") << "  (expected Ali, Omar, Sara)\n";

    // ===== ReversWordInString =====
    cout << "\n===== ReversWordInString =====\n";
    cout << "Static: " << clsString::ReversWordInString("one two three") << "  (expected three two one)\n";
    clsString S12("one two three");
    S12.ReversWordInString();
    cout << "Member: " << S12.GetValue() << "\n";

    // ===== ReplaceWord =====
    cout << "\n===== ReplaceWord =====\n";
    cout << "Static: " << clsString::ReplaceWord("I like tea and tea is good", "tea", "coffee")
         << "  (expected I like coffee and coffee is good)\n";
    clsString S13("I like tea and tea is good");
    cout << "Member: " << S13.ReplaceWord("tea", "milk") << "\n";

    // ===== RmvPunct =====
    cout << "\n===== RmvPunct =====\n";
    cout << "Static: " << clsString::RmvPunct("Hello, World! How's it going?") << "  (expected Hello World Hows it going)\n";
    clsString S14("Hello, World! (test)");
    S14.RmvPunct();
    cout << "Member: " << S14.GetValue() << "  (expected Hello World test)\n";

    cout << "\n===== DONE =====\n";
    return 0;
}