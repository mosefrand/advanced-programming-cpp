#include "CommandHandler.hpp"
#include <iostream>
#include <algorithm>
#include <map>

using namespace std;

const string CMD_POST   = "POST";
const string CMD_GET    = "GET";
const string CMD_PUT    = "PUT";
const string CMD_DELETE = "DELETE";

const string CMD_SIGNUP = "signup";
const string ROLE = "role";
const string USERNAME = "username";
const string PASSWORD = "password";
const string CMD_LOGIN  = "login";
const string CMD_LOGOUT = "logout";
const string CMD_LIKE = "like";
const string CMD_ADD_RECOMMENDER = "add_recommender";
const string CMD_SUGGESTION = "suggestion";

const string CMD_RECIPE = "recipe";
const string TITLE = "title";
const string INGREDIENTS = "ingredients";
const string STEPS = "steps";

const string MSG_OK = "OK";
const string MSG_BAD_REQUEST = "Bad Request";
const string MSG_PERMISSION_DENIED = "Permission Denied";
const string MSG_NOT_FOUND = "Not Found";
const string MSG_EMPTY = "Empty";
const string MSG_ALREADY_EXISTS = "Already Exists";
const string MSG_EMPTY_FRIDGE = "No item exists in the refrigerator.";
const string MSG_NO_RECIPE = "This chef has no recipe.";

const string RECOMMENDERS = "recommenders";
const string RECOMMENDATIONS = "recommendations";
const string REPORT = "report";
const string REFRIGERATOR_STATUS = "refrigerator_status";
const string MOST_LIKED = "most_liked";
const string RECIPE = "recipe";
const string INGREDIENT = "ingredient";
const string AMOUNT = "amount";
const string ADD_INGREDIENT = "add_ingredient";
const string MODIFY_INGREDIENT = "modify_ingredient";


CommandHandler::CommandHandler(vector<shared_ptr<Ingredient>>& ingredients,
                               vector<shared_ptr<Recipe>>& recipes,
                               vector<shared_ptr<Person>>& users,
                               shared_ptr<Person>& currentUser,
                               vector<shared_ptr<Recommender>>& recommenders)
    : ingredients_(ingredients),
      recipes_(recipes),
      users_(users),
      currentUser_(currentUser),
      recommenders_(recommenders)
{}

void CommandHandler::run() {
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        string command;
        ss >> command;

        if (command == CMD_POST) {
            handlePost(ss);
        } else if (command == CMD_GET) {
            handleGet(ss);
        } else if (command == CMD_PUT) {
            handlePut(ss);
        } else if (command == CMD_DELETE) {
            handleDelete(ss);
        } else {
            cout << MSG_BAD_REQUEST << endl; 
        }
    }
}

void CommandHandler::handlePost(stringstream& ss) {
    string subCommand;
    ss >> subCommand;

    if (subCommand == CMD_SIGNUP) {
        handleSignup(ss);
    } else if (subCommand == CMD_LOGIN) {
        handleLogin(ss); 
    } else if (subCommand == CMD_LOGOUT) {
        handleLogout(ss);
    } else if (subCommand == CMD_RECIPE) {
        handlePostRecipe(ss);
    } else if (subCommand == CMD_LIKE) {
        handleLike(ss);
    } else if (subCommand == CMD_ADD_RECOMMENDER) {
        handleAddRecommender(ss);
    } else if (subCommand == CMD_SUGGESTION) {
        handleSuggestion(ss);
    } else {
        cout << MSG_NOT_FOUND << endl;
    }
}

string CommandHandler::ignoreQuotes(string val) {
    if (val.size() >= 2 && val.front() == '"' && val.back() == '"') {
        return val.substr(1, val.size() - 2);
    }
    return val;
}

string CommandHandler::parseValue(stringstream& ss) {
    string value;
    
    ss >> ws; 
    
    char c = ss.peek();

    if (c == '"') {
        ss.get();
        getline(ss, value, '"');
    } else {
        ss >> value;
    }
    
    return value;
}

bool CommandHandler::isUsernameTaken(const string& username) {
    for (const auto& user : users_) {
        if (user->getUsername() == username) return true;
    }
    return false;
}

bool CommandHandler::parseSignupArgs(stringstream& ss, string& role, string& username, string& password) {
    string separator;
    ss >> separator;
    if (separator != "?") return false;

    string key, value;
    bool hasRole = false, hasUser = false, hasPass = false;

    while (ss >> key) {
        if (!(ss >> value)) return false;

        if (key == ROLE) {
            role = value;
            hasRole = true;
        } 
        else if (key == USERNAME) {
            username = ignoreQuotes(value);
            hasUser = true;
        } 
        else if (key == PASSWORD) {
            password = ignoreQuotes(value);
            hasPass = true;
        } 
        else {
            return false;
        }
    }

    return hasRole && hasUser && hasPass;
}

void CommandHandler::handleSignup(stringstream& ss) {
    if (currentUser_ != nullptr) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string role, username, password;
    if (!parseSignupArgs(ss, role, username, password)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    if (isUsernameTaken(username)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    shared_ptr<Person> newUser;
    
    if (role == Person::CHEF) {
        newUser = make_shared<Chef>(username, password);
    } else if (role == Person::VISITOR) {
        newUser = make_shared<Visitor>(username, password);
    } else {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    users_.push_back(newUser);
    currentUser_ = newUser;
    cout << MSG_OK << endl;
}

bool CommandHandler::parseLoginArgs(stringstream& ss, string& username, string& password) {
    string separator;
    ss >> separator;
    if (separator != "?") return false;

    string key, value;
    bool hasUser = false, hasPass = false;

    while (ss >> key) {
        if (!(ss >> value)) return false;

        if (key == USERNAME) {
            username = ignoreQuotes(value);
            hasUser = true;
        } 
        else if (key == PASSWORD) {
            password = ignoreQuotes(value);
            hasPass = true;
        } 
        else {
            return false;
        }
    }

    return hasUser && hasPass;
}

shared_ptr<Person> CommandHandler::findUser(const string& username) {
    for (const auto& user : users_) {
        if (user->getUsername() == username) {
            return user;
        }
    }
    return nullptr;
}

void CommandHandler::handleLogin(stringstream& ss) {
    if (currentUser_ != nullptr) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string username, password;
    if (!parseLoginArgs(ss, username, password)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    shared_ptr<Person> user = findUser(username);
    if (user == nullptr) {
        cout << MSG_NOT_FOUND << endl;
        return;
    }

    if (user->checkPassword(password)) {
        currentUser_ = user;
        cout << MSG_OK << endl;
    } else {
        cout << MSG_BAD_REQUEST << endl;
    }
}

void CommandHandler::handleLogout(stringstream& ss) {
    string separator;
    ss >> separator;
    
    if (separator != "?") {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    string extra;
    if (ss >> extra) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    if (currentUser_ == nullptr) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    currentUser_ = nullptr;
    cout << MSG_OK << endl;
}

int CommandHandler::parseIngredients(const string& rawString, 
                             vector<pair<shared_ptr<Ingredient>, int>>& parsedIngredients) {
    
    stringstream ss(rawString);
    string part;

    while (getline(ss, part, ';')) {
        size_t colonPos = part.find(':');
        
        if (colonPos == string::npos) return 1; 

        string name = part.substr(0, colonPos);
        string qtyStr = part.substr(colonPos + 1);

        int quantity;
        try {
            quantity = stoi(qtyStr);
        } catch (const invalid_argument&) {
            return 1;
        }

        if (quantity <= 0) return 1;

        shared_ptr<Ingredient> ingredient = nullptr;
        for (const auto& ing : ingredients_) {
            if (ing->getName() == name) {
                ingredient = ing;
                break;
            }
        }
        if (ingredient == nullptr) {
            return 2;
        }

        parsedIngredients.push_back({ingredient, quantity});
    }

    return 0;
}

void CommandHandler::handlePostRecipe(stringstream& ss) {
    if (currentUser_ == nullptr || currentUser_->getRole() != Person::CHEF) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string separator;
    ss >> separator;
    if (separator != "?") {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    string title, ingredientsStr, steps;
    string key, value;
    bool hasTitle = false, hasIng = false, hasSteps = false;

    while (ss >> key) {
        string value = parseValue(ss);

        if (key == TITLE) {
            title = value;
            hasTitle = true;
        } else if (key == INGREDIENTS) {
            ingredientsStr = value;
            hasIng = true;
        } else if (key == STEPS) {
            steps = value;
            hasSteps = true;
        } else {
            cout << MSG_BAD_REQUEST << endl;
            return;
        }
    }

    if (!hasTitle || !hasIng || !hasSteps) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    for (const auto& recipe : recipes_) {
        if (recipe->getName() == title) {
            cout << MSG_ALREADY_EXISTS << endl;
            return;
        }
    }

    vector<pair<shared_ptr<Ingredient>, int>> parsedIngredients;
    int status = parseIngredients(ingredientsStr, parsedIngredients);

    if (status == 1) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    } else if (status == 2) {
        cout << MSG_NOT_FOUND << endl;
        return;
    }

    vector<string> stepsVector;
    stringstream ssSteps(steps);
    string part;
    while (getline(ssSteps, part, ';')) {
        stepsVector.push_back(part);
    }

    auto newRecipe = make_shared<Recipe>(title, parsedIngredients, stepsVector);
    recipes_.push_back(newRecipe);
    
    auto chef = dynamic_pointer_cast<Chef>(currentUser_);
    if (chef) {
        chef->addRecipe(newRecipe);
    }
    
    cout << MSG_OK << endl;
}

bool CommandHandler::parsePutArgs(stringstream& ss, string& name, string& amountStr) {
    string separator;
    ss >> separator;
    if (separator != "?") return false;

    string key, value;
    bool hasName = false, hasQty = false;

    while (ss >> key) {
        if (!(ss >> value)) return false;
        string cleanVal = ignoreQuotes(value);

        if (key == "name") {
            name = cleanVal;
            hasName = true;
        } else if (key == "amount") {
            amountStr = cleanVal;
            hasQty = true;
        } else {
            return false;
        }
    }
    return hasName && hasQty;
}

int CommandHandler::validatePositiveInt(const string& valStr) {
    try {
        int val = stoi(valStr);
        if (val <= 0) return -1;
        return val;
    } catch (const exception& e) {
        return -1;
    }
}

shared_ptr<Ingredient> CommandHandler::findIngredient(const string& name) {
    for (const auto& ing : ingredients_) {
        if (ing->getName() == name) return ing;
    }
    return nullptr;
}

void CommandHandler::handlePutIngredient(stringstream& ss) {
    if (currentUser_ == nullptr || currentUser_->getRole() != Person::VISITOR) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string nameStr, amountStr;
    if (!parsePutArgs(ss, nameStr, amountStr)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    int amount = validatePositiveInt(amountStr);
    if (amount == -1) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    shared_ptr<Ingredient> ing = findIngredient(nameStr);
    if (ing == nullptr) {
        cout << MSG_BAD_REQUEST << endl; 
        return;
    }

    auto visitor = dynamic_pointer_cast<Visitor>(currentUser_);
    if (visitor != nullptr) {
        visitor->addToFridge(ing, amount);
        cout << MSG_OK << endl;
    }
}

void CommandHandler::handlePut(stringstream& ss) {
    string subCommand;
    ss >> subCommand;

    if (subCommand == "ingredient") {
        handlePutIngredient(ss);
    } else {
        cout << MSG_NOT_FOUND << endl;
    }
}

void CommandHandler::handleGet(stringstream& ss) {
    string subCommand;
    ss >> subCommand;

    if (subCommand == RECOMMENDERS) {
        handleGetRecommenders(ss);
    } else if (subCommand == RECOMMENDATIONS) {
        handleGetRecommendations(ss);
    } else if (subCommand == REPORT) {
        handleGetReport(ss);
    } else {
        cout << MSG_NOT_FOUND << endl;
    }
}

void CommandHandler::handleGetRecommenders(stringstream& ss) {
    if (currentUser_ == nullptr || currentUser_->getRole() == Person::CHEF) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string separator, extra;
    ss >> separator;
    if (separator != "?") {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }
    if (ss >> extra) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    cout << RECOMMENDERS << ":" << endl;
    int index = 1;
    for (const auto& rec : recommenders_) {
        cout << index << ". " << rec->getName() << endl;
        index++;
    }
}

int CommandHandler::calculateRecipeCalories(const shared_ptr<Recipe>& recipe) {
    int total = 0;
    for (auto& pair : recipe->getIngredients()) {
        total += pair.second * pair.first->getCalorie();
    }
    return total;
}

bool CommandHandler::parseRecommendationArgs(stringstream& ss, string& recName) {
    string separator;
    ss >> separator;
    if (separator != "?") return false;

    string key;
    ss >> key;
    if (key != "name") return false;
    
    recName = parseValue(ss);
    
    return true;
}

shared_ptr<Recommender> CommandHandler::findRecommender(const string& name) {
    for (const auto& rec : recommenders_) {
        if (rec->getName() == name) {
            return rec;
        }
    }
    return nullptr;
}

void CommandHandler::printRecipeDetails(const shared_ptr<Recipe>& recipe) {
    cout << recipe->getName() << ":" << endl;
    
    cout << "Ingredients: ";
    auto ings = recipe->getIngredients();
    for (size_t i = 0; i < ings.size(); ++i) {
        cout << ings[i].first->getName() << ":" << ings[i].second;
        if (i < ings.size() - 1) cout << ", ";
    }
    cout << endl;

    cout << "Calories: " << calculateRecipeCalories(recipe) << endl;

    cout << "Steps:" << endl;
    for (const string& step : recipe->getSteps()) {
        cout << step << endl;
    }
}

void CommandHandler::handleGetRecommendations(stringstream& ss) {
    if (currentUser_ == nullptr) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string recName;
    if (!parseRecommendationArgs(ss, recName)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    shared_ptr<Recommender> selectedRec = findRecommender(recName);
    if (selectedRec == nullptr) {
        cout << MSG_NOT_FOUND << endl;
        return;
    }

    auto visitor = dynamic_pointer_cast<Visitor>(currentUser_);

    auto results = selectedRec->recommend(recipes_, *visitor);

    cout << selectedRec->getName() << endl;
    
    int count = 0;
    for (const auto& recipe : results) {
        if (count >= 3) break; 
        printRecipeDetails(recipe);
        count++;
    }
}

int CommandHandler::parseReportArgs(stringstream& ss, int& count) {
    string separator;
    ss >> separator;
    if (separator != "?") return 0;

    string firstToken;
    ss >> firstToken;

    if (firstToken == "type") {
        string typeValue;
        ss >> typeValue;

        if (typeValue == REFRIGERATOR_STATUS) {
            return 2;
        } 
        else if (typeValue == MOST_LIKED) {
            string countKey;
            if (ss >> countKey) {
                if (countKey == "count") {
                    if (!(ss >> count)) return 0; 
                    if (count <= 0) return 0;     
                } else {
                    return 0; 
                }
            } else {
                count = -1;
            }
            return 1;
        }
    }
    
    return 0;
}

void CommandHandler::printFridgeReport(const shared_ptr<Visitor>& visitor) {
    auto fridge = visitor->getFridge();

    sort(fridge.begin(), fridge.end(), [](const auto& a, const auto& b) {
        return a.first->getName() > b.first->getName();
    });

    cout << "Refrigerator inventory for user " << visitor->getUsername() << ":" << endl;
    
    bool hasItems = false;
    for (const auto& item : fridge) {
        if (item.second > 0) {
            hasItems = true; 
            break;
        }
    }
    if (!hasItems) {
        cout << MSG_EMPTY_FRIDGE << endl;
        return;
    }

    for (const auto& item : fridge) {
        if (item.second > 0) {
            cout << item.first->getName() << ":" << item.second << endl;
        }
    }
}

void CommandHandler::handleGetReport(stringstream& ss) {
    int count = -1;
    int reportType = parseReportArgs(ss, count);

    if (reportType == 0) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    if (reportType == 2) {
        if (currentUser_ == nullptr || currentUser_->getRole() != Person::VISITOR) {
            cout << MSG_PERMISSION_DENIED << endl;
            return;
        }
        auto visitor = dynamic_pointer_cast<Visitor>(currentUser_);
        printFridgeReport(visitor);
    } 
    else if (reportType == 1) {
        if (currentUser_ == nullptr || currentUser_->getRole() != Person::CHEF) {
            cout << MSG_PERMISSION_DENIED << endl; 
            return;
        }

        auto chef = dynamic_pointer_cast<Chef>(currentUser_);
        auto myRecipes = chef->getRecipes();

        if (myRecipes.empty()) {
            cout << MSG_NO_RECIPE << endl;
            return;
        }

        sort(myRecipes.begin(), myRecipes.end(), [](const shared_ptr<Recipe>& a, const shared_ptr<Recipe>& b) {
            if (a->getLikes() != b->getLikes()) {
                return a->getLikes() > b->getLikes();
            }
            return a->getName() > b->getName();
        });

        size_t limit = myRecipes.size();
        if (count != -1 && count < (int)limit) {
            limit = count;
        }

        for (size_t i = 0; i < limit; ++i) {
            cout << (i + 1) << ". " << myRecipes[i]->getName() << ": " << myRecipes[i]->getLikes() << " likes" << endl;
        }
    }
}

void CommandHandler::handleDelete(stringstream& ss) {
    string subCommand;
    ss >> subCommand;

    cout << MSG_NOT_FOUND << endl;
}

bool CommandHandler::parseLikeArgs(stringstream& ss, string& recipeName) {
    string separator;
    ss >> separator;
    if (separator != "?") return false;

    string word;
    ss >> word;
    if(word != RECIPE) return false;

    recipeName = parseValue(ss);

    return true;
}

shared_ptr<Recipe> CommandHandler::findRecipe(const string& recipeName) {
    for (const auto& recipe : recipes_) {
        if (recipe->getName() == recipeName) {
            return recipe;
        }
    }
    return nullptr;
}

void CommandHandler::handleLike(stringstream& ss) {
    if (currentUser_ == nullptr || currentUser_->getRole() == Person::CHEF) {
        cout << MSG_PERMISSION_DENIED << endl;
        return;
    }

    string recipeName;
    if (!parseLikeArgs(ss, recipeName)) {
        cout << MSG_BAD_REQUEST << endl;
        return;
    }

    shared_ptr<Recipe> recipe = findRecipe(recipeName);
    if (recipe == nullptr) {
        cout << MSG_NOT_FOUND << endl;
        return;
    }

    recipe->addLike();
    cout << MSG_OK << endl;
}

void CommandHandler::parseAddRecommenderArgs(stringstream& ss, string& name, string& ingredientsStr) {
    string separator;
    ss >> separator;
    if (separator != "?") throw runtime_error(MSG_BAD_REQUEST);

    string key;

    ss >> key;
    if (key != "name") throw runtime_error(MSG_BAD_REQUEST);
    name = parseValue(ss);

    ss >> key;
    if (key != "ingredients") throw runtime_error(MSG_BAD_REQUEST);
    ingredientsStr = parseValue(ss);
}

vector<string> CommandHandler::parseRequiredIngredients(stringstream& ss) {
    vector<string> names;
    string name;

    while (getline(ss, name, ';')) {
        if (findIngredient(name) == nullptr) {
            throw runtime_error(MSG_NOT_FOUND);
        }

        names.push_back(name);
    }
    return names;
}

void CommandHandler::handleAddRecommender(stringstream& ss) {
    try {
        if (currentUser_ == nullptr || currentUser_->getRole() == Person::CHEF) {
            throw runtime_error(MSG_PERMISSION_DENIED);
        }

        string recName, rawIngredientsStr;
        parseAddRecommenderArgs(ss, recName, rawIngredientsStr);

        auto visitor = dynamic_pointer_cast<Visitor>(currentUser_);
        if (visitor->hasRecommender(recName)) {
            throw runtime_error(MSG_ALREADY_EXISTS);
        }

        stringstream ingredientsStream(rawIngredientsStr);

        vector<string> reqIngredients = parseRequiredIngredients(ingredientsStream);

        auto newRec = make_shared<IngredientRecommender>(recName, reqIngredients);
        visitor->addRecommender(newRec);

        cout << MSG_OK << endl;

    } catch (const exception& e) {
        cout << e.what() << endl;
    }
}

void CommandHandler::parseSuggestionArgs(stringstream& ss, string& recipeName, string& ingName, int& amount) {
    string key;

    ss >> key;
    if (key != RECIPE) throw runtime_error(MSG_BAD_REQUEST);
    recipeName = parseValue(ss);

    ss >> key;
    if (key != INGREDIENT) throw runtime_error(MSG_BAD_REQUEST);
    ingName = parseValue(ss);

    ss >> key;
    if (key != AMOUNT) throw runtime_error(MSG_BAD_REQUEST);
    
    if (!(ss >> amount)) {
        throw runtime_error(MSG_BAD_REQUEST);
    }
}

void CommandHandler::handleSuggestion(stringstream& ss) {
    try {
        if (currentUser_ == nullptr || currentUser_->getRole() == Person::CHEF) {
            throw runtime_error(MSG_PERMISSION_DENIED);
        }

        string separator;
        ss >> separator;
        if (separator != "?") throw runtime_error(MSG_BAD_REQUEST);

        string subCommand;
        ss >> subCommand;

        string recipeName, ingName;
        int amount;
        parseSuggestionArgs(ss, recipeName, ingName, amount);

        auto recipe = findRecipe(recipeName);
        if (recipe == nullptr) throw runtime_error(MSG_NOT_FOUND); 

        auto ingredient = findIngredient(ingName);
        if (ingredient == nullptr) throw runtime_error(MSG_NOT_FOUND); 

        if (subCommand == ADD_INGREDIENT) {
            if (recipe->hasIngredient(ingName)) {
                throw runtime_error(MSG_BAD_REQUEST); 
            }
            recipe->addSuggestion(make_shared<AddIngredientSuggestion>(ingredient, amount));

        } else if (subCommand == MODIFY_INGREDIENT) {
            if (!recipe->hasIngredient(ingName)) {
                throw runtime_error(MSG_NOT_FOUND); 
            }
            recipe->addSuggestion(make_shared<ModifyIngredientSuggestion>(ingredient, amount));

        } else {
            throw runtime_error(MSG_BAD_REQUEST);
        }

        cout << MSG_OK << endl;

    } catch (const exception& e) {
        cout << e.what() << endl;
    }
}
