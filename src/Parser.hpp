#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <map>
#include <vector>
#include "Command.hpp"

class Parser
{
public:
    static bool parseLine(std::string line, Command &cmd);

private:
    static std::string trim(std::string s);
    static std::vector<std::string> tokenize(std::string s, bool &ok);
    static std::map<std::string, std::string> parseArgs(const std::vector<std::string> &tokens, int startIndex, bool &ok);
};

#endif
