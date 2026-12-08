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
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (!line.empty())
        {
            grid.push_back(line);
        }
    }

    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());
    long long square_count = 0;

    auto has_tree = [&](int r, int c)
    {
        return r >= 0 && r < rows && c >= 0 && c < cols && grid[r][c] == '#';
    };

    // Each square has 4 directed edges (p1 -> p2) of equal length.
    // Checking all non-zero (dr, dc) in bounds and dividing by 4 counts
    // every unique square—including arbitrary rotations—once.
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            if (!has_tree(r, c))
            {
                continue;
            }

            for (int dr = -rows; dr <= rows; ++dr)
            {
                for (int dc = -cols; dc <= cols; ++dc)
                {
                    if (dr == 0 && dc == 0)
                    {
                        continue;
                    }

                    int r2 = r + dr, c2 = c + dc;
                    int r3 = r - dc, c3 = c + dr;
                    int r4 = r + dr - dc, c4 = c + dc + dr;

                    if (has_tree(r2, c2) && has_tree(r3, c3) && has_tree(r4, c4))
                    {
                        square_count++;
                    }
                }
            }
        }
    }

    cout << "Total squares: " << (square_count / 4) << endl;
    return 0;
}