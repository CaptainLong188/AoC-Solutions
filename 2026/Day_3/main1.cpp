#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int count_squares(std::vector<std::string>& grid, int r, int c)
{
    int rows {(int) grid.size()}, cols {(int) grid[0].size()};
    int cnt {};

    for (int d = 1; d < rows - r; d++)
    {   
        if (c + d < cols && grid[r + d][c] == '#' && grid[r][c + d] == '#' && grid[r + d][c + d] == '#') { cnt++; }
    }

    return cnt;
}

int main(int argc, char *argv[])
{
    if (argc < 2) { return EXIT_FAILURE; }

    std::ifstream inputFile {argv[1]};

    if (!inputFile.is_open())
    {
        std::cerr << "Could not open " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    std::vector<std::string> map;
    std::string line;

    while (std::getline(inputFile, line))
    {
        map.push_back(line);
    }

    int squares {};
    int rows {(int) map.size()}, cols {(int) map[0].size()};
    
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (map[i][j] == '#')
            {
                squares += count_squares(map, i, j);
            }
        }
    }

    std::cout << squares << '\n';

    return EXIT_SUCCESS;
}