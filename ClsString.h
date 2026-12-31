#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
class clsString
{
private:
    string _Value;
    enum enWhatToCount
    {
        SmallLeters = 0,
        CapitalLetters = 1,
        All = 2
    };

public:
    clsString() { _Value = " "; }
    clsString(string Value)
    {
        _Value = Value;
    }
    string Value()
    {
        return _Value;
    }
    void SetValue(string Value)
    {
        _Value = Value;
    }
    static string ReadString(string Message)
    {
        string Str;
        cout << Message << endl;
        getline(cin, Str);
        return Str;
    }
    static void PrintFirstLetterFromAllWords(string Str)
    {
        cout << "First letter from all words in your text: " << endl;
        bool isFirstLetter = true;
        for (int i = 0; i < Str.length(); i++)
        {
            if (Str[i] != ' ' && isFirstLetter)
            {
                cout << Str[i] << endl;
            }
            isFirstLetter = (Str[i] == ' ' ? true : false);
        }
    }
    void PrintFirstLetterFromAllWords()
    {
        PrintFirstLetterFromAllWords(_Value);
    }
    static string UpperFirstFromAllWords(string &Str)
    {
        bool isFirstLetter = true;
        for (int i = 0; i < Str.length(); i++)
        {
            if (Str[i] != ' ' && isFirstLetter)
            {
                Str[i] = tolower(Str[i]);
            }
            isFirstLetter = (Str[i] == ' ' ? true : false);
        }
        return Str;
    }
    string UpperFirstFromAllWords()
    {
        return UpperFirstFromAllWords(_Value);
    }
    static string UpperAllString(string Str)
    {
        for (int i = 0; i < Str.length(); i++)
        {

            Str[i] = toupper(Str[i]);
        }

        return Str;
    }
    string UpperAllString()
    {
        return UpperAllString(_Value);
    }
    static string LowerAllString(string Str)
    {
        for (int i = 0; i < Str.length(); i++)
        {

            Str[i] = tolower(Str[i]);
        }
        return Str;
    }
    string LowerAllString()
    {
        return LowerAllString(_Value);
    }
    static char invertedCharCase(char ch)
    {
        return (isupper(int(ch)) ? tolower(ch) : toupper(ch));
    }
    static string invertedAllStringCase(string &S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            S1[i] = invertedCharCase(S1[i]);
        }

        return S1;
    }
    string invertedAllStringCase()
    {
        return invertedAllStringCase(_Value);
    }
    static int countCapitalLetters(string &S1)
    {
        int countCapital = 0;
        for (int i = 0; i < S1.length(); i++)
        {
            if (isupper(S1[i]))
            {
                countCapital++;
            }
        }
        return countCapital;
    }
    int countCapitalLetters()
    {
        return countCapitalLetters(_Value);
    }
    static int countSmallLetters(string &S1)
    {
        int countSmall = 0;
        for (int i = 0; i < S1.length(); i++)
        {
            if (islower(S1[i]))
            {
                countSmall++;
            }
        }
        return countSmall;
    }
    int countSmallLetters()
    {
        return countSmallLetters(_Value);
    }
    static int countLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
    {
        if (WhatToCount == enWhatToCount::All)
        {
            return S1.length();
        }
        int count = 0;
        for (int i = 0; i < S1.length(); i++)
        {
            if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
            {
                count++;
            }
            if (WhatToCount == enWhatToCount::SmallLeters && islower(S1[i]))
            {
                count++;
            }
        }
        return count;
    }
    int countLetters(enWhatToCount WhatToCount = enWhatToCount::All)
    {
        return countLetters(_Value, WhatToCount);
    }
    static int CountLetter(string S1, char ch, bool MatchCase = true)
    {
        int count = 0;
        for (int i = 0; i < S1.length(); i++)
        {
            if (MatchCase == true && S1[i] == ch)
            {
                count++;
            }
            if (MatchCase == false && tolower(S1[i]) == tolower(ch))
            {
                count++;
            }
        }
        return count;
    }
    int CountLetter(char ch, bool MatchCase = true)
    {
        return CountLetter(_Value, ch, MatchCase);
    }
    static char ReadChar(string Message)
    {
        char ch;
        cout << Message << endl;
        cin >> ch;
        return ch;
    }
    static bool IsVowel(char C1)
    {
        C1 = tolower(C1);
        return ((C1 == 'a') || (C1 == 'e') || (C1 == 'i') || (C1 == 'o') || (C1 == 'u'));
    }
    static int countvowels(string S1)
    {
        short count = 0;
        for (int i = 0; i < S1.length(); i++)
        {
            if (IsVowel(S1[i]))
            {
                count++;
            }
        }
        return count;
    }
    int countvowels()
    {
        return countvowels(_Value);
    }
    static void PrintAllvowelsinString(string S1)
    {
        cout << "All vowels in This String:" << endl;
        for (int i = 0; i < S1.length(); i++)
        {
            if (IsVowel(S1[i]))
            {
                cout << S1[i] << "  ";
            }
        }
        cout << endl;
    }
    void PrintAllvowelsinString()
    {
        return PrintAllvowelsinString(_Value);
    }
    static void PrintAllWordsOfStrings(string S1, string delim = " ")
    {

        int pos = 0;
        string sWord;
        while ((pos = S1.find(delim)) != string::npos)
        {
            sWord = S1.substr(0, pos);
            if (sWord != "")
            {
                cout << sWord << endl;
            }

            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            cout << S1 << endl;
        }
    }
    void PrintAllWordsOfStrings(string Delim = " ")
    {
        PrintAllWordsOfStrings(_Value, Delim);
    }
    static short countWordsOnString(string S1, string delim)
    {
        short count = 0;
        int pos = 0;
        string sWord;
        while ((pos = S1.find(delim)) != string::npos)
        {
            sWord = S1.substr(0, pos);
            if (sWord != "")
            {
                count++;
            }

            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            count++;
        }
        return count;
    }
    short countWordsOnString(string Delim)
    {
        return countWordsOnString(_Value, Delim);
    }
    static vector<string> FillvectorsWithStringWords(string S1, string delim)
    {
        std::vector<string> vWords;
        int pos = 0;
        string sWord = "";
        while ((pos = S1.find(delim)) != string::npos)
        {
            sWord = S1.substr(0, pos);
            vWords.push_back(sWord);

            S1.erase(0, pos + delim.length());
        }
        if (S1 != "")
        {
            vWords.push_back(S1);
        }
        return vWords;
    }
    vector<string> FillvectorsWithStringWords(string Delim)
    {
        return FillvectorsWithStringWords(_Value, Delim);
    }
    static string TrimLeft(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ')
            {
                return S1.substr(i, S1.length() - 1);
            }
        }
        return " ";
    }
    string TrimLeft()
    {
        return TrimLeft(_Value);
    }
    static string TrimRight(string S1)
    {

        for (int i = S1.length() - 1; i >= 0; i--)
        {
            if (S1[i] != ' ')
            {
                return S1.substr(0, i + 1);
            }
        }
        return " ";
    }
    string TrimRight()
    {
        return TrimRight(_Value);
    }
    static string Trim(string &S1)
    {
        return TrimLeft(TrimRight(S1));
    }
    string Trim()
    {
        return Trim(_Value);
    }
    static string JoinString(std::vector<string> Vtokens, string Delim, string &S1)
    {
        for (string &i : Vtokens)
        {
            S1.append(i);
            S1.append(Delim);
        }
        return S1.substr(0, S1.length() - Delim.length());
    }
    string JoinString(std::vector<string> Vtokens, string Delim)
    {
        return JoinString(Vtokens, Delim, _Value);
    }
    static string JoinStringusingArray(string arrtokens[], string Delim, int arrlenght, string &S1)
    {
        for (int i = 0; i < arrlenght; i++)
        {
            S1.append(arrtokens[i]);
            if (i < arrlenght - 1)
            {
                S1.append(Delim);
            }
        }
        return S1;
    }
    string JoinStringusingArray(string arrtokens[], string Delim, int arrlenght)
    {
        return JoinStringusingArray(arrtokens, Delim, arrlenght, _Value);
    }
    static string ReverseWordsInString(string S1, string Delim)
    {
        std::vector<string> ReverseWords = FillvectorsWithStringWords(S1, Delim);
        std::vector<string>::iterator iter = ReverseWords.end();
        string S2 = "";
        while (iter != ReverseWords.begin())
        {
            iter--;
            S2 += *iter + Delim;
        }

        return S2;
    }
    string ReverseWordsInString(string Delim)
    {
        return ReverseWordsInString(_Value, Delim);
    }
    static string ReplaceWord(string S1, string wordToreplace, string newWord)
    {
        int pos = 0;
        while ((pos = S1.find(wordToreplace)) != std::string::npos)
        {
            S1.replace(pos, wordToreplace.length(), newWord);
        }

        return S1;
    }
    string ReplaceWord(string wordToreplace, string newWord)
    {
        return ReplaceWord(_Value, wordToreplace, newWord);
    }
    static string ReplaceWordv2(string &S1, string wordToreplace, string newWord, bool MatchCase = false)
    {
        std::vector<string> vWords = FillvectorsWithStringWords(S1, " ");
        for (string &s : vWords)
        {
            if (MatchCase)
            {
                if (s == wordToreplace)
                {
                    s = newWord;
                }
            }
            else
            {
                if (LowerAllString(s) == LowerAllString(wordToreplace))
                {
                    s = newWord;
                }
            }
        }
        return JoinString(vWords, " ", S1);
    }
    string ReplaceWordv2(string wordToreplace, string newWord, bool MatchCase = false)
    {
        return ReplaceWordv2(_Value, wordToreplace, newWord, MatchCase);
    }
    static string RemovePunctfromString(string S1)
    {
        string S2 = "";
        for (int i = 0; i < S1.length(); i++)
        {
            if (!ispunct(S1[i]))
            {
                S2 += S1[i];
            }
        }
        return S2;
    }
    string RemovePunctfromString()
    {
        return clsString::RemovePunctfromString(_Value);
    }
};