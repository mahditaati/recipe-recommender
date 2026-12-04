#ifndef MOST_LIKED_RECOMMENDER_HPP
#define MOST_LIKED_RECOMMENDER_HPP

#include "Recommender.hpp"

// Most liked recipes first.
class MostLikedRecommender : public Recommender
{
public:
    MostLikedRecommender();

    std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                  const std::map<std::string, Ingredient> &ingredients,
                                  const std::map<std::string, int> &fridge) const override;
};

#endif
