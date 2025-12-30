#include "App.hpp"
#include "Utils.hpp"
#include "constants.hpp"
#include <fstream>

App::App()
{
    loggedIn = false;
}

void App::addIngredient(string name, string category, int price)
{
    ingredients[name] = Ingredient(name, category, price);
}

void App::addRecipe(Recipe recipe)
{
    recipes.push_back(recipe);
}

void App::loadIngredients(string path)
{
    ifstream file(path);
    string line;

    getline(file, line);

    while (getline(file, line))
    {
        vector<string> cols = split(line, ',');
        addIngredient(cols[0], cols[1], stoi(cols[2]));
    }
}

void App::loadRecipes(string path)
{
    ifstream file(path);
    string line;

    getline(file, line);

    while (getline(file, line))
    {
        addRecipe(Recipe::fromCSV(line));
    }
}

int App::ingredientsCount() const
{
    return ingredients.size();
}

int App::recipesCount() const
{
    return recipes.size();
}

bool App::usernameExists(string username) const
{
    for (User u : users)
    {
        if (u.getUsername() == username)
            return true;
    }
    return false;
}

bool App::isValidQuoted(string s) const
{
    if (s.size() < Two)
        return false;
    if (s[DefaultIntValue] != DoubleQuoteStr[DefaultIntValue])
        return false;
    if (s[s.size() - One] != DoubleQuoteStr[DefaultIntValue])
        return false;
    return true;
}

string App::removeQuotes(string s) const
{
    return s.substr(One, s.size() - Two);
}

User *App::findUser(string username)
{
    for (int i = 0; i < (int)users.size(); i++)
    {
        if (users[i].getUsername() == username)
            return &users[i];
    }
    return NULL;
}

string App::handleSignup(const Command &cmd)
{
    if (loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(RoleKey) == args.end())
        return BadRequest;
    if (args.find(UsernameKey) == args.end())
        return BadRequest;
    if (args.find(PasswordKey) == args.end())
        return BadRequest;

    string role = args[RoleKey];
    string usernameRaw = args[UsernameKey];
    string passwordRaw = args[PasswordKey];

    if (!isValidQuoted(usernameRaw))
        return BadRequest;
    if (!isValidQuoted(passwordRaw))
        return BadRequest;

    string username = removeQuotes(usernameRaw);
    string password = removeQuotes(passwordRaw);

    if (username == EmptyString || password == EmptyString)
        return BadRequest;
    if (role != ChefLower && role != VisitorLower)
        return BadRequest;

    if (usernameExists(username))
        return BadRequest;

    string storedRole = (role == ChefLower) ? Chef : Visitor;

    User u(username, password, storedRole);
    users.push_back(u);
    currentUser = u;
    loggedIn = true;

    return OK;
}

string App::handleLogin(const Command &cmd)
{
    if (loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(UsernameKey) == args.end())
        return BadRequest;
    if (args.find(PasswordKey) == args.end())
        return BadRequest;

    string usernameRaw = args[UsernameKey];
    string passwordRaw = args[PasswordKey];

    if (!isValidQuoted(usernameRaw))
        return BadRequest;
    if (!isValidQuoted(passwordRaw))
        return BadRequest;

    string username = removeQuotes(usernameRaw);
    string password = removeQuotes(passwordRaw);

    if (username == EmptyString || password == EmptyString)
        return BadRequest;

    User *u = findUser(username);
    if (u == NULL)
        return BadRequest;
    if (u->getPassword() != password)
        return BadRequest;

    currentUser = *u;
    loggedIn = true;

    return OK;
}

string App::handleLogout(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    loggedIn = false;
    currentUser = User();

    return OK;
}

bool App::recipeTitleExists(string title) const
{
    for (Recipe r : recipes)
    {
        if (r.getName() == title)
            return true;
    }
    return false;
}

map<string, int> App::parseRecipeIngredients(string s, bool &ok) const
{
    map<string, int> result;
    ok = true;

    if (s == EmptyString)
    {
        ok = false;
        return result;
    }

    vector<string> items = split(s, ';');

    for (string item : items)
    {
        vector<string> p = split(item, ':');
        if (p.size() != Two)
        {
            ok = false;
            return map<string, int>();
        }

        if (p[DefaultIntValue] == EmptyString || p[One] == EmptyString)
        {
            ok = false;
            return map<string, int>();
        }

        if (!isNumber(p[One]))
        {
            ok = false;
            return map<string, int>();
        }

        int amount = stoi(p[One]);
        if (amount <= DefaultIntValue)
        {
            ok = false;
            return map<string, int>();
        }

        result[p[DefaultIntValue]] = amount;
    }

    return result;
}

vector<string> App::parseRecipeSteps(string s) const
{
    return split(s, ';');
}

string App::handleAddRecipe(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (currentUser.getRole() != Chef)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(TitleKey) == args.end())
        return BadRequest;
    if (args.find(IngredientsKey) == args.end())
        return BadRequest;
    if (args.find(StepsKey) == args.end())
        return BadRequest;

    string titleRaw = args[TitleKey];
    string ingRaw = args[IngredientsKey];
    string stepsRaw = args[StepsKey];

    if (!isValidQuoted(titleRaw))
        return BadRequest;
    if (!isValidQuoted(ingRaw))
        return BadRequest;
    if (!isValidQuoted(stepsRaw))
        return BadRequest;

    string title = removeQuotes(titleRaw);
    string ingStr = removeQuotes(ingRaw);
    string stepsStr = removeQuotes(stepsRaw);

    if (stepsStr.size() > DefaultIntValue && stepsStr[stepsStr.size() - One] == '\r')
        stepsStr = stepsStr.substr(DefaultIntValue, stepsStr.size() - One);

    if (title == EmptyString || ingStr == EmptyString || stepsStr == EmptyString)
        return BadRequest;
    if (recipeTitleExists(title))
        return AlreadyExists;

    vector<pair<string, int>> ordered;
    map<string, int> ingMap;

    vector<string> items = split(ingStr, ';');
    if (items.size() == DefaultIntValue)
        return BadRequest;

    for (string item : items)
    {
        if (item == EmptyString)
            return BadRequest;

        vector<string> p = split(item, ':');
        if (p.size() != Two)
            return BadRequest;
        if (p[DefaultIntValue] == EmptyString || p[One] == EmptyString)
            return BadRequest;
        if (!isNumber(p[One]))
            return BadRequest;

        int amount = stoi(p[One]);
        if (amount <= DefaultIntValue)
            return BadRequest;

        if (ingMap.find(p[DefaultIntValue]) != ingMap.end())
            return BadRequest;

        ordered.push_back({p[DefaultIntValue], amount});
        ingMap[p[DefaultIntValue]] = amount;
    }

    vector<string> steps = split(stepsStr, ';');
    if (steps.size() == DefaultIntValue)
        return BadRequest;
    for (string st : steps)
    {
        if (st == EmptyString)
            return BadRequest;
    }

    Recipe newRecipe(title, ingMap, ordered, steps);
    newRecipe.setOwner(currentUser.getUsername());

    recipes.push_back(newRecipe);

    return OK;
}

bool App::ingredientExists(string name) const
{
    return ingredients.find(name) != ingredients.end();
}

bool App::isNumber(string s) const
{
    if (s == EmptyString)
        return false;
    for (char c : s)
    {
        if (c < '0' || c > '9')
            return false;
    }
    return true;
}

string App::handlePutIngredient(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != PUT)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(NameKey) == args.end())
        return BadRequest;
    if (args.find(AmountKey) == args.end())
        return BadRequest;

    string nameRaw = args[NameKey];
    string amountStr = args[AmountKey];

    if (!isValidQuoted(nameRaw))
        return BadRequest;
    string name = removeQuotes(nameRaw);

    if (name == EmptyString || amountStr == EmptyString)
        return BadRequest;
    if (!isNumber(amountStr))
        return BadRequest;

    int amount = stoi(amountStr);
    if (amount <= DefaultIntValue)
        return BadRequest;

    if (!ingredientExists(name))
        return NotFound;

    fridge[name] += amount;

    return OK;
}

string App::handleGetRecommenders(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != GET)
        return NotFound;

    string out = RecommendersHeader;
    out += RecommenderMatchLine;
    out += RecommenderCostLine;
    out += RecommenderCalorieLine;
    out += Newline;
    out += RecommenderMostLikedLine;

    return out;
}

string App::handleGetRecommendations(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != GET)
        return NotFound;

    map<string, string> args = cmd.getArgs();
    if (args.find(NameKey) == args.end())
        return BadRequest;

    string recRaw = args[NameKey];
    if (!isValidQuoted(recRaw))
        return BadRequest;
    string recName = removeQuotes(recRaw);

    vector<Recipe> recs;
    string out = EmptyString;

    if (recName == MatchBasedRecommender)
    {
        recs = getMatchRecommendations();
        out = MatchBasedRecommender + Newline;
    }
    else if (recName == CostBasedRecommender)
    {
        recs = getCostRecommendations();
        out = CostBasedRecommender + Newline;
    }
    else if (recName == CalorieBasedRecommender)
    {
        recs = getCalorieRecommendations();
        out = CalorieBasedRecommender + Newline;
    }
    else if (recName == MostLikedBasedRecommender)
    {
        recs = getMostLikedRecommendations();
        out = MostLikedBasedRecommender + Newline;
    }

    else
    {
        return NotFound;
    }

    CustomRecommender *cr = findCustomRecommender(currentUser.getUsername(), recName);
    if (cr != NULL)
    {
        recs = getCustomRecommendations(cr->getIngredients());
        out = recName + Newline;
    }
    else
    {
        return NotFound;
    }

    int limit = (recs.size() < MaxRecommendations) ? recs.size() : MaxRecommendations;

    for (int i = 0; i < limit; i++)
    {
        out += buildRecipeOutput(recs[i]);
        if (i != limit - One)
            out += Newline;
    }

    return out;
}

int App::matchScore(const Recipe &r) const
{
    int score = DefaultIntValue;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string ingName = it->first;
        int need = it->second;

        if (fridge.find(ingName) != fridge.end())
        {
            if (fridge.at(ingName) >= need)
                score++;
        }
    }

    return score;
}

bool App::canCook(const Recipe &r) const
{
    map<string, int> ings = r.getIngredients();
    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string name = it->first;
        int need = it->second;

        if (fridge.find(name) == fridge.end())
            return false;
        if (fridge.at(name) < need)
            return false;
    }
    return true;
}

vector<Recipe> App::getMatchRecommendations() const
{
    vector<Recipe> result = recipes;

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {

            int matched1 = matchScore(result[i]);
            int matched2 = matchScore(result[j]);

            int total1 = (int)result[i].getIngredients().size();
            int total2 = (int)result[j].getIngredients().size();

            double ratio1 = (double)matched1 / total1;
            double ratio2 = (double)matched2 / total2;

            if (ratio2 > ratio1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (ratio1 == ratio2)
            {
                if (result[j].getName() > result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

int App::calculateRecipeCalories(const Recipe &r) const
{
    int total = DefaultIntValue;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string name = it->first;
        int amount = it->second;

        if (ingredients.find(name) != ingredients.end())
        {
            total += ingredients.at(name).getTotalCalories(amount);
        }
    }

    return total;
}

string App::buildRecipeOutput(const Recipe &r) const
{
    string out = EmptyString;

    out += r.getName() + ColonSpaceNewline;

    out += IngredientsLabel;
    vector<pair<string, int>> ings = r.getIngredientsOrdered();

    for (int i = 0; i < (int)ings.size(); i++)
    {
        out += ings[i].first + ":" + to_string(ings[i].second);
        if (i != (int)ings.size() - One)
            out += CommaSpace;
    }
    out += SpaceNewline;

    out += CaloriesLabel + to_string(calculateRecipeCalories(r)) + Newline;

    out += StepsLabel;
    vector<string> steps = r.getSteps();

    for (int i = 0; i < (int)steps.size(); i++)
    {
        out += steps[i];
        if (i != (int)steps.size() - One)
            out += Newline;
    }

    return out;
}

int App::missingCost(const Recipe &r) const
{
    int total = DefaultIntValue;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string ingName = it->first;
        int need = it->second;

        if (ingredients.find(ingName) == ingredients.end())
        {
            return HugeCost;
        }

        int have = DefaultIntValue;
        if (fridge.find(ingName) != fridge.end())
            have = fridge.at(ingName);

        int missing = need - have;
        if (missing > DefaultIntValue)
        {
            total += missing * ingredients.at(ingName).getPrice();
        }
    }

    return total;
}

vector<Recipe> App::getCostRecommendations() const
{
    vector<Recipe> result = recipes;

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {
            int c1 = missingCost(result[i]);
            int c2 = missingCost(result[j]);

            if (c2 < c1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (c1 == c2)
            {
                if (result[j].getName() < result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

int App::recipeCalories(const Recipe &r) const
{
    int total = DefaultIntValue;
    map<string, int> ings = r.getIngredients();

    for (auto it = ings.begin(); it != ings.end(); it++)
    {
        string ingName = it->first;
        int amount = it->second;

        if (ingredients.find(ingName) != ingredients.end())
        {
            total += ingredients.at(ingName).getTotalCalories(amount);
        }
    }

    return total;
}

vector<Recipe> App::getCalorieRecommendations() const
{
    vector<Recipe> result = recipes;

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {
            int c1 = recipeCalories(result[i]);
            int c2 = recipeCalories(result[j]);

            if (c2 < c1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (c1 == c2)
            {
                if (result[j].getName() < result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

string App::handleRefrigeratorStatusReport() const
{
    if (fridge.size() == DefaultIntValue)
        return RefrigeratorEmptyMessage;

    string out = RefrigeratorInventoryPrefix + currentUser.getUsername() + RefrigeratorInventorySuffix;

    int cnt = DefaultIntValue;
    for (auto it = fridge.rbegin(); it != fridge.rend(); it++)
    {
        out += it->first + ":" + to_string(it->second);
        cnt++;
        if (cnt != (int)fridge.size())
            out += Newline;
    }

    return out;
}

string App::handleGetReport(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (cmd.getMethod() != GET)
        return NotFound;

    map<string, string> args = cmd.getArgs();
    if (args.find(TypeKey) == args.end())
        return BadRequest;

    string type = args[TypeKey];
    if (type == MostLikedReportType)
    {
        if (currentUser.getRole() != Chef)
            return PermissionDenied;

        return handleMostLikedReport(cmd);
    }

    if (type == RefrigeratorStatusType)
    {
        return handleRefrigeratorStatusReport();
    }

    return NotFound;
}

Recipe *App::findRecipeByName(string name)
{
    for (int i = 0; i < (int)recipes.size(); i++)
    {
        if (recipes[i].getName() == name)
            return &recipes[i];
    }
    return NULL;
}

string App::handleLike(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (currentUser.getRole() != Visitor)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();
    if (args.find(RecipeKey) == args.end())
        return BadRequest;

    string recipeRaw = args[RecipeKey];
    if (!isValidQuoted(recipeRaw))
        return BadRequest;

    string recipeName = removeQuotes(recipeRaw);
    if (recipeName == EmptyString)
        return BadRequest;

    Recipe *r = findRecipeByName(recipeName);
    if (r == NULL)
        return NotFound;

    r->addLike();
    return OK;
}

vector<Recipe> App::getMostLikedRecommendations() const
{
    vector<Recipe> result = recipes;

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {
            int l1 = result[i].getLikes();
            int l2 = result[j].getLikes();

            if (l2 > l1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (l1 == l2)
            {
                if (result[j].getName() > result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

vector<string> App::parseCustomIngredientsList(string s, bool &ok) const
{
    vector<string> result;
    ok = true;

    if (s == EmptyString)
    {
        ok = false;
        return result;
    }

    vector<string> items = split(s, ';');
    if (items.size() == DefaultIntValue)
    {
        ok = false;
        return vector<string>();
    }

    for (string item : items)
    {
        if (item == EmptyString)
        {
            ok = false;
            return vector<string>();
        }
        result.push_back(item);
    }

    return result;
}

bool App::customRecommenderExists(string username, string recName) const
{
    if (customRecs.find(username) == customRecs.end())
        return false;

    vector<CustomRecommender> v = customRecs.at(username);
    for (int i = 0; i < (int)v.size(); i++)
    {
        if (v[i].getName() == recName)
            return true;
    }
    return false;
}

CustomRecommender *App::findCustomRecommender(string username, string recName)
{
    if (customRecs.find(username) == customRecs.end())
        return NULL;

    for (int i = 0; i < (int)customRecs[username].size(); i++)
    {
        if (customRecs[username][i].getName() == recName)
            return &customRecs[username][i];
    }
    return NULL;
}

string App::handleAddRecommender(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (currentUser.getRole() != Visitor)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(NameKey) == args.end())
        return BadRequest;
    if (args.find(IngredientsKey) == args.end())
        return BadRequest;

    string nameRaw = args[NameKey];
    string ingRaw = args[IngredientsKey];

    if (!isValidQuoted(nameRaw))
        return BadRequest;
    if (!isValidQuoted(ingRaw))
        return BadRequest;

    string recName = removeQuotes(nameRaw);
    string listStr = removeQuotes(ingRaw);

    if (recName == EmptyString || listStr == EmptyString)
        return BadRequest;

    if (customRecommenderExists(currentUser.getUsername(), recName))
        return AlreadyExists;

    bool ok;
    vector<string> list = parseCustomIngredientsList(listStr, ok);
    if (!ok)
        return BadRequest;

    for (string ing : list)
    {
        if (!ingredientExists(ing))
            return NotFound;
    }

    CustomRecommender cr(recName, list);
    customRecs[currentUser.getUsername()].push_back(cr);

    return OK;
}

int App::customMatchScore(const Recipe &r, const vector<string> &list) const
{
    int score = DefaultIntValue;
    map<string, int> ings = r.getIngredients();

    for (int i = 0; i < (int)list.size(); i++)
    {
        if (ings.find(list[i]) != ings.end())
            score++;
    }

    return score;
}

vector<Recipe> App::getCustomRecommendations(const vector<string> &list) const
{
    vector<Recipe> result;

    for (int i = 0; i < (int)recipes.size(); i++)
    {
        if (customMatchScore(recipes[i], list) > DefaultIntValue)
            result.push_back(recipes[i]);
    }

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {
            int s1 = customMatchScore(result[i], list);
            int s2 = customMatchScore(result[j], list);

            if (s2 > s1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (s1 == s2)
            {
                if (result[j].getName() > result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

bool App::recipeHasIngredient(const Recipe &r, string ingName) const
{
    map<string, int> ings = r.getIngredients();
    return ings.find(ingName) != ings.end();
}

string App::handleSuggestion(const Command &cmd)
{
    if (!loggedIn)
        return PermissionDenied;
    if (currentUser.getRole() != Visitor)
        return PermissionDenied;
    if (cmd.getMethod() != POST)
        return NotFound;

    map<string, string> args = cmd.getArgs();

    if (args.find(AddIngredientAction) != args.end())
        return handleAddIngredientSuggestion(cmd);

    if (args.find(ModifyIngredientAction) != args.end())
        return handleModifyIngredientSuggestion(cmd);

    return NotFound;
}

string App::handleAddIngredientSuggestion(const Command &cmd)
{
    map<string, string> args = cmd.getArgs();

    if (args.find(RecipeKey) == args.end())
        return BadRequest;
    if (args.find(IngredientKey) == args.end())
        return BadRequest;
    if (args.find(AmountKey) == args.end())
        return BadRequest;

    string recipeRaw = args[RecipeKey];
    string ingRaw = args[IngredientKey];
    string amountStr = args[AmountKey];

    if (!isValidQuoted(recipeRaw))
        return BadRequest;
    if (!isValidQuoted(ingRaw))
        return BadRequest;

    string recipeName = removeQuotes(recipeRaw);
    string ingName = removeQuotes(ingRaw);

    if (recipeName == EmptyString || ingName == EmptyString || amountStr == EmptyString)
        return BadRequest;

    if (!isNumber(amountStr))
        return BadRequest;

    int amount = stoi(amountStr);
    if (amount <= DefaultIntValue)
        return BadRequest;

    Recipe *r = findRecipeByName(recipeName);
    if (r == NULL)
        return NotFound;

    if (!recipeHasIngredient(*r, ingName))
        return BadRequest;

    Suggestion s(currentUser.getUsername(), AddIngredientAction, recipeName, ingName, amount);
    suggestions.push_back(s);

    return OK;
}

string App::handleModifyIngredientSuggestion(const Command &cmd)
{
    map<string, string> args = cmd.getArgs();

    if (args.find(RecipeKey) == args.end())
        return BadRequest;
    if (args.find(IngredientKey) == args.end())
        return BadRequest;
    if (args.find(AmountKey) == args.end())
        return BadRequest;

    string recipeRaw = args[RecipeKey];
    string ingRaw = args[IngredientKey];
    string amountStr = args[AmountKey];

    if (!isValidQuoted(recipeRaw))
        return BadRequest;
    if (!isValidQuoted(ingRaw))
        return BadRequest;

    string recipeName = removeQuotes(recipeRaw);
    string ingName = removeQuotes(ingRaw);

    if (recipeName == EmptyString || ingName == EmptyString || amountStr == EmptyString)
        return BadRequest;

    if (!isNumber(amountStr))
        return BadRequest;

    int amount = stoi(amountStr);
    if (amount <= DefaultIntValue)
        return BadRequest;

    Recipe *r = findRecipeByName(recipeName);
    if (r == NULL)
        return NotFound;

    if (!ingredientExists(ingName))
        return NotFound;

    Suggestion s(currentUser.getUsername(), ModifyIngredientAction, recipeName, ingName, amount);
    suggestions.push_back(s);

    return OK;
}

vector<Recipe> App::getChefRecipesSortedByLikes(string chefUsername) const
{
    vector<Recipe> result;

    for (int i = 0; i < (int)recipes.size(); i++)
    {
        if (recipes[i].getOwner() == chefUsername)
            result.push_back(recipes[i]);
    }

    for (int i = 0; i < (int)result.size(); i++)
    {
        for (int j = i + One; j < (int)result.size(); j++)
        {
            int l1 = result[i].getLikes();
            int l2 = result[j].getLikes();

            if (l2 > l1)
            {
                Recipe temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
            else if (l1 == l2)
            {
                if (result[j].getName() > result[i].getName())
                {
                    Recipe temp = result[i];
                    result[i] = result[j];
                    result[j] = temp;
                }
            }
        }
    }

    return result;
}

string App::handleMostLikedReport(const Command &cmd)
{
    map<string, string> args = cmd.getArgs();

    int limit = -1;

    if (args.find(CountKey) != args.end())
    {
        string cntStr = args[CountKey];
        if (!isNumber(cntStr))
            return BadRequest;

        int c = stoi(cntStr);
        if (c <= DefaultIntValue)
            return BadRequest;

        limit = c;
    }

    vector<Recipe> list = getChefRecipesSortedByLikes(currentUser.getUsername());

    if (list.size() == DefaultIntValue)
        return ChefNoRecipeMessage;

    if (limit == -1 || limit > (int)list.size())
        limit = (int)list.size();

    string out = EmptyString;

    for (int i = 0; i < limit; i++)
    {
        out += to_string(i + One) + DotSpace + list[i].getName() + ": " + to_string(list[i].getLikes()) + LikesSuffix;
        if (i != limit - One)
            out += Newline;
    }

    return out;
}

string App::handleCommand(const Command &cmd)
{
    if (cmd.getName() == RecipeNameSignup)
        return handleSignup(cmd);
    if (cmd.getName() == RecipeNameLogin)
        return handleLogin(cmd);
    if (cmd.getName() == RecipeNameLogout)
        return handleLogout(cmd);
    if (cmd.getName() == RecipeNameRecipe)
        return handleAddRecipe(cmd);
    if (cmd.getName() == RecipeNameIngredient)
        return handlePutIngredient(cmd);
    if (cmd.getName() == RecipeNameRecommenders)
        return handleGetRecommenders(cmd);
    if (cmd.getName() == RecipeNameRecommendations)
        return handleGetRecommendations(cmd);
    if (cmd.getName() == RecipeNameReport)
        return handleGetReport(cmd);
    if (cmd.getName() == RecipeNameLike)
        return handleLike(cmd);
    if (cmd.getName() == RecipeNameAddRecommender)
        return handleAddRecommender(cmd);
    if (cmd.getName() == RecipeNameSuggestion)
        return handleSuggestion(cmd);

    return NotFound;
}
