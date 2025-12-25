#include "Utils.hpp"

vector<string> split(string s, char delimiter)
{
    vector<string> parts;
    string temp = "";
    for (char c : s)
    {
        if (c == delimiter)
        {
            parts.push_back(temp);
            temp = "";
        }
        else
        {
            temp += c;
        }
    }
    parts.push_back(temp);
    return parts;
}

map<string, int> parseIngredientsString(string s)
{
    map<string, int> result;
    vector<string> items = split(s, ';');

    for (string item : items)
    {
        vector<string> p = split(item, ':');
        result[p[0]] = stoi(p[1]);
    }

    return result;
}
