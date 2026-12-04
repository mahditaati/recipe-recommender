#include "CalorieRecommender.hpp"
#include "constants.hpp"

using namespace std;

CalorieRecommender::CalorieRecommender() : Recommender(CalorieBasedRecommender) {}

vector<Recipe> CalorieRecommender::recommend(const vector<Recipe> &recipes,
                                             const map<string, Ingredient> &ingredients,
                                             const map<string, int> &) const
{
    vector<Recipe> result = recipes;
    sortRecipes(result, [&ingredients](const Recipe &r)
                { return r.calculateCalories(ingredients); });
    return result;
}
