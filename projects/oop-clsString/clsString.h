#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class clsString
{
private:
    string _Value;

public:
    clsString()
    {
        _Value = "";
    }
    clsString(string Value)
    {
        _Value = Value;
    }
    void SetValue(string Value)
    {
        _Value = Value;
    }
    string GetValue()
    {
        return _Value;
    }
    static short length(string word)
    {
        return word.length();
    }
    static short CountWords(string word)
    {
        short pos = 0;
        short counter = 0;
        while ((pos = word.find(" ")) != std::string::npos)
        {
            word.erase(0, pos + 1);
            counter++;
        }
        return ++counter;
    }
    short CountWords()
    {
        return CountWords(_Value);
    }
    static string UpperFirstLetterOfEachWord(string word)
    {
        bool isFirst = true;
        for (int i = 0; i < word.length(); i++)
        {
            if (word[i] != ' ' && isFirst)
            {
                word[i] = toupper(word[i]);
            }
            isFirst = (word[i] == ' ' ? true : false);
        }
        return word;
    }
    void UpperFirstLetterOfEachWord()
    {
        // no need to return value , this function will directly update the object value
        _Value = UpperFirstLetterOfEachWord(_Value);
    }
    static string LowerFirstLetterOfEachWord(string word)
    {
        bool isFirst = true;
        for (int i = 0; i < word.length(); i++)
        {
            if (word[i] == ' ' && isFirst)
            {
                word[i] = tolower(word[i]);
            }
            isFirst = (word[i] == ' ' ? true : false);
        }
        return word;
    }
    void LowerFirstLetterOfEachWord()
    {
        _Value = LowerFirstLetterOfEachWord(_Value);
    }
    static string UpperAllLetters(string word)
    {
        for (auto &&i : word)
        {
            i = toupper(i);
        }
        return word;
    }
    void UpperAllLetters()
    {
        _Value = UpperAllLetters(_Value);
    }
    static string LowerAllLetters(string word)
    {
        for (auto &&i : word)
        {
            i = tolower(i);
        }
        return word;
    }
    void LowerAllLetters()
    {
        _Value = LowerAllLetters(_Value);
    }
    static char invertLetterCase(char c)
    {
        return isupper(c) ? tolower(c) : toupper(c);
    }
    static string invertallLetterCase(string word)
    {
        for (auto &&i : word)
        {
            i = invertLetterCase(i);
        }
        return word;
    }
    void invertallLetterCase()
    {
        _Value = invertallLetterCase(_Value);
    }
    enum enWhatToCount
    {
        SmallLetters = 0,
        CapitalLetters = 1,
        All = 3
    };

    static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
    {

        if (WhatToCount == enWhatToCount::All)
        {
            return S1.length();
        }

        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
        {

            if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
                Counter++;

            if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
                Counter++;
        }

        return Counter;
    }
    static short CountCapitallLetters(string word)
    {
        short counter = 0;
        for (auto &&i : word)
        {
            if (isupper(i))
            {
                counter++;
            }
        }
        return counter;
    }
    short CountCapitallLetters()
    {
        return CountCapitallLetters(_Value);
    }
    static short CountsmallLetters(string word)
    {
        short counter = 0;
        for (auto &&i : word)
        {
            if (islower(i))
            {
                counter++;
            }
        }
        return counter;
    }
    short CountsmallLetters()
    {
        return CountsmallLetters(_Value);
    }
    static short CountSpecificLetter(string word, char c)
    {
        short counter = 0;
        for (auto &&i : word)
        {
            if (i == c)
            {
                counter++;
            }
            else
            {
                if (tolower(i) == tolower(c))
                {
                    counter++;
                }
            }
        }
        return counter;
    }
    short CountSpecificLetter(char c)
    {
        return CountSpecificLetter(_Value, c);
    }
    static bool IsVowel(char Ch1)
    {
        Ch1 = tolower(Ch1);

        return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u'));
    }
    static short CountVowels(string word)
    {
        short counter = 0;
        for (auto &&i : word)
        {
            if (IsVowel(i))
            {
                counter++;
            }
        }
        return counter;
    }
    short CountVowels()
    {
        return CountVowels(_Value);
    }
    static vector<string> Split(string word, string Delim)
    {

        vector<string> vWord;

        short pos = 0;
        string sWord;
        while ((pos = word.find(Delim)) != std::string::npos)
        {
            sWord = word.substr(0, pos);
            vWord.push_back(sWord);
            word.erase(0, pos + Delim.length());
        }
        vWord.push_back(word);
        return vWord;
    }
    vector<string> Split(string Delim)
    {
        return Split(_Value, Delim);
    }
    static string LeftTrim(string word)
    {
        while (!word.empty() && word[0] == ' ')
            word.erase(0, 1);
        return word;
    }
    void LeftTrim()
    {
        _Value = LeftTrim(_Value);
    }
    static string RightTrim(string word)
    {
        while (!word.empty() && word.back() == ' ')
            word.pop_back();
        return word;
    }
    void RightTrim()
    {
        _Value = RightTrim(_Value);
    }
    static string Trim(string word)
    {
        return (LeftTrim(RightTrim(word)));
    }
    void Trim()
    {
        _Value = Trim(_Value);
    }
    static string JoidString(vector<string> words, string Delim)
    {
        string word = "";
        for (auto &&i : words)
        {
            word = word + i + Delim;
        }
        return word.substr(0, word.length() - Delim.length());
    }
    static string ReversWordInString(string word)
    {
        vector<string> vWords;
        vWords = Split(word, " ");
        string revWords = "";
        for (int i = vWords.size() - 1; i >= 0; i--)
        {
            revWords = revWords + vWords[i] + " ";
        }
        return revWords.substr(0, revWords.length() - 1);
    }
    void ReversWordInString()
    {
        _Value = ReversWordInString(_Value);
    }
    static string ReplaceWord(string word, string ToReplace, string ReplaceTo)
    {
        vector<string> vWords;
        vWords = Split(word, " ");
        string repWords = "";
        for (auto &&i : vWords)
        {
            if (i == ToReplace)
            {
                i = ReplaceTo;
            }
            repWords = repWords + i + " ";
        }
        return repWords.substr(0, repWords.length() - 1);
    }
    string ReplaceWord(string ToReplace, string ReplaceTo)
    {
        return ReplaceWord(_Value, ToReplace, ReplaceTo);
    }
    static string RmvPunct(string word)
    {
        string word2 = "";
        for (auto &&i : word)
        {
            if (!ispunct(i))
            {
                word2 += i;
            }
        }
        return word2;
    }
    void RmvPunct()
    {
        _Value = RmvPunct(_Value);
    }
};
