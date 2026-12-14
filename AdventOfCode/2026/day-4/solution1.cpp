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
    vector<string> barcodes;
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
            barcodes.push_back(line);
        }
    }

    long long total_instructions = 0;

    for (const string &barcode : barcodes)
    {
        int needed = min_instructions(barcode);
        total_instructions += needed;
        cout << barcode << " -> " << needed << '\n';
    }

    cout << "\nTotal instructions: " << total_instructions << '\n';
    return 0;
}