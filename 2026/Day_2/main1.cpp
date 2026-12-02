#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main(int argc, char *argv[])
{
    if (argc < 2) { return EXIT_FAILURE; }

    std::ifstream inputFile {argv[1]};

    if (!inputFile.is_open())
    {
        std::cerr << "Could not open " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    std::string str;

    if (!std::getline(inputFile, str))
    {
        return EXIT_FAILURE;
    }

    // The pattern is "roygbv"
    std::unordered_map<char, int> umap = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    int total_distance {}, last {};
    
    for (const auto& ch: str)
    {
        int distance {};
        
        if (umap[ch] > last) { distance = umap[ch] - last; }
        else { distance = (6 - (last - umap[ch])); }
        
        total_distance += distance;
        last = umap[ch];
    }

    std::cout << total_distance << '\n';

    return EXIT_SUCCESS;
}