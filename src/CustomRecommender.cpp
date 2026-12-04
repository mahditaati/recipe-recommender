#include "CustomRecommender.hpp"

using namespace std;

CustomRecommender::CustomRecommender()
{
    name = "";
}

CustomRecommender::CustomRecommender(string name, vector<string> ingredients)
{
    this->name = name;
    this->ingredients = ingredients;
}

string CustomRecommender::getName() const { return name; }
vector<string> CustomRecommender::getIngredients() const { return ingredients; }