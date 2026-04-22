#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>
#include <set>
#include <locale>
#include <codecvt>

using namespace std;

bool is_digit(char c);

wstring string_to_wstring(const string &str);
string wstring_to_string(const wstring &wstr);

vector<wstring> split(const wstring &str, wchar_t delimiter);
wstring batch_replace(const wstring &str, const vector<wstring> &targets, const wstring &replacer);
std::vector<wchar_t> get_separators(const std::wstring &wstr);

#endif