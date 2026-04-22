#ifndef DATE_PARSER_HPP
#define DATE_PARSER_HPP

#include <string>
#include <vector>
#include <map>

using namespace std;

class DateParser
{
public:
    DateParser();

    vector<wstring> get_triads(const wstring &month);
    wstring find_most_probable_month(const wstring &month);
    bool is_numeric_date(const wstring &str);
    bool is_text_date(const wstring &str);
    int month_name_to_number(const wstring &month_str);
    bool is_valid_day(int day, int month, int year);
    wstring convert(const wstring &date_str, const wstring &target_format, wstring &error);

private:
    map<wstring, int> russian_months;
    map<wstring, int> russian_months_short;
    map<wstring, int> english_months;
    map<wstring, int> english_months_short;
    wstring all_letters;
};

#endif