#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <vector>
#include <string>
#include <functional>
#include "Ingredient.hpp"
#include "Recipe.hpp"
#include "User.hpp"
#include "Command.hpp"
#include "CustomRecommender.hpp"
#include "Suggestion.hpp"

class App
{
public:
    App();

    void loadIngredients(std::string path);
    void loadRecipes(std::string path);

    std::string handleCommand(const Command &cmd);

private:
    bool isValidMethod(const std::string &method) const;
    bool commandExists(const Command &cmd) const;

    std::map<std::string, Ingredient> ingredients;
    std::vector<Recipe> recipes;

    void addIngredient(std::string name, std::string category, int price);
    void addRecipe(Recipe recipe);

    std::vector<User> users;
    bool loggedIn;
    User currentUser;

    bool usernameExists(std::string username) const;
    bool isValidQuoted(std::string s) const;
    std::string removeQuotes(std::string s) const;

    User *findUser(std::string username);

    std::string handleSignup(const Command &cmd);
    std::string handleLogin(const Command &cmd);
    std::string handleLogout(const Command &);
    bool recipeTitleExists(std::string title) const;

    std::string handleAddRecipe(const Command &cmd);
    std::map<std::string, std::map<std::string, int>> fridges;
    const std::map<std::string, int> &currentFridge() const;

    bool ingredientExists(std::string name) const;
    bool isNumber(std::string s) const;

    std::string handlePutIngredient(const Command &cmd);
    std::string handleGetRecommenders(const Command &);

    std::string handleGetRecommendations(const Command &cmd);

    std::string buildRecipeOutput(const Recipe &r) const;
    int calculateRecipeCalories(const Recipe &r) const;

    std::vector<Recipe> getMatchRecommendations() const;
    int missingIngredientCount(const Recipe &r) const;
    static void sortRecipes(std::vector<Recipe> &list, const std::function<int(const Recipe &)> &key);
    int missingCost(const Recipe &r) const;
    std::vector<Recipe> getCostRecommendations() const;
    std::vector<Recipe> getCalorieRecommendations() const;
    std::string handleGetReport(const Command &cmd);
    std::string handleRefrigeratorStatusReport() const;
    Recipe *findRecipeByName(std::string name);
    std::string handleLike(const Command &cmd);
    std::vector<Recipe> getMostLikedRecommendations() const;
    std::map<std::string, std::vector<CustomRecommender>> customRecs;
    std::string handleAddRecommender(const Command &cmd);

    bool customRecommenderExists(std::string username, std::string recName) const;
    CustomRecommender *findCustomRecommender(std::string username, std::string recName);

    std::vector<std::string> parseCustomIngredientsList(std::string s, bool &ok) const;

    int customMatchScore(const Recipe &r, const std::vector<std::string> &list) const;
    std::vector<Recipe> getCustomRecommendations(const std::vector<std::string> &list) const;
    std::vector<Suggestion> suggestions;
    std::string handleSuggestion(const Command &cmd);
    std::string handleAddIngredientSuggestion(const Command &cmd);

    bool recipeHasIngredient(const Recipe &r, std::string ingName) const;
    std::string handleModifyIngredientSuggestion(const Command &cmd);

    std::string handleMostLikedReport(const Command &cmd);
    std::vector<Recipe> getChefRecipesSortedByLikes(std::string chefUsername) const;
};

#endif
