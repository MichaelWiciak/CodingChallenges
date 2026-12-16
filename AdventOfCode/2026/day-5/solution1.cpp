#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <functional>
#include <map>
#include <queue>
#include <set>

using namespace std;

using ButtonFn = function<long long(long long)>;

long long append_digits(long long val, long long a)
{
    if (val == 0)
    {
        return a;
    }
    string s = to_string(val) + to_string(a);
    return stoll(s);
}

long long replace_digits(long long val, char from_d, char to_d)
{
    string s = to_string(val);
    for (char &ch : s)
    {
        if (ch == from_d)
        {
            ch = to_d;
        }
    }
    return stoll(s);
}

long long to_octal_digits(long long val)
{
    if (val == 0)
    {
        return 0;
    }
    string oct;
    long long n = val;
    while (n > 0)
    {
        oct.push_back(static_cast<char>('0' + (n % 8)));
        n /= 8;
    }
    reverse(oct.begin(), oct.end());
    return stoll(oct);
}

long long backspace_val(long long val)
{
    if (val < 10)
    {
        return 0;
    }
    string s = to_string(val);
    s.pop_back();
    return stoll(s);
}

ButtonFn parse_button(const string &raw)
{
    // Strip surrounding '[' and ']' if present
    string token = raw;
    if (!token.empty() && token.front() == '[')
    {
        token.erase(token.begin());
    }
    if (!token.empty() && token.back() == ']')
    {
        token.pop_back();
    }

    if (token == "oct")
    {
        return [](long long v)
        { return to_octal_digits(v); };
    }
    if (token == "bksp")
    {
        return [](long long v)
        { return backspace_val(v); };
    }

    auto arrow_pos = token.find("->");
    if (arrow_pos != string::npos)
    {
        char a = token.substr(0, arrow_pos)[0];
        char b = token.substr(arrow_pos + 2)[0];
        return [a, b](long long v)
        { return replace_digits(v, a, b); };
    }

    if (!token.empty() && token[0] == '*')
    {
        long long a = stoll(token.substr(1));
        return [a](long long v)
        { return v * a; };
    }

    if (!token.empty() && token[0] == '/')
    {
        long long a = stoll(token.substr(1));
        return [a](long long v)
        { return v / a; };
    }

    long long a = stoll(token);
    return [a](long long v)
    { return append_digits(v, a); };
}

int main(int argc, char const *argv[])
{
    string line;
    ifstream myfile("input");
    if (!myfile.is_open())
    {
        cerr << "Failed to open input file\n";
        return 1;
    }

    vector<ButtonFn> buttons;
    while (getline(myfile, line))
    {
        istringstream iss(line);
        string tok;
        while (iss >> tok)
        {
            buttons.push_back(parse_button(tok));
        }
    }

    const int MAX_PRESSES = 3;
    set<long long> reachable;
    queue<pair<long long, int>> q;

    reachable.insert(0);
    q.push({0, 0});

    while (!q.empty())
    {
        auto [curr, presses] = q.front();
        q.pop();

        if (presses == MAX_PRESSES)
        {
            continue;
        }

        for (const auto &btn : buttons)
        {
            long long next_val = btn(curr);
            if (reachable.insert(next_val).second)
            {
                q.push({next_val, presses + 1});
            }
        }
    }

    long long total = 0;
    for (long long val : reachable)
    {
        total += val;
    }

    cout << total << "\n";
    return 0;
}