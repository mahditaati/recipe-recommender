#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

const std::string EmptyString = "";

const std::string CategoryVegetables = "Vegetables";
const std::string CategoryFruits = "Fruits";
const std::string CategoryProtein = "Protein";
const std::string CategoryDairy = "Dairy";
const std::string CategoryCarbohydratesAndGrains = "Grains and Carbohydrates";
const std::string CategorySpices = "Spices";
const std::string CategoryFatsAndOils = "Fats and Oils";

const std::string PermissionDenied = "Permission Denied";
const std::string NotFound = "Not Found";
const std::string BadRequest = "Bad Request";
const std::string OK = "OK";
const std::string AlreadyExists = "Already Exists";

const std::string RoleKey = "role";
const std::string UsernameKey = "username";
const std::string PasswordKey = "password";
const std::string NameKey = "name";
const std::string AmountKey = "amount";
const std::string TitleKey = "title";
const std::string IngredientsKey = "ingredients";
const std::string StepsKey = "steps";
const std::string TypeKey = "type";

const std::string POST = "POST";
const std::string PUT = "PUT";
const std::string GET = "GET";
const std::string DELETE = "DELETE";

const std::string ChefLower = "chef";
const std::string VisitorLower = "visitor";
const std::string Chef = "Chef";
const std::string Visitor = "Visitor";

const std::string DoubleQuoteStr = "\"";

const std::string RecommendersHeader = "recommenders:\n";

const std::string MatchBasedRecommender = "Match based recommender";
const std::string CostBasedRecommender = "Cost based recommender";
const std::string CalorieBasedRecommender = "Calorie based recommender";

const std::string CommandSignup = "signup";
const std::string CommandLogin = "login";
const std::string CommandLogout = "logout";
const std::string CommandRecipe = "recipe";
const std::string CommandIngredient = "ingredient";
const std::string CommandRecommenders = "recommenders";
const std::string CommandRecommendations = "recommendations";
const std::string CommandReport = "report";

const std::string ColonSpaceNewline = ": \n";
const std::string IngredientsLabel = "Ingredients: ";
const std::string CommaSpace = ", ";
const std::string SpaceNewline = " \n";
const std::string CaloriesLabel = "Calories: ";
const std::string StepsLabel = "Steps:\n";
const std::string Newline = "\n";

const std::string RefrigeratorEmptyMessage = "No item exists in the refrigerator.";
const std::string RefrigeratorInventoryPrefix = "Refrigerator inventory for user ";
const std::string RefrigeratorInventorySuffix = ":\n";

const std::string RefrigeratorStatusType = "refrigerator_status";
const std::string CommandLike = "like";
const std::string RecipeKey = "recipe";
const std::string MostLikedBasedRecommender = "Most-liked base recommender";
const std::string CommandAddRecommender = "add_recommender";
const std::string CommandSuggestion = "suggestion";
const std::string AddIngredientAction = "add_ingredient";
const std::string IngredientKey = "ingredient";
const std::string ModifyIngredientAction = "modify_ingredient";
const std::string MostLikedReportType = "most_liked";
const std::string CountKey = "count";
const std::string ChefNoRecipeMessage = "This chef has no recipe.";
const std::string LikesSuffix = " likes";
const std::string DotSpace = ". ";

const int CaloriesVegetables = 25;
const int CaloriesFruits = 50;
const int CaloriesProtein = 250;
const int CaloriesDairy = 150;
const int CaloriesCarbohydratesAndGrains = 100;
const int CaloriesSpices = 5;
const int CaloriesFatsAndOils = 120;

const int MaxRecommendations = 3;

#endif
