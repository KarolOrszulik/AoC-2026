#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <ranges>

using Grid = std::vector<std::vector<long>>;
using Coord = std::pair<long, long>;
using CoordMap = std::unordered_map<long, Coord>;

struct Wiring
{
    Wiring(std::istream&& is)
    {
        for (std::string line; std::getline(is, line); )
        {
            std::istringstream iss(line);
            long from;
            iss >> from;

            char delim;
            long to;
            while (iss >> delim >> to)
            {
                neighbors[from].insert(to);
                neighbors[to].insert(from);
            }
        }
    }

    long side_length() const
    {
        return std::sqrt(neighbors.size());
    }

    long get_center() const
    {
        std::unordered_map<long, long> dist_to_edge;

        for (auto [node, nei] : neighbors)
        {
            dist_to_edge[node] = nei.size() < 4 ? 0 : neighbors.size();
        }

        for (int i = 0; i*i < neighbors.size(); i++)
        {
            for (auto [node, nbs] : neighbors)
            {
                auto& my_dist = dist_to_edge[node];
                for (auto nb : nbs)
                {
                    my_dist = std::min(my_dist, 1 + dist_to_edge[nb]);
                }
            }
        }

        auto it = std::ranges::max_element(
            dist_to_edge,
            [](auto kv1, auto kv2) { return kv1.second < kv2.second; }
        );

        return it->first;
    }

    Grid reconstruct_grid() const
    {
        const long SIDE = side_length();
        Grid grid(SIDE, std::vector<long>(SIDE));

        std::unordered_set<long> corners, edges, interior;

        for (auto [node, nbs] : neighbors)
        {
            switch (nbs.size())
            {
                case 2: corners.insert(node); break;
                case 3: edges.insert(node); break;
                case 4: interior.insert(node); break;
            }
        }

        // top-left corner
        auto it = corners.begin();
        grid[0][0] = *it;
        corners.erase(it);

        for (auto c : corners)
        {
            edges.insert(c);
        }

        // rest of top edge
        for (long x = 1; x < SIDE; x++)
        {
            auto it = std::ranges::find_if(edges, [&, this](long e) { 
                return neighbors.at(e).count(grid[0][x-1]);
            });
            grid[0][x] = *it;
            edges.erase(it);
        }

        for (auto e : edges)
        {
            interior.insert(e);
        }

        // rest of grid
        for (long y = 1; y < SIDE; y++)
        {
            auto it = std::ranges::find_if(interior, [&, this](long n) { 
                return neighbors.at(n).count(grid[y-1][0]);
            });
            grid[y][0] = *it;
            interior.erase(it);

            for (long x = 1; x < SIDE; x++)
            {
                auto it = std::ranges::find_if(interior, [&, this](long n) {
                    bool v = neighbors.at(n).count(grid[y-1][x]);
                    bool h = neighbors.at(n).count(grid[y][x-1]);
                    return v && h;
                });
                grid[y][x] = *it;
                interior.erase(it);
            }
        }

        return grid;
    }

    std::unordered_map<long, std::unordered_set<long>> neighbors;
};


CoordMap grid_to_coords(Grid const& grid, std::unordered_set<long> const& filter)
{
    std::unordered_map<long, std::pair<long, long>> coords;
    for (long y = 0; y < grid.size(); y++)
    {
        for (long x = 0; x < grid[y].size(); x++)
        {
            long value = grid[y][x];
            if (filter.count(value))
                coords[value] = std::pair {x, y};
        }
    }
    return coords;
}


Grid rotate_cw(Grid const& grid)
{
    Grid new_grid = grid;
    const long SIDE = grid.size();

    for (long y = 0; y < grid.size(); y++)
    {
        for (long x = 0; x < grid[y].size(); x++)
        {
            new_grid[x][SIDE - y - 1] = grid[y][x];
        }
    }

    return new_grid;
}


Grid transpose(Grid const& grid)
{
    Grid new_grid = grid;
    const long SIDE = grid.size();

    for (long y = 0; y < grid.size(); y++)
    {
        for (long x = 0; x < grid[y].size(); x++)
        {
            new_grid[x][y] = grid[y][x];
        }
    }

    return new_grid;
}


std::pair<long, long> find_location(Grid const& grid, long target, Coord t1, Coord t2, Coord t3)
{
    std::vector<Grid> grids { grid };

    for (int i = 0; i < 3; i++)
    {
        grids.push_back(rotate_cw(grids.back()));
    }

    grids.push_back(transpose(grid));

    for (int i = 0; i < 3; i++)
    {
        grids.push_back(rotate_cw(grids.back()));
    }


    for (auto const& g : grids)
    {
        CoordMap cm = grid_to_coords(g, {1,2,3,target});

        std::pair offset = {t1.first - cm[1].first, t1.second - cm[1].second};

        std::pair o2 = {cm[2].first + offset.first, cm[2].second + offset.second};
        std::pair o3 = {cm[3].first + offset.first, cm[3].second + offset.second};

        if (o2 == t2 && o3 == t3)
        {
            std::pair ot = {cm[target].first + offset.first, cm[target].second + offset.second};
            return ot;
        }
    }

    return {-1, -1};
}


int main()
{
    Wiring g(std::ifstream {"../input.txt"});

    long  result_1 = g.get_center();

    // Coord result_2 = find_location(g.reconstruct_grid(), 7, {11,20}, {10,22}, {12,20});
    Coord result_2 = find_location(g.reconstruct_grid(), 2026, {47,30}, {29,59}, {56,35});

    std::cout << result_1 << '\n' << result_2.first << "," <<result_2.second << std::endl;
}
