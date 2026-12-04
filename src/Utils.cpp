#include "Utils.hpp"

using namespace std;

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
