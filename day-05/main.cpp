#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>
#include <numeric>
#include <unordered_set>
#include <unordered_map>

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

using TimesMap = std::unordered_map<long, long>;

TimesMap all_possible_times(ButtonList const& buttons, long n_steps, long start_time = 0)
{
    TimesMap map { {start_time, n_steps} };

    if (n_steps <= 0)
        return map;

    for (auto const& button : buttons)
    {
        long new_time = button->transform(start_time);
        
        if (map.count(new_time) && map[new_time] >= n_steps)
            continue;
        
        map[new_time] = n_steps;
        TimesMap after_that = all_possible_times(buttons, n_steps - 1, new_time);

        for (auto t : after_that)
            map.insert(t);
    }

    return map;
}


int main()
{
    auto buttons = load_data(std::ifstream {"../input.txt"});

    // std::cout
    //     << buttons[0]->transform(1) << " "
    //     << buttons[1]->transform(2) << " "
    //     << buttons[2]->transform(11) << " "
    //     << buttons[3]->transform(102) << " "
    //     << buttons[4]->transform(123) << " "
    //     << buttons[5]->transform(123) << "\n";

    // auto set_1 = all_possible_times(buttons, 3);
    // auto result_1 = std::accumulate(set_1.begin(), set_1.end(), long {});

    // std::cout << result_1 << "\n";

    for (long depth = 3; depth <= 30; depth++)
    {
        auto map = all_possible_times(buttons, depth);
        // auto result_2 = std::accumulate(set_2.begin(), set_2.end(), long {});
        long result {};
        for (auto [k, v] : map)
        {
            result += k;
        }

        std::cout << depth << (depth < 10 ? ":  " : ": ") << result << "\n";
    }

}
