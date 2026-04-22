#include <iostream>
#include <string>
#include <vector>
#include <cwctype>
#include <codecvt>
#include <locale>
#include <algorithm>

using namespace std;

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

wstring string_to_wstring(const string &str)
{
    if (str.empty())
        return wstring();

    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.from_bytes(str);
}

string wstring_to_string(const wstring &wstr)
{
    if (wstr.empty())
        return string();

    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.to_bytes(wstr);
}

vector<wstring> split(const wstring &str, wchar_t delimiter)
{
    vector<wstring> parts;
    wstring current = L"";

    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == delimiter)
        {
            if (current != L"")
            {
                parts.push_back(current);
                current = L"";
            }
        }
        else
        {
            current += str[i];
        }
    }

    if (current != L"")
    {
        parts.push_back(current);
    }

    return parts;
}

wstring batch_replace(const wstring &str, const vector<wstring> &targets, const wstring &replacer)
{
    wstring result = str;
    for (const wstring &target : targets)
    {
        if (target.empty())
            continue;
        size_t pos = 0;
        while ((pos = result.find(target, pos)) != wstring::npos)
        {
            result.replace(pos, target.length(), replacer);
            pos += replacer.length();
        }
    }
    return result;
}

vector<wchar_t> get_separators(const wstring &wstr)
{
    vector<wchar_t> separators;

    for (wchar_t c : wstr)
    {
        if (!iswdigit(c))
        {
            bool found = false;
            for (wchar_t sep : separators)
            {
                if (sep == c)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                separators.push_back(c);
            }
        }
    }

    return separators;
}