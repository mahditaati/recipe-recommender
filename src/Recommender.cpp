#include "Recommender.hpp"
#include <algorithm>

using namespace std;

Recommender::Recommender(string name)
{
    this->name = name;
}

string Recommender::getName() const { return name; }

void Recommender::sortRecipes(vector<Recipe> &list, const function<int(const Recipe &)> &key)
{
    // lower key first; on equal keys, names in descending order
    stable_sort(list.begin(), list.end(), [&key](const Recipe &a, const Recipe &b)
                {
                    int ka = key(a);
                    int kb = key(b);
                    if (ka != kb)
                        return ka < kb;
                    return a.getName() > b.getName(); });
}
