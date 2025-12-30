#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <map>
#include <vector>
#include "Command.hpp"

using namespace std;

class Parser
{
public:
    static bool parseLine(string line, Command &cmd);

private:
    static string trim(string s);
    static vector<string> tokenize(string s, bool &ok);
    static map<string, string> parseArgs(const vector<string> &tokens, int startIndex, bool &ok);
};

#endif
