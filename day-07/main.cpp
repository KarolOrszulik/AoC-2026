#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>
#include <numeric>
#include <unordered_set>
#include <unordered_map>
#include <optional>

struct Vec2
{
    long x, y;

    Vec2 operator+(Vec2 other)
    {
        return { x + other.x, y + other.y };
    }

    Vec2 operator-(Vec2 other)
    {
        return { x - other.x, y - other.y };
    }

    Vec2 operator/(long scalar)
    {
        return { x / scalar, y / scalar };
    }
};

using Location = std::optional<Vec2>;
using LocationMap = std::unordered_map<std::string, Location>;


struct Solver
{
    Solver(LocationMap& lm, std::string const& name)
        : location(lm[name])
    {}

    virtual void update_location() = 0;

protected:
    Location& location;
};


struct Absolute : public Solver
{
    Absolute(LocationMap& lm, std::string const& name, Vec2 loc)
        : Solver(lm, name)
    {
        location = loc;
    }

    void update_location() {}
};


struct Relative : public Solver
{
    Relative(LocationMap& lm, std::string const& name, Vec2 offset, std::string const& other_node)
        : Solver(lm, name), offset(offset), other(lm[other_node])
    {}

    void update_location(LocationMap& map)
    {
        if (location.has_value() == other.has_value())
        {
            return;
        }

        if (!location.has_value())
        {
            location = other.value() + offset;
        }
        else
        {
            other = location.value() - offset;
        }
    }
    
private:
    Vec2 offset;
    Location& other;
};


struct Between : public Solver
{
    Between(LocationMap& lm, std::string const& name, std::string const& other_a_name, std::string const& other_b_name)
        : Solver(lm, name), other_a(lm[other_a_name]), other_b(lm[other_b_name])
    {}

    void update_location(LocationMap& map)
    {
        long with_value = location.has_value() + other_a.has_value() + other_b.has_value();

        if (with_value == 0 || with_value == 3)
        {
            return;
        }

        if (!location.has_value())
        {
            location = (other_a.value() + other_b.value()) / 2;
        }
        else if (!other_a.has_value())
        {
            Vec2 diff = other_b.value() - location.value();
            other_a = location.value() - diff;
        }
        else
        {
            Vec2 diff = other_a.value() - location.value();
            other_b = location.value() - diff;
        }
    }
    
private:
    Location& other_a, other_b;
};


struct World
{
    LocationMap lm;
    std::vector<std::unique_ptr<Solver>> solvers;
};


World load_data(std::istream&& is)
{
    World world;

    std::regex absolure_regex(R"(([A-Z]+) is at (\d+),(\d+))");
    std::regex relative_regex(R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z+]))");
    std::regex between_regex(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

    std::smatch match;

    for (std::string line; std::getline(is, line);)
    {
        if (std::regex_match(line, match, absolure_regex))
        {
            std::string node = match[1];
            long x = std::stol(match[2]);
            long y = std::stol(match[3]);

            

            continue;
        }

        if (std::regex_match(line, match, relative_regex))
        {
            std::string node = match[1];
            long x = std::stol(match[2]);
            long y = std::stol(match[3]);
            std::string ref_node = match[4];

            continue;
        }

        if (std::regex_match(line, match, between_regex))
        {
            std::string node = match[1];
            std::string ref_node_1 = match[2];
            std::string ref_node_2 = match[3];

            continue;
        }
    }

    return world;
}

int main()
{
    auto data = load_data(std::ifstream {"../test.txt"});

    long result_1 = 0;
    long result_2 = 0;

    std::cout << result_1 << "\n" << result_2 << std::endl;
}
