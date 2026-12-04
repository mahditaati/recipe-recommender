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
    auto compare = [&key](const Recipe &a, const Recipe &b)
    {
        int keyA = key(a);
        int keyB = key(b);
        if (keyA != keyB)
            return keyA < keyB;
        return a.getName() > b.getName();
    };

    stable_sort(list.begin(), list.end(), compare);
}
