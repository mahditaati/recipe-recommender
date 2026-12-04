#include "MatchRecommender.hpp"
#include "constants.hpp"

using namespace std;

MatchRecommender::MatchRecommender() : Recommender(MatchBasedRecommender) {}

int MatchRecommender::missingIngredientCount(const Recipe &r, const map<string, int> &fridge) const
{
    int missing = 0;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        if (fridge.find(it->first) == fridge.end())
            missing++;
    }

    return missing;
}

vector<Recipe> MatchRecommender::recommend(const vector<Recipe> &recipes,
                                           const map<string, Ingredient> &,
                                           const map<string, int> &fridge) const
{
    vector<Recipe> result = recipes;
    sortRecipes(result, [this, &fridge](const Recipe &r)
                { return missingIngredientCount(r, fridge); });
    return result;
}
