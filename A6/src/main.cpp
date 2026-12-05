#include "server/server.hpp"
#include "UTCook.hpp"
#include "Chef.hpp"
#include "Ingredient.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

UTCook* systemPtr = nullptr;

class ShowSignup : public RequestHandler {
public:
    Response *callback(Request *req) {
        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        
        ifstream file("static/signup.html");
        if (file) {
            stringstream buffer;
            buffer << file.rdbuf();
            res->setBody(buffer.str());
        } else {
            res->setBody("Error: static/signup.html not found!");
        }
        return res;
    }
};

class DoSignup : public RequestHandler {
public:
    Response *callback(Request *req) {
        string user = req->getBodyParam("username");
        string pass = req->getBodyParam("password");
        string role = req->getBodyParam("role");

        try {
            systemPtr->signup(user, pass, role);
            
            Response *res = Response::redirect("/");
            res->setSessionId(user); 
            return res;

        } catch (const exception& e) {
            Response *res = new Response;
            res->setHeader("Content-Type", "text/html");
            res->setBody(string(e.what()) + "<br></br> <a href='/login'>Login page</a>");
            return res;
        }
    }
};

class ShowHomePage : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        if (username == "") return Response::redirect("/login");

        auto person = systemPtr->findPerson(username);
        if (!person) return Response::redirect("/login");

        string html = "<html><head><title>Dashboard</title></head><body>";
        html += "<h1>Welcome, " + username + "!</h1>";
        html += "<hr>";

        if (person->getRole() == Person::CHEF) {
            html += "<h3>Chef Panel</h3>";
            html += "<ul>";
            html += "<li><a href='/add_recipe'><strong>Add New Recipe</strong></a></li>"; 
            html += "<li><a href='/chef_popular_recipes'>Report of my popular recipes</a></li>";
            html += "</ul>";
        } 
        else {
            html += "<h3>Visitor Panel</h3>";
            html += "<ul>";
            html += "<li><a href='/fridge'>My Fridge</a></li>";
            html += "<li><a href='/suggestion'>Get Meal Suggestion</a></li>";
            html += "<li><a href='/all_recipes'>View All Recipes & Likes</a></li>";
            html += "</ul>";
        }

        html += "<hr>";
        html += "<p><a href='/logout' style='color:red;'>Logout</a></p>";
        html += "</body></html>";

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        res->setBody(html);
        return res;
    }
};

class ShowLogin : public RequestHandler {
public:
    Response *callback(Request *req) {
        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        
        ifstream file("static/login.html");
        if (file) {
            stringstream buffer;
            buffer << file.rdbuf();
            res->setBody(buffer.str());
        } else {
            res->setBody("Error: static/login.html not found!");
        }
        return res;
    }
};

class DoLogin : public RequestHandler {
public:
    Response *callback(Request *req) {
        string user = req->getBodyParam("username");
        string pass = req->getBodyParam("password");
        
        auto person = systemPtr->login(user, pass);

        if (person != nullptr) {
            Response *res = Response::redirect("/");
            res->setSessionId(person->getUsername());

            return res;
        } else {
            Response *res = new Response;
            res->setHeader("Content-Type", "text/html");
            res->setBody("Login Failed. Wrong username or password. <br></br> <a href='/login'>Try Again</a>");
            return res;
        }
    }
};

class LogoutHandler : public RequestHandler {
public:
    Response *callback(Request *req) {
        Response *res = Response::redirect("/login");
        
        res->setSessionId(""); 

        return res;
    }
};

class ShowAddRecipe : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);

        auto chef = dynamic_pointer_cast<Chef>(person);

        if (chef == nullptr) {
            return Response::redirect("/");
        }

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        
        ifstream file("static/add_recipe.html");
        stringstream buffer;
        buffer << file.rdbuf();
        res->setBody(buffer.str());
        return res;
    }
};

class DoAddRecipe : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        auto chef = dynamic_pointer_cast<Chef>(person);

        if (!chef) return Response::redirect("/");

        string title = req->getBodyParam("title");
        string ingText = req->getBodyParam("ingredients");
        string stepsText = req->getBodyParam("steps");

        try {
            vector<pair<shared_ptr<Ingredient>, int>> recipeIngredients;
            
            stringstream ss(ingText);
            string line;
            while (getline(ss, line, '\n')) {
                size_t commaPos = line.find(',');
                if (commaPos == string::npos) continue;

                string name = line.substr(0, commaPos);
                string qtyStr = line.substr(commaPos + 1);
                int quantity = stoi(qtyStr);

                auto ingredientPtr = systemPtr->findIngredient(name);
                
                if (ingredientPtr == nullptr) {
                    throw runtime_error("Ingredient not found in database: " + name);
                }

                recipeIngredients.push_back({ingredientPtr, quantity});
            }

            vector<string> stepsVector;
            stringstream ssSteps(stepsText);
            string stepLine;
            while (getline(ssSteps, stepLine, '\n')) {
                if (!stepLine.empty()) {
                    stepsVector.push_back(stepLine);
                }
            }

            auto newRecipe = make_shared<Recipe>(title, recipeIngredients, stepsVector);
            
            chef->addRecipe(newRecipe);
            systemPtr->addRecipe(newRecipe);

            return Response::redirect("/");

        } catch (const exception& e) {
            Response *res = new Response;
            res->setHeader("Content-Type", "text/html");
            res->setBody("Error: " + string(e.what()) + "<br><a href='/add_recipe'>Try Again</a>");
            return res;
        }
    }
};

class ShowFridge : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        auto visitor = dynamic_pointer_cast<Visitor>(person);

        if (!visitor) return Response::redirect("/");

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");

        ifstream file("static/fridge.html");
        stringstream buffer;
        buffer << file.rdbuf();
        string htmlTop = buffer.str();

        string htmlBottom = "";
        
        htmlBottom += "<h3>Current Inventory</h3>";
        htmlBottom += "<ul>";

        auto fridge = visitor->getFridge();
        if (fridge.empty()) {
            htmlBottom += "<li>Your fridge is empty.</li>";
        } else {
            for (auto& item : fridge) {
                htmlBottom += "<li>" + item.first->getName() + ": " + to_string(item.second) + "</li>";
            }
        }
        
        htmlBottom += "</ul>";

        htmlBottom += "<br><p><a href='/'>Back to Dashboard</a></p>";
        htmlBottom += "</body></html>";

        res->setBody(htmlTop + htmlBottom);
        return res;
    }
};

class DoAddToFridge : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        auto visitor = dynamic_pointer_cast<Visitor>(person);

        if (!visitor) return Response::redirect("/");

        string name = req->getBodyParam("ingredient_name");
        string qtyStr = req->getBodyParam("quantity");

        try {
            int quantity = stoi(qtyStr);
            
            auto ingredient = systemPtr->findIngredient(name);
            
            if (!ingredient) {
                throw runtime_error("Ingredient '" + name + "' not found.");
            }

            visitor->addToFridge(ingredient, quantity);

            return Response::redirect("/fridge");

        } catch (const exception& e) {
            Response *res = new Response;
            res->setHeader("Content-Type", "text/html");
            string errorBody = "<html><body>";
            errorBody += "<h3>Error</h3>";
            errorBody += "<p>" + string(e.what()) + "</p>";
            errorBody += "<p><a href='/fridge'>Try Again</a></p>";
            errorBody += "</body></html>";
            res->setBody(errorBody);
            return res;
        }
    }
};

class ShowSuggestion : public RequestHandler {
public:
    Response *callback(Request *req) {
        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        ifstream file("static/suggestion.html");
        stringstream buffer;
        buffer << file.rdbuf();
        res->setBody(buffer.str());
        return res;
    }
};

class ShowSuggestionResult : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        auto visitor = dynamic_pointer_cast<Visitor>(person);
        if (!visitor) return Response::redirect("/");

        string type = req->getQueryParam("type");
        
        auto recommender = systemPtr->findRecommender(type);

        auto allRecipes = systemPtr->getRecipes();
        
        vector<shared_ptr<Recipe>> results = recommender->recommend(allRecipes, *visitor);

        string html = "<!DOCTYPE html><html><body>";
        html += "<h1>Top 3 Suggestions (" + type + ")</h1>";
        html += "<hr>";
        html += "<ol>";

        int count = 0;
        for (auto& recipe : results) {
            if (count >= 3) break;
            
            html += "<li>";
            html += "<b>" + recipe->getName() + "</b>";
            html += "</li><br>";
            count++;
        }

        if (results.empty()) {
            html += "<li>No matching recipes found.</li>";
        }

        html += "</ol>";
        html += "<hr><br>";
        
        html += "<a href='/suggestion'>Back to recommenders</a>";
        html += "</body></html>";

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        res->setBody(html);
        return res;
    }
};

class DoLike : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        if (username == "") return Response::redirect("/login");

        string recipeName = req->getBodyParam("recipe_name");

        auto recipes = systemPtr->getRecipes();
        for (auto& r : recipes) {
            if (r->getName() == recipeName) {
                r->addLike();
                break;
            }
        }

        return Response::redirect("/all_recipes");
    }
};

class ShowAllRecipes : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        if (!person) return Response::redirect("/");

        string html = "<!DOCTYPE html>";
        html += "<html><body>";
        html += "<h1>All Recipes</h1>";
        html += "<hr>";
        
        html += "<ul>";

        auto recipes = systemPtr->getRecipes();
        sort(recipes.begin(), recipes.end(), [](auto a, auto b) {
            return a->getName() < b->getName();
        });
        for (auto& r : recipes) {
            html += "<li>";
            
            html += "<b>" + r->getName() + "</b>";
            html += " (Likes: " + to_string(r->getLikes()) + ") &nbsp;&nbsp;&nbsp;";

            html += "<form action='/like_recipe' method='POST' style='display:inline;'>";
            html += "<input type='hidden' name='recipe_name' value='" + r->getName() + "'>";
            html += "<button type='submit'>Like</button>";
            html += "</form>";

            html += "</li>";
            html += "<br>";
        }

        html += "</ul>";
        html += "<hr>";
        html += "<br><p><a href='/'>Back to Dashboard</a></p>";
        html += "</body></html>";

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");
        res->setBody(html);
        return res;
    }
};

class ShowChefPopularity : public RequestHandler {
public:
    Response *callback(Request *req) {
        string username = req->getSessionId();
        auto person = systemPtr->findPerson(username);
        if (!person) return Response::redirect("/login");

        auto chef = dynamic_pointer_cast<Chef>(person);
        if (!chef) return Response::redirect("/login");

        Response *res = new Response;
        res->setHeader("Content-Type", "text/html");

        ifstream file("static/chef_popular_recipes.html");
        stringstream buffer;
        buffer << file.rdbuf();
        string htmlTop = buffer.str();

        string htmlBottom = "";
        string countStr = req->getBodyParam("count");

        if (countStr != "") {
            htmlBottom += "<h3>Top " + countStr + " Most Popular Recipes:</h3>";
            htmlBottom += "<ul>";

            int count = stoi(countStr);
            auto myRecipes = chef->getRecipes();

            sort(myRecipes.begin(), myRecipes.end(), [](auto a, auto b) {
                if (a->getLikes() != b->getLikes()) {
                    return a->getLikes() > b->getLikes();
                }
                return a->getName() > b->getName(); 
            });

            int shown = 0;
            for (auto& r : myRecipes) {
                if (shown >= count) break;

                htmlBottom += "<li>";
                htmlBottom += "<b>" + r->getName() + "</b>";
                htmlBottom += " (Likes: " + to_string(r->getLikes()) + ")";
                htmlBottom += "</li><br>";
                
                shown++;
            }
            
            if (myRecipes.empty()) {
                htmlBottom += "<li>No recipes found.</li>";
            }
            htmlBottom += "</ul>";
        } 
        else {
            htmlBottom += "<p><em>Results will appear here...</em></p>";
        }

        htmlBottom += "<hr><br>";
        htmlBottom += "<p><a href='/'>Back to Dashboard</a></p>";
        htmlBottom += "</body></html>";

        res->setBody(htmlTop + htmlBottom);
        return res;
    }
};

void whatToDo(Server server, int port) {
    try {
        server.get("/", new ShowHomePage());

        server.get("/signup", new ShowSignup());
        server.post("/signup", new DoSignup());

        server.get("/login", new ShowLogin());
        server.post("/login", new DoLogin());

        server.get("/logout", new LogoutHandler());

        server.get("/add_recipe", new ShowAddRecipe());
        server.post("/add_recipe", new DoAddRecipe());

        server.get("/fridge", new ShowFridge());
        server.post("/add_to_fridge", new DoAddToFridge());

        server.get("/suggestion", new ShowSuggestion());
        server.get("/suggestion_result", new ShowSuggestionResult());
        
        server.get("/all_recipes", new ShowAllRecipes());
        server.post("/like_recipe", new DoLike());

        server.get("/chef_popular_recipes", new ShowChefPopularity());
        server.post("/chef_popular_recipes", new ShowChefPopularity());

        cout << "Server running on http://localhost:" << port << endl;
        server.run();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
}

int main(int argc, char* argv[]) {
    int port = stoi(argv[1]);
    string ingFile = argv[2];
    string recFile = argv[3];

    systemPtr = new UTCook(ingFile, recFile);
    Server server(port);

    whatToDo(server, port);

    return 0;
}