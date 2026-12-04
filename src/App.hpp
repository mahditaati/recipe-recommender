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

using namespace std;

class App
{
public:
    App();

    void loadIngredients(string path);
    void loadRecipes(string path);

    int ingredientsCount() const;
    int recipesCount() const;

    string handleCommand(const Command &cmd);

private:
    bool isValidMethod(const string &method) const;
    bool commandExists(const Command &cmd) const;

    map<string, Ingredient> ingredients;
    vector<Recipe> recipes;

    void addIngredient(string name, string category, int price);
    void addRecipe(Recipe recipe);

    vector<User> users;
    bool loggedIn;
    User currentUser;

    bool usernameExists(string username) const;
    bool isValidQuoted(string s) const;
    string removeQuotes(string s) const;

    User *findUser(string username);

    string handleSignup(const Command &cmd);
    string handleLogin(const Command &cmd);
    string handleLogout(const Command &cmd);
    bool recipeTitleExists(string title) const;
    map<string, int> parseRecipeIngredients(string s, bool &ok) const;
    vector<string> parseRecipeSteps(string s) const;

    string handleAddRecipe(const Command &cmd);
    map<string, map<string, int>> fridges;
    const map<string, int> &currentFridge() const;

    bool ingredientExists(string name) const;
    bool isNumber(string s) const;

    string handlePutIngredient(const Command &cmd);
    string handleGetRecommenders(const Command &cmd);

    string handleGetRecommendations(const Command &cmd);

    string buildRecipeOutput(const Recipe &r) const;
    int calculateRecipeCalories(const Recipe &r) const;

    vector<Recipe> getMatchRecommendations() const;
    int missingIngredientCount(const Recipe &r) const;
    static void sortRecipes(vector<Recipe> &list, const function<int(const Recipe &)> &key);
    int missingCost(const Recipe &r) const;
    vector<Recipe> getCostRecommendations() const;
    vector<Recipe> getCalorieRecommendations() const;
    string handleGetReport(const Command &cmd);
    string handleRefrigeratorStatusReport() const;
    Recipe *findRecipeByName(string name);
    string handleLike(const Command &cmd);
    vector<Recipe> getMostLikedRecommendations() const;
    map<string, vector<CustomRecommender>> customRecs;
    string handleAddRecommender(const Command &cmd);

    bool customRecommenderExists(string username, string recName) const;
    CustomRecommender *findCustomRecommender(string username, string recName);

    vector<string> parseCustomIngredientsList(string s, bool &ok) const;

    int customMatchScore(const Recipe &r, const vector<string> &list) const;
    vector<Recipe> getCustomRecommendations(const vector<string> &list) const;
    vector<Suggestion> suggestions;
    string handleSuggestion(const Command &cmd);
    string handleAddIngredientSuggestion(const Command &cmd);

    bool recipeHasIngredient(const Recipe &r, string ingName) const;
    string handleModifyIngredientSuggestion(const Command &cmd);

    string handleMostLikedReport(const Command &cmd);
    vector<Recipe> getChefRecipesSortedByLikes(string chefUsername) const;
};

#endif
