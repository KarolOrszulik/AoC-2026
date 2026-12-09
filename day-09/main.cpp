#include <iostream>
#include <unordered_map>
#include <fstream>
#include <vector>

enum class Connection
{
    CANT,
    MAY,
    MUST
};

struct Cell
{
    Connection n, e, s, w;

    static Cell from_char(char c)
    {
        return get_map().at(c);
    }

    char to_char()
    {
        for (auto& [ch, cell] : get_map())
        {
            if (cell.n == n && cell.e == e && cell.s == s && cell.w == w)
                return ch;
        }
        return '*';
    }

    long base_time()
    {
        static const std::unordered_map<char, long> times {
            { '|', 2 },
            { '-', 3 },
            { 'F', 5 },
            { '7', 7 },
            { 'L', 11 },
            { 'J', 13 }
        };

        char my_char = to_char();

        if (times.count(my_char))
            return times.at(to_char());
        
        return 0;
    }

    bool try_determine()
    {
        long musts = count_types(Connection::MUST);
        long cants = count_types(Connection::CANT);

        if (musts == 2)
        {
            if (n == Connection::MAY) n = Connection::CANT;
            if (e == Connection::MAY) e = Connection::CANT;
            if (s == Connection::MAY) s = Connection::CANT;
            if (w == Connection::MAY) w = Connection::CANT;

            return true;
        }

        if (cants == 2)
        {
            if (n == Connection::MAY) n = Connection::MUST;
            if (e == Connection::MAY) e = Connection::MUST;
            if (s == Connection::MAY) s = Connection::MUST;
            if (w == Connection::MAY) w = Connection::MUST;

            return true;
        }
        
        return false;
    }

private:

    static std::unordered_map<char, Cell> get_map()
    {
        static const std::unordered_map<char, Cell> cells = {   
            {'#', Cell { Connection::CANT, Connection::CANT, Connection::CANT, Connection::CANT } },
            {'.', Cell { Connection::MAY,  Connection::MAY,  Connection::MAY,  Connection::MAY  } },
            {'|', Cell { Connection::MUST, Connection::CANT, Connection::MUST, Connection::CANT } },
            {'-', Cell { Connection::CANT, Connection::MUST, Connection::CANT, Connection::MUST } },
            {'F', Cell { Connection::CANT, Connection::MUST, Connection::MUST, Connection::CANT } },
            {'7', Cell { Connection::CANT, Connection::CANT, Connection::MUST, Connection::MUST } },
            {'L', Cell { Connection::MUST, Connection::MUST, Connection::CANT, Connection::CANT } },
            {'J', Cell { Connection::MUST, Connection::CANT, Connection::CANT, Connection::MUST } },
        };

        return cells;
    }

    long count_types(Connection conn)
    {
        return
            (n == conn) +
            (e == conn) +
            (s == conn) +
            (w == conn);
    }
};

struct PCB
{
    PCB(std::istream&& is)
    {
        for (std::string line; std::getline(is, line); height++)
        {
            if (line.empty()) continue;

            width = line.length();

            for (char c : line)
            {
                cells.push_back(Cell::from_char(c));
            }
        }
    }

    void fix()
    {
        long prev_determined = 0;
        while (true)
        {
            long determined = 0;

            for (long y = 0; y < height; y++)
            {
                for (long x = 0; x < width; x++)
                {
                    Cell& up    = at(x, y-1);
                    Cell& right = at(x+1, y);
                    Cell& down  = at(x, y+1);
                    Cell& left  = at(x-1, y);

                    Cell& me = at(x, y);

                    if (me.n == Connection::MAY) me.n = up.s;
                    if (me.e == Connection::MAY) me.e = right.w;
                    if (me.s == Connection::MAY) me.s = down.n;
                    if (me.w == Connection::MAY) me.w = left.e;

                    determined += me.try_determine();
                }
            }

            if (determined == prev_determined)
                return;
            
            prev_determined = determined;
        }        
    }

    void print(std::ostream& os)
    {
        for (long y = 0; y < height; y++)
        {
            for (long x = 0; x < width; x++)
            {
                Cell& me = at(x, y);
                os << me.to_char();
            }
            os << "\n";
        }
    }

    long print_time()
    {
        long total_time = 0;
        for (long y = 0; y < height; y++)
        {
            for (long x = 0; x < width; x++)
            {
                long base_time = at(x, y).base_time();
                total_time += base_time * (1 + y + 1000 * x);
            }
        }
        return total_time;
    }

private:
    Cell& at(long x, long y)
    {
        static Cell out_of_bounds = Cell::from_char('#');

        if (x < 0 || x >= width || y < 0 || y >= height)
        {
            return out_of_bounds;
        }

        long index = x + y * width;
        return cells[index];
    }

    long width = 0, height = 0;
    std::vector<Cell> cells;
};

int main()
{
    PCB pcb(std::ifstream {"../input.txt"});

    pcb.fix();

    auto result_1 = pcb.print_time();
    std::cout << result_1 << std::endl;
}
