#include <iostream>
#include <string>
#include <filesystem>
#include <windows.h>
#include <fstream>
#include <vector>
#include "../include/json.hpp"
#include "../include/date_parser.hpp"
#include "../include/util.hpp"
#include <io.h>
#include <fcntl.h>

using json = nlohmann::json;
using namespace std;

int main(int argc, char **argv)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    _setmode(_fileno(stdout), _O_U16TEXT);

    string mode = "iso";
    string output = "output.json";
    bool skip_print = false;
    string input;

    for (int i = 1; i < argc; i++)
    {
        string arg = argv[i];

        if (arg == "--to" && i + 1 < argc)
        {
            mode = argv[i + 1];
            i++;
        }
        else if (arg == "--input" && i + 1 < argc)
        {
            input = argv[i + 1];
            i++;
        }
        else if (arg == "--output" && i + 1 < argc)
        {
            output = argv[i + 1];
            i++;
        }
        else if (arg == "--skip_print")
        {
            skip_print = true;
        }
    }

    if (input.empty())
    {
        wcout << L"Error: --input argument is required!\n";
        wcout << L"Example: " << string_to_wstring(argv[0]) << L" --input dates.json --output result.json\n";
        return 0;
    }

    DateParser parser;
    vector<json> results;

    if (filesystem::exists(input) && filesystem::is_regular_file(input))
    {
        ifstream file(input);

        if (!file.is_open())
        {
            wcout << L"Error: unable to open file " << string_to_wstring(input) << endl;
            return 0;
        }

        json input_data;
        try
        {
            file >> input_data;
        }
        catch (const json::parse_error &e)
        {
            wcout << L"JSON parsing error: " << string_to_wstring(e.what()) << endl;
            return 0;
        }

        if (input_data.is_array())
        {
            for (int i = 0; i < input_data.size(); i++)
            {
                json item = input_data[i];
                json result;

                string raw_date = item["raw_date"];

                wstring error_wstr;
                wstring converted_wstr = parser.convert(string_to_wstring(raw_date), string_to_wstring(mode), error_wstr);
                string converted = wstring_to_string(converted_wstr);
                string error = wstring_to_string(error_wstr);

                result["raw_date"] = raw_date;

                if (error.empty() && !converted.empty())
                {
                    result["converted_date"] = converted;
                    result["status"] = "success";
                    result["error"] = nullptr;
                }
                else
                {
                    result["converted_date"] = nullptr;
                    result["status"] = "error";
                    result["error"] = error;
                }

                results.push_back(result);
            }
        }
        else if (input_data.is_object())
        {
            json result;
            if (input_data.contains("raw_date"))
            {
                string raw_date = input_data["raw_date"];

                wstring error_wstr;
                wstring converted_wstr = parser.convert(string_to_wstring(raw_date), string_to_wstring(mode), error_wstr);
                string converted = wstring_to_string(converted_wstr);
                string error = wstring_to_string(error_wstr);

                result["raw_date"] = raw_date;

                if (error.empty() && !converted.empty())
                {
                    result["converted_date"] = converted;
                    result["status"] = "success";
                    result["error"] = nullptr;
                }
                else
                {
                    result["converted_date"] = nullptr;
                    result["status"] = "error";
                    result["error"] = error;
                }

                results.push_back(result);
            }
        }
        else
        {
            wstring error_wstr;
            wstring converted_wstr = parser.convert(string_to_wstring(input), string_to_wstring(mode), error_wstr);
            string converted = wstring_to_string(converted_wstr);
            string error = wstring_to_string(error_wstr);

            json result;
            result["raw_date"] = input;

            if (error.empty() && !converted.empty())
            {
                result["converted_date"] = converted;
                result["status"] = "success";
                result["error"] = nullptr;
            }
            else
            {
                result["converted_date"] = nullptr;
                result["status"] = "error";
                result["error"] = error;
            }

            results.push_back(result);
        }
    }
    else
    {
        wstring error_wstr;
        wstring converted_wstr = parser.convert(string_to_wstring(input), string_to_wstring(mode), error_wstr);
        string converted = wstring_to_string(converted_wstr);
        string error = wstring_to_string(error_wstr);

        json result;
        result["raw_date"] = input;

        if (error.empty() && !converted.empty())
        {
            result["converted_date"] = converted;
            result["status"] = "success";
            result["error"] = nullptr;
        }
        else
        {
            result["converted_date"] = nullptr;
            result["status"] = "error";
            result["error"] = error;
        }
        results.push_back(result);
    }

    if (!results.empty())
    {
        ofstream out_file(output);
        if (out_file.is_open())
        {
            out_file << json(results).dump(4);
            out_file.close();

            int success = 0, errors = 0;
            for (int i = 0; i < results.size(); i++)
            {
                if (results[i]["status"] == "success")
                    success++;
                else
                    errors++;
            }

            if (!skip_print)
            {
                for (json result : results)
                {
                    wcout << wstring(25, L'=') << endl;
                    if (result["error"] != nullptr)
                    {
                        wcout << L"raw_date: " << string_to_wstring(result["raw_date"]) << endl;
                        wcout << L"error: " << string_to_wstring(result["error"]) << endl;
                        wcout << L"status: " << string_to_wstring(result["status"]) << endl;
                    }
                    else
                    {
                        wcout << L"raw_date: " << string_to_wstring(result["raw_date"]) << endl;
                        wcout << L"converted_date: " << string_to_wstring(result["converted_date"]) << endl;
                        wcout << L"status: " << string_to_wstring(result["status"]) << endl;
                    }
                    wcout << wstring(25, L'=') << endl;
                    wcout << endl;
                }
            }
            wcout << L"Successful: " << success << L", Errors: " << errors << endl;
        }
        else
        {
            wcout << L"Error: Unable to write output file: " << string_to_wstring(output) << endl;
            return 0;
        }
    }
    else
    {
        wcout << L"No results to save" << endl;
        return 0;
    }

    return 0;
}