#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <functional>
#include <map>
#include <queue>

using namespace std;

int main(int argc, char const *argv[])
{
    ifstream myfile("input");
    vector<string> grid;
    string line;

    while (getline(myfile, line))
    {
        if (!line.empty())
        {
            grid.push_back(line);
        }
    }

    int rows = grid.size();
    int cols = grid[0].size();

    for (int i = 0; i < rows; i++)
    {
        cout << grid[i] << endl;
    }
}