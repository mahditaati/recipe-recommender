#include "MatchRecommender.hpp"
#include "constants.hpp"

using namespace std;

MatchRecommender::MatchRecommender() : Recommender(MatchBasedRecommender) {}

int MatchRecommender::missingIngredientCount(const Recipe &r, const map<string, int> &fridge) const
{
    int missing = 0;
    for (const auto &[ingName, amount] : r.getIngredients())
    {
        if (fridge.find(ingName) == fridge.end())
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
