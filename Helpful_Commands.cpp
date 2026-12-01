#include <vector>
#include <cctype>
#include <string>
#include <iostream>
#include <regex>
using namespace std;

vector<float> stripNumsFloat(string inputString)
{
    vector<float> strippedNums;
    string nextNumString;
    bool onNumber = false;

    for(int i = 0; i < inputString.size();i++)
    {
        char currentChar = inputString[i];
        if(isdigit(currentChar) || currentChar == '-')
        {
            nextNumString +=currentChar;
            onNumber = true;
            if(i < inputString.size() - 1)
            {
                continue;
            }
        }
        if(onNumber) //end of number
        {
            strippedNums.push_back(stof(nextNumString));
            nextNumString = "";
            onNumber = false;
        }
    }
    return strippedNums;
}

vector<int> stripNumsInt(string inputString)
{
    vector<int> strippedNums;
    string nextNumString;
    bool onNumber = false;

    for(int i = 0; i < inputString.size();i++)
    {
        char currentChar = inputString[i];
        if(isdigit(currentChar))
        {
            nextNumString +=currentChar;
            onNumber = true;
            if(i < inputString.size() - 1)
            {
                continue;
            }
        }
        if(onNumber) //end of number
        {
            strippedNums.push_back(atoi(nextNumString.c_str()));
            nextNumString = "";
            onNumber = false;
        }
    }
    return strippedNums;
}

vector<int> stripDigits(string line)
{
    vector<int> digits;
    for(char chara : line)
    {
        int num = chara - '0';
        if(num >= 0 && num <= 9)digits.push_back(num);
    }
    return digits;
}

vector<long long> stripNumsLong(string inputString)
{
    vector<long long> strippedNums;
    string nextNumString;
    bool onNumber = false;

    for(int i = 0; i < inputString.size();i++)
    {
        char currentChar = inputString[i];
        if(isdigit(currentChar))
        {
            nextNumString +=currentChar;
            onNumber = true;
            if(i < inputString.size() - 1)
            {
                continue;
            }
        }
        if(onNumber) //end of number
        {
            strippedNums.push_back(stoll(nextNumString));
            nextNumString = "";
            onNumber = false;
        }
    }
    return strippedNums;
}

vector<char> stripChars(string inputString)
{
    vector<char> strippedChars;
    for(int i = 0; i < inputString.size();i++)
    {
        char currentChar = inputString[i];
        if(!isspace(currentChar))
        {
            strippedChars.push_back(currentChar);
        }
    }
    return strippedChars;
}

vector<string> stripWords(string inputString)
{
    vector<string> strippedWords;
    string nextWordString;
    bool onWord = false;

    for(int i = 0; i < inputString.size();i++)
    {
        char currentChar = inputString[i];
        if(!isspace(currentChar))
        {
            nextWordString +=currentChar;
            onWord = true;
            if(i < inputString.size() - 1)
            {
                continue;
            }
        }
        if(onWord) //end of number
        {
            strippedWords.push_back(nextWordString);
            nextWordString = "";
            onWord = false;
        }
    }
    return strippedWords;
}

vector<vector<string>> stripParagraphs(vector<string> lines)
{
    vector<vector<string>> strippedParas;
    vector<string> nextParagraph;
    bool onParagraph = false;

    for(int i = 0; i < lines.size();i++)
    {
        string currentLine = lines[i];
        if(currentLine != "")
        {
            nextParagraph.push_back(currentLine);
            onParagraph = true;
            if(i < lines.size() - 1)
            {
                continue;
            }
        }
        if(onParagraph) //end of lines
        {
            strippedParas.push_back(nextParagraph);
            nextParagraph = {};
            onParagraph = false;
        }
    }
    return strippedParas;
}

string getFirstMatch(string&  str, regex&   expression)
{
    smatch match;
    if(regex_search(str, match, expression))string(match.str(0));
    return "";
}


// int main(){
//     string stringWithNums;
//     getline(cin,stringWithNums);
//     cout << stringWithNums;
//     vector<float> nums = stripNums(stringWithNums)[0];
//     return 0;
// }