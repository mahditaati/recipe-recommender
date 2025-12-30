#ifndef CUSTOM_RECOMMENDER_HPP
#define CUSTOM_RECOMMENDER_HPP

#include <string>
#include <vector>

using namespace std;

class CustomRecommender
{
public:
    CustomRecommender();
    CustomRecommender(string name, vector<string> ingredients);

    string getName() const;
    vector<string> getIngredients() const;

private:
    string name;
    vector<string> ingredients;
};

#endif