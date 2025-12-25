#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>
#include <map>

using namespace std;

vector<string> split(string s, char delimiter);
map<string,int> parseIngredientsString(string s);

#endif
