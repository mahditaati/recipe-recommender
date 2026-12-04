#ifndef CUSTOM_RECOMMENDER_HPP
#define CUSTOM_RECOMMENDER_HPP

#include <string>
#include <vector>

class CustomRecommender
{
public:
    CustomRecommender();
    CustomRecommender(std::string name, std::vector<std::string> ingredients);

    std::string getName() const;
    std::vector<std::string> getIngredients() const;

private:
    std::string name;
    std::vector<std::string> ingredients;
};

#endif
