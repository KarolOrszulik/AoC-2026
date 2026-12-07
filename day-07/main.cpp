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
    Solver(std::string const& name)
        : name(name)
    {}

    virtual bool update_location(LocationMap& lm) = 0;

protected:
    std::string name;
};


struct Relative : public Solver
{
    Relative(std::string const& name, Vec2 offset, std::string const& other_name)
        : Solver(name), offset(offset), other_name(other_name)
    {}

    bool update_location(LocationMap& lm)
    {
        Location& location = lm.at(name);
        Location& other = lm.at(other_name);

        if (location.has_value() == other.has_value())
        {
            return false;
        }

        if (!location.has_value())
        {
            location = other.value() + offset;
        }
        else
        {
            other = location.value() - offset;
        }

        return true;
    }
    
private:
    Vec2 offset;
    std::string other_name;
};


struct Between : public Solver
{
    Between(std::string const& name, std::string const& name_a, std::string const& name_b)
        : Solver(name), name_a(name_a), name_b(name_b)
    {}

    bool update_location(LocationMap& lm)
    {
        Location& location = lm.at(name);
        Location& other_a = lm.at(name_a);
        Location& other_b = lm.at(name_b);

        long with_value = location.has_value() + other_a.has_value() + other_b.has_value();

        if (with_value != 2)
        {
            return false;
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

        return true;
    }
    
private:
    std::string name_a, name_b;
};


struct World
{
    LocationMap map;
    std::vector<std::unique_ptr<Solver>> solvers;
};


World load_data(std::istream&& is)
{
    World world;
    auto& [map, solvers] = world;

    std::regex absolure_regex(R"(([A-Z]+) is at (\d+),(\d+))");
    std::regex relative_regex(R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+))");
    std::regex between_regex(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

    std::smatch match;

    for (std::string line; std::getline(is, line);)
    {
        if (std::regex_match(line, match, absolure_regex))
        {
            std::string name = match[1];
            long x = std::stol(match[2]);
            long y = std::stol(match[3]);

            map[name] = {x, y};

            continue;
        }

        if (std::regex_match(line, match, relative_regex))
        {
            std::string name = match[1];
            long x = std::stol(match[2]);
            long y = std::stol(match[3]);
            std::string ref_name = match[4];

            map[name];
            map[ref_name];

            solvers.push_back(std::unique_ptr<Solver>(new Relative(name, {x, y}, ref_name)));

            continue;
        }

        if (std::regex_match(line, match, between_regex))
        {
            std::string name = match[1];
            std::string ref_name_a = match[2];
            std::string ref_name_b = match[3];

            map[name];
            map[ref_name_a];
            map[ref_name_b];

            solvers.push_back(std::unique_ptr<Solver>(new Between(name, ref_name_a, ref_name_b)));

            continue;
        }

        std::cerr << "Unmatched line: " << line << std::endl;
    }

    return world;
}


Vec2 find_node(World& world, std::string const& key)
{
    bool changed = true;

    while (!world.map[key].has_value() && changed)
    {
        changed = false;
        for (auto& s : world.solvers)
        {
            changed |= s->update_location(world.map);
        }
    }

    return world.map[key].value_or({-1, -1});
}


int main()
{
    auto world = load_data(std::ifstream {"../input.txt"});

    auto result_1 = find_node(world, "SHOVEL");

    std::cout << result_1.x << "," << result_1.y << std::endl;
}
