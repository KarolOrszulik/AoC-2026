#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>
#include <numeric>
#include <unordered_set>

struct Button
{
    long transform(long number)
    {
        long transformed = transform_impl(number);

        if (std::to_string(transformed).length() <= 4)
            return transformed;
        
        return number;
    }

    virtual ~Button() = default;

private:
    virtual long transform_impl(long number) = 0;
};

struct Append : public Button
{
    Append(long value) : value(value) {}

    long transform_impl(long number)
    {
        return number * 10 + value;
    }

private:
    long value;
};

struct Multiply : public Button
{
    Multiply(long value) : value(value) {}

    long transform_impl(long number)
    {
        return number * value;
    }

private:
    long value;
};

struct Divide : public Button
{
    Divide(long value) : value(value) {}

    long transform_impl(long number)
    {
        return number / value;
    }

private:
    long value;
};

struct Swap : public Button
{
    Swap(char from, char to) : from(from), to(to) {}

    long transform_impl(long number)
    {
        std::string str = std::to_string(number);
        for (char& c : str)
            if (c == from)
                c = to;
        return std::stol(str);
    }

private:
    char from, to;
};

struct Octal : public Button
{
    long transform_impl(long number)
    {
        std::stringstream ss;
        std::string octal;

        ss << std::oct << number;
        ss >> octal;

        return std::stol(octal);
    }
};

struct Backspace : public Button
{
    long transform_impl(long number)
    {
        return number / 10;
    }
};

using ButtonList = std::vector<std::unique_ptr<Button>>;

ButtonList load_data(std::istream&& is)
{
    ButtonList buttons;

    std::smatch match;

    std::regex append_regex(R"(\[(\d+)\])");
    std::regex multiply_regex(R"(\[\*(\d+)\])");
    std::regex divide_regex(R"(\[/(\d+)\])");
    std::regex swap_regex(R"(\[(\d)->(\d)\])");
    std::regex octal_regex(R"(\[oct\])");
    std::regex backspace_regex(R"(\[bksp\])");

    for (std::string button; is >> button;)
    {
        if (std::regex_match(button, match, append_regex))
        {
            buttons.emplace_back(std::make_unique<Append>(std::stol(match[1])));
            continue;
        }

        if (std::regex_match(button, match, multiply_regex))
        {
            buttons.emplace_back(std::make_unique<Multiply>(std::stol(match[1])));
            continue;
        }

        if (std::regex_match(button, match, divide_regex))
        {
            buttons.emplace_back(std::make_unique<Divide>(std::stol(match[1])));
            continue;
        }

        if (std::regex_match(button, match, swap_regex))
        {
            char from = std::string(match[1]).front();
            char to   = std::string(match[2]).front();
            buttons.emplace_back(std::make_unique<Swap>(from, to));
            continue;
        }

        if (std::regex_match(button, match, octal_regex))
        {
            buttons.emplace_back(std::make_unique<Octal>());
            continue;
        }

        if (std::regex_match(button, match, backspace_regex))
        {
            buttons.emplace_back(std::make_unique<Backspace>());
            continue;
        }
    }

    return buttons;
}

using TimeSet = std::unordered_set<long>;

TimeSet all_possible_times(ButtonList const& buttons, long start_time, long n_steps = std::numeric_limits<long>::max())
{
    TimeSet set { start_time };

    for (long depth = 0; depth < n_steps; depth++)
    {
        TimeSet new_set;

        for (long t : set)
        {
            for (auto& b : buttons)
            {
                new_set.insert(b->transform(t));
            }
        }

        long prev_size = set.size();
        set.insert(new_set.begin(), new_set.end());
        
        if (set.size() == prev_size)
            break;
    }

    return set;
}


int main()
{
    auto buttons = load_data(std::ifstream {"../input.txt"});

    auto times_1 = all_possible_times(buttons, 0, 3);
    long result_1 = std::accumulate(times_1.begin(), times_1.end(), long {});

    std::cout << result_1 << "\n";

    auto times_2 = all_possible_times(buttons, 0);
    long result_2 = std::accumulate(times_2.begin(), times_2.end(), long {});

    std::cout << result_2 << std::endl;
}
