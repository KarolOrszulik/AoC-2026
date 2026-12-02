#include <iostream>
#include <fstream>
#include <vector>
#include <ranges>
#include <algorithm>

struct Robot
{
    Robot(std::istream&& is)
    {
        long values['y' + 1];
        values['r'] = 6;
        values['o'] = 1;
        values['y'] = 2;
        values['g'] = 3;
        values['b'] = 4;
        values['v'] = 5;

        char c;
        while (is >> c)
        {
            if (c == '\n' || c == '\r')
                continue;

            program.push_back(values[c]);
        }
    }

    long get_path_length()
    {
        long length = 0;
        
        for (auto color : program)
        {            
            length += distance_to(color);
            current_color = color;
        }

        return length;
    }

    long get_longest_path_length()
    {
        current_color = 6;
        std::ranges::sort(program, std::greater{});

        return get_path_length();
    }

private:
    long distance_to(long target)
    {
        long dist = target - current_color;
        if (dist <= 0) dist += 6;
        return dist;
    }

    long current_color = 6;
    std::vector<long> program;
};

int main()
{
    Robot rob(std::ifstream {"../input.txt"});

    auto result_1 = rob.get_path_length();
    auto result_2 = rob.get_longest_path_length();

    std::cout << result_1 << "\n" << result_2 << std::endl;
}
