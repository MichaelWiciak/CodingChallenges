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
}