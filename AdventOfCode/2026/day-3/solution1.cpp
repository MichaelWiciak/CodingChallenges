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

    char x;
    while (myfile >> x)
    {
        cout << x << endl;
        if (x == '#')
        {
            // if i got it, then go say right contirnusly until you find another #
            // then the distanc eyou took to get it, you know ehere to expect the other 2 corners are
            // check those coordinates
            // since you are only ever going right, you should not be double counting.
            // but i cannot parse it as individual characters as the line length matters
            // + have to check for out of bounds, so need to read ita all in into a 2d array. hmm
        }
    }
}