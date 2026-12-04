#include "MostLikedRecommender.hpp"
#include "constants.hpp"

using namespace std;

MostLikedRecommender::MostLikedRecommender() : Recommender(MostLikedBasedRecommender) {}

vector<Recipe> MostLikedRecommender::recommend(const vector<Recipe> &recipes,
                                               const map<string, Ingredient> &,
                                               const map<string, int> &) const
{
    vector<Recipe> result = recipes;
    sortRecipes(result, [](const Recipe &r)
                { return -r.getLikes(); });
    return result;
}
