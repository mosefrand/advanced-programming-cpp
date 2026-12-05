#include <iostream>
#include <string>
using namespace std;

const string VALID = "yes";
const string INVALID = "no";

bool isValidString(const string& input)
{
  if (input == "a" || input == "b" || input == "aa" || input == "cc" || input == "ba")
    return true;

  bool result = false;

  if (input.size() >= 2 && (input.substr(0, 2) == "aa" || input.substr(0, 2) == "ca"))
  {
    string rest = input.substr(2);
    result |= isValidString(rest);
  }

  if (input.front() == 'b')
  {
    string rest = input.substr(1);
    result |= isValidString(rest);
  }

  if (input.size() >= 2 && input.front() == 'a' && input.back() == 'a')
  {
    string rest = input.substr(1, (input.size() - 2));
    result |= isValidString(rest);
  }

  if (input.size() >= 2 && input.front() == 'c' && input.back() == 'b')
  {
    string rest = input.substr(1, (input.size() - 2));
    result |= isValidString(rest);
  }

  if (input.size() >= 3 && input.front() == 'a' && input.substr(input.size() - 2) == "bb")
  {
    string rest = input.substr(1, (input.size() - 3));
    result |= isValidString(rest);
  }
  
  return result;
}

int main()
{
  string input;
  cin >> input;

  cout << (isValidString(input) ? VALID : INVALID) << endl;
}
