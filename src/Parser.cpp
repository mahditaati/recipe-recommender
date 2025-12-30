#include "Parser.hpp"

string Parser::trim(string s)
{
    int start = 0;
    while (start < (int)s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r'))
        start++;

    int end = (int)s.size() - 1;
    while (end >= 0 && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r'))
        end--;

    if (end < start)
        return "";
    return s.substr(start, end - start + 1);
}

vector<string> Parser::tokenize(string s, bool &ok)
{
    vector<string> tokens;
    ok = true;

    s = trim(s);
    if (s == "")
        return tokens;

    string cur = "";
    bool inQuote = false;

    for (int i = 0; i < (int)s.size(); i++)
    {
        char c = s[i];

        if (c == '"')
        {
            inQuote = !inQuote;
            cur += c;
        }
        else if (!inQuote && (c == ' ' || c == '\t'))
        {
            if (cur != "")
            {
                tokens.push_back(cur);
                cur = "";
            }
        }
        else
        {
            cur += c;
        }
    }

    if (inQuote)
    {
        ok = false;
        return vector<string>();
    }

    if (cur != "")
        tokens.push_back(cur);

    return tokens;
}

map<string, string> Parser::parseArgs(const vector<string> &tokens, int startIndex, bool &ok)
{
    map<string, string> args;
    ok = true;

    if (startIndex >= (int)tokens.size())
        return args;

    if (((int)tokens.size() - startIndex) % 2 != 0)
    {
        ok = false;
        return map<string, string>();
    }

    for (int i = startIndex; i < (int)tokens.size(); i += 2)
    {
        string key = trim(tokens[i]);
        string value = trim(tokens[i + 1]);

        if (key == "" || value == "")
        {
            ok = false;
            return map<string, string>();
        }

        args[key] = value;
    }

    return args;
}

bool Parser::parseLine(string line, Command &cmd)
{
    bool ok;
    vector<string> tokens = tokenize(line, ok);
    if (!ok)
        return false;

    if (tokens.size() < 3)
        return false;

    int qIndex = -1;
    for (int i = 0; i < (int)tokens.size(); i++)
    {
        if (tokens[i] == "?")
        {
            qIndex = i;
            break;
        }
    }

    if (qIndex == -1)
        return false;
    if (qIndex < 2)
        return false;

    string method = tokens[0];
    string name = tokens[1];

    bool argsOk;
    map<string, string> args;

    if (name == "suggestion")
    {
        if (qIndex + 1 >= (int)tokens.size())
            return false;

        string action = tokens[qIndex + 1];
        args[action] = "1";

        args = parseArgs(tokens, qIndex + 2, argsOk);
        if (!argsOk)
            return false;

        args[action] = "1";
    }
    else
    {
        args = parseArgs(tokens, qIndex + 1, argsOk);
        if (!argsOk)
            return false;
    }

    cmd = Command(method, name, args);
    return true;
}
