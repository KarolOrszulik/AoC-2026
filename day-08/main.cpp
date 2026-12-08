#include <iostream>
#include <unordered_map>
#include <fstream>
#include <algorithm>
#include <vector>
#include <ranges>

struct PasswordData
{
    std::string seed;
    long start, length;
};

PasswordData load_data(std::istream&& is)
{
    PasswordData data;
    std::string fluff;

    is  >> fluff >> data.seed
        >> fluff >> fluff >> data.start
        >> fluff >> fluff >> data.length;

    return data;
}

std::string recover_password(PasswordData const& pd)
{
    long min_length = pd.start + pd.length;

    std::string running = pd.seed;

    for (long i = 0; running.length() < min_length; i++)
    {
        for (long j = 2*i; j >= i; j--)
        {
            running.push_back(running[j]);
        }
    }

    return running.substr(pd.start-1, pd.length);
}

int main()
{
    auto pd = load_data(std::ifstream {"../input.txt"});

    auto result_1 = recover_password(pd);

    std::cout << result_1 << "\n";
}
