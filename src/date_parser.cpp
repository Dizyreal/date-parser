#include "../include/date_parser.hpp"
#include "../include/util.hpp"
#include <iostream>
#include <cctype>
#include <codecvt>
#include <algorithm>
#include <locale>
#include <cwctype>

using namespace std;

DateParser::DateParser()
{
    russian_months[L"января"] = 1;
    russian_months[L"февраля"] = 2;
    russian_months[L"марта"] = 3;
    russian_months[L"апреля"] = 4;
    russian_months[L"мая"] = 5;
    russian_months[L"июня"] = 6;
    russian_months[L"июля"] = 7;
    russian_months[L"августа"] = 8;
    russian_months[L"сентября"] = 9;
    russian_months[L"октября"] = 10;
    russian_months[L"ноября"] = 11;
    russian_months[L"декабря"] = 12;

    russian_months_short[L"янв"] = 1;
    russian_months_short[L"фев"] = 2;
    russian_months_short[L"мар"] = 3;
    russian_months_short[L"апр"] = 4;
    russian_months_short[L"мая"] = 5;
    russian_months_short[L"июн"] = 6;
    russian_months_short[L"июл"] = 7;
    russian_months_short[L"авг"] = 8;
    russian_months_short[L"сен"] = 9;
    russian_months_short[L"окт"] = 10;
    russian_months_short[L"ноя"] = 11;
    russian_months_short[L"дек"] = 12;

    english_months[L"january"] = 1;
    english_months[L"february"] = 2;
    english_months[L"march"] = 3;
    english_months[L"april"] = 4;
    english_months[L"may"] = 5;
    english_months[L"june"] = 6;
    english_months[L"july"] = 7;
    english_months[L"august"] = 8;
    english_months[L"september"] = 9;
    english_months[L"october"] = 10;
    english_months[L"november"] = 11;
    english_months[L"december"] = 12;

    english_months_short[L"jan"] = 1;
    english_months_short[L"feb"] = 2;
    english_months_short[L"mar"] = 3;
    english_months_short[L"apr"] = 4;
    english_months_short[L"may"] = 5;
    english_months_short[L"jun"] = 6;
    english_months_short[L"jul"] = 7;
    english_months_short[L"aug"] = 8;
    english_months_short[L"sep"] = 9;
    english_months_short[L"oct"] = 10;
    english_months_short[L"nov"] = 11;
    english_months_short[L"dec"] = 12;

    const wstring english_letters = L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const wstring russian_letters = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    all_letters = english_letters + russian_letters;
}
vector<wstring> DateParser::get_triads(const wstring &month)
{
    vector<wstring> triads;
    int size = month.size();

    if (size > 3)
    {
        for (int i = 0; i <= size - 3; i++)
        {
            triads.push_back(month.substr(i, 3));
        }
    }
    else
    {
        triads.push_back(month);
    }
    return triads;
}

wstring DateParser::find_most_probable_month(const wstring &month)
{
    vector<wstring> finding_triads = get_triads(month);
    int current_best_matches = 0;
    wstring current_best_month = L"none";

    for (const auto &[russian_month_name, russian_month_number] : russian_months)
    {
        vector<wstring> russian_month_triads = get_triads(russian_month_name);

        int count_matches = 0;
        for (const auto &f_triad : finding_triads)
        {
            for (const auto &its_triad : russian_month_triads)
            {
                if (f_triad == its_triad)
                {
                    count_matches++;
                    break;
                }
            }
        }
        if (count_matches > current_best_matches)
        {
            current_best_matches = count_matches;
            current_best_month = russian_month_name;
        }
    }

    for (const auto &[english_month_name, english_month_number] : english_months)
    {
        vector<wstring> english_month_triads = get_triads(english_month_name);

        int count_matches = 0;
        for (const auto &f_triad : finding_triads)
        {
            for (const auto &its_triad : english_month_triads)
            {
                if (f_triad == its_triad)
                {
                    count_matches++;
                    break;
                }
            }
        }
        if (count_matches > current_best_matches)
        {
            current_best_matches = count_matches;
            current_best_month = english_month_name;
        }
    }

    if (current_best_month != L"none")
    {
        return current_best_month;
    }
    else
    {
        return L"";
    }
}

bool DateParser::is_numeric_date(const wstring &str)
{
    int digit_count = 0;
    int letter_count = 0;

    for (wchar_t c : str)
    {
        if (iswdigit(c))
        {
            digit_count++;
        }
        else if (all_letters.find(c) != wstring::npos)
        {
            letter_count++;
        }
    }

    // if (letter_count > 0)
    // {
    //     return false;
    // }

    return digit_count >= 6;
}

bool DateParser::is_text_date(const wstring &str)
{
    bool has_letters = false;
    for (wchar_t c : str)
    {
        if (all_letters.find(c) != wstring::npos)
        {
            has_letters = true;
            break;
        }
    }

    if (!has_letters)
    {
        return false;
    }

    wstring find_month = find_most_probable_month(str);
    if (find_month != L"")
    {
        return true;
    }

    return false;
}

int DateParser::month_name_to_number(const wstring &month_str)
{
    wstring lower_month = month_str;

    for (int i = 0; i < lower_month.length(); i++)
    {
        lower_month[i] = towlower(lower_month[i]);
    }

    if (russian_months.find(lower_month) != russian_months.end())
    {
        return russian_months[lower_month];
    }

    if (english_months.find(lower_month) != english_months.end())
    {
        return english_months[lower_month];
    }

    if (russian_months_short.find(lower_month) != russian_months_short.end())
    {
        return russian_months_short[lower_month];
    }

    if (english_months_short.find(lower_month) != english_months_short.end())
    {
        return english_months_short[lower_month];
    }

    return -1;
}

bool DateParser::is_valid_day(int day, int month, int year)
{
    if (month < 1 || month > 12)
        return false;
    if (day < 1)
        return false;

    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool is_leap = false;
    if (year % 4 == 0)
    {
        if (year % 100 != 0)
        {
            is_leap = true;
        }
        else if (year % 400 == 0)
        {
            is_leap = true;
        }
    }
    if (month == 2 && is_leap)
    {
        days_in_month[1] = 29;
    }

    return day <= days_in_month[month - 1];
}

wstring DateParser::convert(const wstring &date_str, const wstring &target_format, wstring &error)
{
    error = L"";

    int day = 0, month = 0, year = 0;

    if (is_text_date(date_str))
    {
        vector<wstring> parts = split(date_str, L' ');

        if (parts.size() != 3)
        {
            error = L"Invalid split: Text date should have day, month and year splitted by the space";
            return L"";
        }
        day = stoi(parts[0]);
        month = month_name_to_number(parts[1]);
        if (month == -1)
        {
            error = L"Unknown month: " + parts[1];
            return L"";
        }
        year = stoi(parts[2]);

        if (!is_valid_day(day, month, year))
        {
            error = L"Invalid date: day " + parts[0] + L" does not exist in " + parts[1];
            return L"";
        }
    }
    else if (is_numeric_date(date_str))
    {
        wstring clean_date;
        for (wchar_t c : date_str)
        {
            if (all_letters.find(c) == wstring::npos)
            {
                clean_date += c;
            }
        }

        if (clean_date.empty())
        {
            error = L"No numeric characters found";
            return L"";
        }

        vector<wchar_t> separators;
        for (wchar_t c : clean_date)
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

        vector<wstring> separators_str;
        for (wchar_t sep : separators)
        {
            separators_str.push_back(wstring(1, sep));
        }

        wstring date_single_separator = batch_replace(clean_date, separators_str, L".");
        vector<wstring> parts = split(date_single_separator, L'.');

        if (parts.size() != 3)
        {
            error = L"Invalid split: numeric date should have 3 parts";
            return L"";
        }

        int first_part = stoi(parts[0]);
        int second_part = stoi(parts[1]);
        int third_part = stoi(parts[2]);

        if (third_part >= 1000 && third_part <= 9999)
        {
            year = third_part;

            if (first_part >= 1 && first_part <= 31 && second_part >= 1 && second_part <= 12)
            {
                if (first_part > 12 && second_part <= 12)
                {
                    day = first_part;
                    month = second_part;
                }
                else if (second_part > 12 && first_part <= 12)
                {
                    day = second_part;
                    month = first_part;
                }
                else
                {
                    day = first_part;
                    month = second_part;
                }
            }
            else if (first_part >= 1 && first_part <= 12 && second_part >= 1 && second_part <= 31)
            {
                if (second_part > 12)
                {
                    day = second_part;
                    month = first_part;
                }
                else
                {
                    day = first_part;
                    month = second_part;
                }
            }
            else if (first_part > 31)
            {
                day = second_part;
                month = first_part;
            }
            else if (second_part > 31)
            {
                day = first_part;
                month = second_part;
            }
            else
            {
                error = L"Invalid numeric date components";
                return L"";
            }
        }
        else if (first_part >= 1000 && first_part <= 9999)
        {
            year = first_part;

            if (second_part >= 1 && second_part <= 12 && third_part >= 1 && third_part <= 31)
            {
                month = second_part;
                day = third_part;
            }
            else
            {
                error = L"Invalid numeric date components";
                return L"";
            }
        }
        else
        {
            year = third_part + 2000;

            if (first_part >= 1 && first_part <= 31 && second_part >= 1 && second_part <= 12)
            {
                if (first_part > 12 && second_part <= 12)
                {
                    day = first_part;
                    month = second_part;
                }
                else if (second_part > 12 && first_part <= 12)
                {
                    day = second_part;
                    month = first_part;
                }
                else
                {
                    day = first_part;
                    month = second_part;
                }
            }
            else if (first_part >= 1 && first_part <= 12 && second_part >= 1 && second_part <= 31)
            {
                if (second_part > 12)
                {
                    day = second_part;
                    month = first_part;
                }
                else
                {
                    day = first_part;
                    month = second_part;
                }
            }
            else
            {
                error = L"Invalid numeric date components";
                return L"";
            }
        }

        if (!is_valid_day(day, month, year))
        {
            error = L"Invalid date: " + date_str;
            return L"";
        }
    }
    else
    {
        error = L"Unknown date format";
        return L"";
    }

    if (target_format == L"iso")
    {
        wstring result;

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);
        result += L"-";

        if (month < 10)
            result += L"0";
        result += to_wstring(month);
        result += L"-";

        if (day < 10)
            result += L"0";
        result += to_wstring(day);

        return result;
    }
    else if (target_format == L"ru")
    {
        wstring result;

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L".";

        if (month < 10)
            result += L"0";
        result += to_wstring(month);
        result += L".";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }
    else if (target_format == L"en")
    {
        wstring result;

        if (month < 10)
            result += L"0";
        result += to_wstring(month);
        result += L".";

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L".";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }
    else if (target_format == L"en_long")
    {
        wstring result;

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L" ";

        bool found = false;
        for (const auto &[english_month_name, english_month_number] : english_months)
        {
            if (english_month_number == month)
            {
                result += english_month_name;
                found = true;
                break;
            }
        }
        if (!found)
        {
            result += L"unknown";
        }
        result += L" ";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }
    else if (target_format == L"en_short")
    {
        wstring result;

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L" ";

        bool found = false;
        for (const auto &[english_month_name, english_month_number] : english_months_short)
        {
            if (english_month_number == month)
            {
                result += english_month_name;
                found = true;
                break;
            }
        }
        if (!found)
        {
            result += L"unknown";
        }
        result += L" ";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }
    else if (target_format == L"ru_long")
    {
        wstring result;

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L" ";

        bool found = false;
        for (const auto &[russian_month_name, russian_month_number] : russian_months)
        {
            if (russian_month_number == month)
            {
                result += russian_month_name;
                found = true;
                break;
            }
        }
        if (!found)
        {
            result += L"unknown";
        }
        result += L" ";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }
    else if (target_format == L"ru_short")
    {
        wstring result;

        if (day < 10)
            result += L"0";
        result += to_wstring(day);
        result += L" ";

        bool found = false;
        for (const auto &[russian_month_name, russian_month_number] : russian_months_short)
        {
            if (russian_month_number == month)
            {
                result += russian_month_name;
                found = true;
                break;
            }
        }
        if (!found)
        {
            result += L"unknown";
        }
        result += L" ";

        if (year < 1000)
            result += L"0";
        if (year < 100)
            result += L"0";
        if (year < 10)
            result += L"0";
        result += to_wstring(year);

        return result;
    }

    error = L"Target format not supported";
    return L"";
}