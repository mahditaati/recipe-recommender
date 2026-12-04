#include "CustomRecommender.hpp"

using namespace std;

CustomRecommender::CustomRecommender(string name, vector<string> ingredients) : Recommender(name)
{
    this->ingredients = ingredients;
}

vector<string> CustomRecommender::getIngredients() const { return ingredients; }

int CustomRecommender::matchScore(const Recipe &r) const
{
    int score = 0;
    map<string, int> ings = r.getIngredients();

    for (const string &ing : ingredients)
    {
        if (ings.find(ing) != ings.end())
            score++;
    }
    return score;
}

vector<Recipe> CustomRecommender::recommend(const vector<Recipe> &recipes,
                                            const map<string, Ingredient> &,
                                            const map<string, int> &) const
{
    vector<Recipe> result;
    for (const Recipe &r : recipes)
    {
        if (matchScore(r) > 0)
            result.push_back(r);
    }

    sortRecipes(result, [this](const Recipe &r)
                { return -matchScore(r); });
    return result;
}
