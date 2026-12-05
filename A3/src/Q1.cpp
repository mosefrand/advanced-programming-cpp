#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <climits>
using namespace std;

struct Cheapest {
    int value;
    int sellerIndex;
};

int howManySellers()
{
  int seller_numbers;
  cin >> seller_numbers;
  cin.ignore(); // consume newline

  return seller_numbers;
}

int howManyCircles()
{
  int buy_times;
  cin >> buy_times;
  
  return buy_times;
}

void extractWords(istringstream& iss, vector<string>& words)
{
  string word;
  if(iss >> word)
  {
    words.push_back(word);
    extractWords(iss, words);
  }
}

void pushPricesIntoVector(const vector<string>& words, vector<int>& prices, int i = 0)
{
  if(i >= words.size()) return;
  prices.push_back(stoi(words[i]));
  pushPricesIntoVector(words, prices, i + 1);

}

void sortPrices(vector<int>& prices)
{
  sort(prices.begin(), prices.end());
}

void processSellers(int remaining, vector<vector<int>>& all_sellers)
{
  if(remaining == 0) return;
  
  string seller_info;
  getline(cin, seller_info);
  istringstream iss(seller_info);
  vector<string> input_words;
  extractWords(iss, input_words);

  int products_count = stoi(input_words[0]);
  input_words.erase(input_words.begin());

  vector<int> prices;
  pushPricesIntoVector(input_words, prices);
  sortPrices(prices);
  all_sellers.push_back(prices);

  processSellers(remaining - 1, all_sellers);
}

void storeBudgetOfCircles(int remaining, vector<int>& budgets)
{
  if(remaining == 0) return;
  int budget;
  cin >> budget;
  budgets.push_back(budget);
  storeBudgetOfCircles(remaining - 1, budgets);
}

Cheapest helperFindCheapestItem(const vector<int>& prices, int sellerIndex, int currentMin, int i = 0) {
    if (i >= prices.size()) return {currentMin, sellerIndex};
    int newMin = (prices[i] < currentMin ? prices[i] : currentMin);
    return helperFindCheapestItem(prices, sellerIndex, newMin, i + 1);
}

Cheapest findCheapestItem(const vector<vector<int>>& sellers_products, int currentMin = INT_MAX, int sellerIndex = -1, int i = 0) {
    if (i >= sellers_products.size()) return {currentMin, sellerIndex};
    Cheapest candidate = helperFindCheapestItem(sellers_products[i], i, INT_MAX);
    if (candidate.value < currentMin) {
        return findCheapestItem(sellers_products, candidate.value, i, i + 1);
    }
    return findCheapestItem(sellers_products, currentMin, sellerIndex, i + 1);
}

void eraseValue(vector<int>& products, int value, int i = 0)
{
  if (i >= products.size()) return;
  if (products[i] == value)
  {
    products.erase(products.begin() + i);
    return;
  }
  eraseValue(products, value, i + 1);
}

void purchaseCheapestItems(vector<int>& budgets,
                           vector<vector<int>>& sellers_products,
                           vector<vector<int>>& purchased_items,
                           int round = 0)
{
    if (round >= budgets.size()) return;

    Cheapest cheapest_item = findCheapestItem(sellers_products);
    if (cheapest_item.sellerIndex == -1) return; // no items left

    if (budgets[round] >= cheapest_item.value) {
        budgets[round] -= cheapest_item.value;
        purchased_items[round].push_back(cheapest_item.value);
        eraseValue(sellers_products[cheapest_item.sellerIndex], cheapest_item.value);

        purchaseCheapestItems(budgets, sellers_products, purchased_items, round);
    } else {
        if (round + 1 < budgets.size())
        {
          budgets[round + 1] += budgets[round];
        } 
        purchaseCheapestItems(budgets, sellers_products, purchased_items, round + 1);
    }
}

void helperPrintPurchases(const vector<int>& purchased_items, int i = 0)
{
  if (i >= purchased_items.size()) return;
  cout << purchased_items[i] << " ";
  helperPrintPurchases(purchased_items, i + 1);
}

void printPurchases(const vector<vector<int>>& purchased_items, int i = 0)
{
  if (i >= purchased_items.size()) return;
  cout << purchased_items[i].size() << " ";
  helperPrintPurchases(purchased_items[i]);
  cout << '\n';
  printPurchases(purchased_items, i + 1);
}

void whatToDo(vector<vector<int>>& sellers_data, int buy_times, vector<int>& budgets)
{
  vector<vector<int>> purchased_items(buy_times);
  purchaseCheapestItems(budgets, sellers_data, purchased_items);

  printPurchases(purchased_items);
}

int main()
{
  int seller_numbers = howManySellers();

  vector<vector<int>> sellers_data;
  processSellers(seller_numbers, sellers_data);
  
  int buy_times = howManyCircles();
  
  vector<int> budgets;
  storeBudgetOfCircles(buy_times, budgets);
  
  whatToDo(sellers_data, buy_times, budgets);
}
