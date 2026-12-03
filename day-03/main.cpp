#include <iostream>
#include <fstream>
#include <vector>
#include <ranges>
#include <algorithm>

struct Forest
{
    Forest(std::istream&& is)
    {
        for (std::string line; std::getline(is, line); height++)
        {
            if (line.empty())
                return;

            width = line.length();

            for (char c : line)
                grid.push_back(c == '#');
        }
    }

    long get_num_squares() const
    {
        long n_squares = 0;

        for (long side = 1; side < std::min(width, height); side++)
        {
            for (long y = 0; y < height - side; y++)
            {
                for (long x = 0; x < width - side; x++)
                {
                    n_squares += at(x, y) && at(x+side, y) && at(x, y+side) && at(x+side, y+side);
                }
            }
        }

        return n_squares;
    }


    long get_num_rotated_squares() const
    {
        long n_squares = 0;

        for (long y = 0; y < height - 1; y++)
        {
            for (long x = 0; x < height - 1; x++)
            {
                if (!at(x, y))
                    continue;

                for (long dy = 0; dy < height - y; dy++)
                {
                    for (long dx = 1; dx < width - x; dx++)
                    {
                        n_squares +=
                            at(x + dx,      y + dy) &&
                            at(x + dx - dy, y + dy + dx) &&
                            at(x - dy,      y + dx);
                    }
                }
            }
        }

        return n_squares;
    }

private:
    bool at(long x, long y) const
    {
        if (x < 0 || x >= width || y < 0 || y >= height)
            return false;

        const long idx = x + y * width;
        return grid[idx];
    }

    std::vector<bool> grid;
    long width, height;
};


int main()
{
    Forest forest(std::ifstream {"../input.txt"});

    auto result_1 = forest.get_num_squares();
    auto result_2 = forest.get_num_rotated_squares();

    std::cout << result_1 << "\n" << result_2 << std::endl;
}
