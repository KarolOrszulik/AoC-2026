#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <ranges>

struct Grid
{
    Grid(std::istream&& is)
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

    std::vector<std::vector<long>> reconstruct_grid() const
    {
        const long SIDE = std::sqrt(neighbors.size());
        std::vector<std::vector<long>> grid(SIDE, std::vector<long>(SIDE));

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

private:
    std::unordered_map<long, std::unordered_set<long>> neighbors;
};

int main()
{
    Grid g(std::ifstream {"../test2.txt"});

    long result_1 = g.get_center();

    auto grid = g.reconstruct_grid();

    long result_2 = 0;

    std::cout << result_1 << '\n' << result_2 << std::endl;
}
