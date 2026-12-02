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
    string line;
    ifstream myfile("input");

    map<int, int> counts;
    int x;
    while (myfile >> x)
    {
        ++counts[x];
    }

    using Entry = std::pair<int, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> top3;

    for (const auto &[val, cnt] : counts)
    {
        top3.push({cnt, val});
        if (top3.size() > 3)
        {
            top3.pop();
        }
    }

    vector<Entry> result;
    while (!top3.empty())
    {
        result.push_back(top3.top());
        top3.pop();
    }
    for (auto it = result.rbegin(); it != result.rend(); ++it)
    {
        cout << it->second << " (" << it->first << ")\n";
    }

    return 0;
}
