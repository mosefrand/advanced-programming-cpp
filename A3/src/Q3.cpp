#include <iostream>
#include <vector>
#include <climits>
using namespace std;

const char DOWN = 'd';
const char LEFT = 'l';
const char UP = 'u';
const char RIGHT = 'r';

const char START = 'S';
const char END = 'M';
const char WALL = '1';
const string NO_PATH = "NO_PATH";

void getInputDimensions(int& row, int& col)
{
    cin >> row >> col;
}

void helperStoreMaze (const string& row, int column, vector<vector<char>>& maze, int i = 0, vector<char> current_row = {})
{
    if (i >= column)
    {
        maze.push_back(current_row);
        return;
    }
    current_row.push_back(row[i]);
    helperStoreMaze(row, column, maze, i+1, current_row);
}

void storeMaze (int remaining_rows, int column, vector<vector<char>>& maze)
{
    if (remaining_rows == 0) return;
    string row_str;
    cin >> row_str;
    helperStoreMaze(row_str, column, maze);
    storeMaze(remaining_rows - 1, column, maze);
}

void findStartAndEndPosition (const vector<vector<char>>& maze, pair<int, int>& S_pos, pair<int, int>& M_pos, int i=0, int j=0) {
    if (i >= maze.size()) return;
    if (j >= maze[0].size()) {
        findStartAndEndPosition(maze, S_pos, M_pos, i + 1, 0);
        return;
    }

    if (maze[i][j] == START) S_pos = {i, j};
    if (maze[i][j] == END) M_pos = {i, j};

    findStartAndEndPosition(maze, S_pos, M_pos, i, j + 1);
}

bool isValid (int x, int y, int max_row, int max_col, const vector<vector<char>>& maze, const vector<vector<bool>>& visited)
{
    return x >= 0 && x < max_row &&
           y >= 0 && y < max_col &&
           maze[x][y] != WALL &&
           !visited[x][y];
}

void findShortestPath (int x, int y,
                      pair<int, int> M_pos,
                      const vector<vector<char>>& maze,
                      vector<vector<bool>>& visited,
                      string& shortest_path,
                      string& current_path,
                      size_t& min_length)
{                    
    if (min_length != INT_MAX && current_path.length() >= min_length) {
        return;
    }

    if (x == M_pos.first && y == M_pos.second)
    {
        if (current_path.length() < min_length)
        {
            min_length = current_path.length();
            shortest_path = current_path;
        }
        return;
    }

    visited[x][y] = true;

    int max_row = maze.size();
    int max_col = maze[0].size();

    if (isValid(x + 1, y, max_row, max_col, maze, visited))
    {
        current_path.push_back(DOWN);
        findShortestPath(x + 1, y, M_pos, maze, visited, shortest_path, current_path, min_length);
        current_path.pop_back();
    }

    if (isValid(x, y + 1, max_row, max_col, maze, visited))
    {
        current_path.push_back(RIGHT);
        findShortestPath(x, y + 1, M_pos, maze, visited, shortest_path, current_path, min_length);
        current_path.pop_back();
    }

    if (isValid(x - 1, y, max_row, max_col, maze, visited))
    {
        current_path.push_back(UP);
        findShortestPath(x - 1, y, M_pos, maze, visited, shortest_path, current_path, min_length);
        current_path.pop_back();
    }

    if (isValid(x, y - 1, max_row, max_col, maze, visited))
    {
        current_path.push_back(LEFT);
        findShortestPath(x, y - 1, M_pos, maze, visited, shortest_path, current_path, min_length);
        current_path.pop_back();
    }

    visited[x][y] = false;
}

void printThePath(const string& shortest_path)
{
    if (shortest_path.empty())
    {
        cout << NO_PATH << endl;
    }

    else
    {
        cout << shortest_path << endl;
    }
}

void getEskandarToMilk (const vector<vector<char>>& maze,
                       pair<int, int> S_pos, pair<int, int> M_pos)
{
    int row = maze.size();
    int column = maze[0].size();

    vector<vector<bool>> visited_cells(row, vector<bool>(column, false));

    string shortest_path = "";
    string current_path = "";
    size_t min_length = INT_MAX;
    
    findShortestPath(S_pos.first, S_pos.second, M_pos, maze, visited_cells, shortest_path, current_path, min_length);

    printThePath(shortest_path);
}

int main()
{
    int row, column;
    getInputDimensions(row, column);
    
    vector<vector<char>> maze;
    storeMaze(row, column, maze);

    pair<int, int> S_pos, M_pos;
    findStartAndEndPosition(maze, S_pos, M_pos);
    
    getEskandarToMilk(maze, S_pos, M_pos);
    
    return 0;
}
