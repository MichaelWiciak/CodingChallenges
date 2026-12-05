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

    // create the distance dict
    const vector<char> letter_waypoints_in_order = {'r', 'o', 'y', 'g', 'b', 'v'};
    int n = letter_waypoints_in_order.size();
    map<string, int> distances_keys;
    int dist;
    string key;
    // map the distance from each letter to another here....
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            dist = (j - i + n) % n;
            if (dist == 0)
            {
                dist = n;
            }
            key = string(1, letter_waypoints_in_order[i]) + letter_waypoints_in_order[j];
            distances_keys[key] = dist;
        }
    }

    string line;
    ifstream myfile("input");
    vector<char> remaining;
    char ch;
    while (myfile >> ch)
    {
        remaining.push_back(ch);
    }

    int total_distance = 0;
    int best_idx, best_dist, distance;
    char previous_waypoint = 'r';
    string candidate_key;

    while (!remaining.empty())
    {
        best_idx = 0;
        best_dist = -1;

        for (size_t i = 0; i < remaining.size(); ++i)
        {
            candidate_key = string(1, previous_waypoint) + remaining[i];
            distance = distances_keys[candidate_key];
            if (distance > best_dist)
            {
                best_dist = distance;
                best_idx = static_cast<int>(i);
            }
        }

        total_distance += best_dist;
        previous_waypoint = remaining[best_idx];
        remaining.erase(remaining.begin() + best_idx);
    }

    cout << total_distance << '\n';
    return 0;
}