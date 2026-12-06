#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <unordered_map>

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
                neighbors[from].push_back(to);
                neighbors[to].push_back(from);
            }
        }
    }

    long center()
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

        auto it = std::max_element(
            dist_to_edge.begin(),
            dist_to_edge.end(),
            [](auto kv1, auto kv2) { return kv1.second < kv2.second; }
        );

        return it->first;
    }

private:
    std::unordered_map<long, std::vector<long>> neighbors;
};

int main()
{
    Grid g(std::ifstream {"../input.txt"});

    long result_1 = g.center();
    long result_2 = 0;

    std::cout << result_1 << '\n' << result_2 << std::endl;
}
