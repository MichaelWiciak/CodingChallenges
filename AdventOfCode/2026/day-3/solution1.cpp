#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main()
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
    long long square_count = 0;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            if (grid[r][c] == '#')
            {
                for (int d = 1; c + d < cols && r + d < rows; ++d)
                {
                    // Check if the other 3 corners also contain trees:
                    // Top-right: grid[r][c + d]
                    // Bottom-left: grid[r + d][c]
                    // Bottom-right: grid[r + d][c + d]
                    if (grid[r][c + d] == '#' &&
                        grid[r + d][c] == '#' &&
                        grid[r + d][c + d] == '#')
                    {

                        square_count++;
                    }
                }
            }
        }
    }

    cout << "squares found: " << square_count << endl;
    return 0;
}