#include <iostream>
#include <string>
#include <exception>
#include "Parser.hpp"
#include "App.hpp"
#include "constants.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cerr << "usage: " << argv[0] << " <ingredients.csv> <recipes.csv>\n";
        return 1;
    }

    App app;
    try
    {
        app.loadIngredients(argv[1]);
        app.loadRecipes(argv[2]);
    }
    catch (const exception &e)
    {
        cerr << "error: " << e.what() << "\n";
        return 1;
    }

    string line;
    while (getline(cin, line))
    {
        Command cmd;
        if (!Parser::parseLine(line, cmd))
        {
            cout << BadRequest << "\n";
            continue;
        }

        string res = app.handleCommand(cmd);
        cout << res << "\n";
    }

    return 0;
}
