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
    vector<char> letter_waypoints_in_order = {'r', 'o', 'y', 'g', 'b', 'v'};
    map<string, int> distances_keys;
    // map the distance from each letter to another here....

    string line;
    ifstream myfile("input");

    char current_waypoints;
    int total_distance = 0;
    char previous_waypoint = 'r';
    string temp = "";
    while (myfile >> current_waypoints)
    {
        temp = previous_waypoint + current_waypoints;
        total_distance += distances_keys[temp];
    }
}