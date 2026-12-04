#include "CostRecommender.hpp"
#include "constants.hpp"

using namespace std;

CostRecommender::CostRecommender() : Recommender(CostBasedRecommender) {}

int CostRecommender::missingCost(const Recipe &r,
                                 const map<string, Ingredient> &ingredients,
                                 const map<string, int> &fridge) const
{
    int total = 0;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string ingName = it->first;
        int need = it->second;

        int have = 0;
        if (fridge.find(ingName) != fridge.end())
            have = fridge.at(ingName);

        int missing = need - have;
        if (missing > 0)
            total += missing * ingredients.at(ingName).getPrice();
    }

    return total;
}

vector<Recipe> CostRecommender::recommend(const vector<Recipe> &recipes,
                                          const map<string, Ingredient> &ingredients,
                                          const map<string, int> &fridge) const
{
    vector<Recipe> result = recipes;
    sortRecipes(result, [this, &ingredients, &fridge](const Recipe &r)
                { return missingCost(r, ingredients, fridge); });
    return result;
}
