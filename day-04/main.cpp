#include <iostream>
#include <fstream>
#include <numeric>
#include <vector>

std::vector<std::string> load_data(std::istream&& is)
{
    std::vector<std::string> labels;

    for (std::string line; std::getline(is, line); )
    {
        if (!line.empty())
            labels.push_back(std::move(line));
    }

    return labels;
}

bool can_be_printed_in(std::string_view label, long steps)
{
    for (long offset = 0; offset < steps; offset++)
    {
        char expected = '?';

        for (long base = 0; base + offset < label.size(); base += steps)
        {
            long index = base + offset;

            if (label[index] == '?')
                continue;

            if (expected != '?' && label[index] != expected)
                return false;
            
            expected = label[index];
        }
    }

    return true;
}

long total_printing_cost(std::vector<std::string> const& labels)
{
    long total = 0;

    for (auto const& l : labels)
    {
        for (int length = 1; length <= l.size(); length++)
        {
            if (can_be_printed_in(l, length))
            {
                total += length;
                break;
            }
        }
    }

    return total;
}

int main()
{
    auto labels = load_data(std::ifstream {"../test.txt"});

    auto result_1 = total_printing_cost(labels);
    auto result_2 = total_printing_cost(std::vector { std::accumulate(labels.begin(), labels.end(), std::string{}) });

    std::cout << result_1 << "\n" << result_2 << std::endl;
}
