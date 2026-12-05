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

    char current_waypoint;
    int total_distance = 0;
    char previous_waypoint = 'r';
    string temp = "";
    while (myfile >> current_waypoint)
    {
        temp = string(1, previous_waypoint) + current_waypoint;
        total_distance += distances_keys[temp];
        previous_waypoint = current_waypoint;
    }

    cout << total_distance << '\n';
}