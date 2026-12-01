#include <iostream>
#include <unordered_map>
#include <fstream>
#include <algorithm>
#include <vector>
#include <ranges>

using Frequencies = std::unordered_map<long, size_t>;

Frequencies get_frequencies(std::istream&& st)
{
    Frequencies freqs;

    Frequencies::key_type n;

    while (st >> n)
    {
        freqs[n]++;
    }

    return freqs;
}

int main()
{
    Frequencies f = get_frequencies(std::ifstream {"../input.txt"});

    std::vector<std::pair<long, size_t>> v(f.begin(), f.end());

    std::ranges::sort(v, std::greater{}, &std::pair<long, size_t>::second);

    size_t N = v.size();

    auto result_1 = v[0].first   * v[1].first   * v[2].first;
    auto result_2 = v[N-1].first * v[N-2].first * v[N-3].first;

    std::cout << result_1 << "\n" << result_2 << std::endl;
}
