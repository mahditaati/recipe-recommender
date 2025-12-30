#include "CustomRecommender.hpp"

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