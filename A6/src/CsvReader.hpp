#ifndef CSV_READER_HPP
#define CSV_READER_HPP

#include <string>
#include <vector>

using namespace std;

struct Data;

class CsvReader {
public:
    CsvReader(const string& ingredientsFilePath, const string& recipesFilePath, Data& data);
private:
    void ReadIngredientsFile(const string& ingredientsFilePath, Data& data);
    void ReadRecipesFile(const string& recipesFilePath, Data& data);
};

#endif
