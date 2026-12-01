#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main(int argc, char const *argv[])
{
    string line;
    ifstream myfile("input");
    vector<int> numbers;
    if (myfile.is_open())
    {
        while (getline(myfile, line))
        {
            if (!line.empty())
            {
                numbers.push_back(stoi(line));
            }
        }

        myfile.close();
    }

    // sort the vector

    return 0;
}
