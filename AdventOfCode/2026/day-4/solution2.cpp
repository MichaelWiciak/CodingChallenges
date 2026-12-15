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

int min_instructions(const string &s)
{
    int n = static_cast<int>(s.size());
    bool valid = true;

    for (int k = 1; k <= n; ++k)
    {
        vector<char> slot(k, '?');
        valid = true;

        for (int i = 0; i < n; ++i)
        {
            if (s[i] == '?')
            {
                continue;
            }

            int r = i % k;
            if (slot[r] == '?')
            {
                slot[r] = s[i];
            }
            else if (slot[r] != s[i])
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            return k;
        }
    }

    return n;
}

int main(int argc, char const *argv[])
{
    ifstream myfile("input");
    string giant_barcode;
    string line;

    // if first instructions dont have ??, we know it must be part of the instruction, and you know it so until you get
    // ? or the repetition again...
    // but its messy.

    while (getline(myfile, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (!line.empty())
        {
            giant_barcode += line;
        }
    }

    int needed = min_instructions(giant_barcode);
    cout << "Combined length: " << giant_barcode.size() << '\n';
    cout << "Fewest instructions: " << needed << '\n';

    return 0;
}