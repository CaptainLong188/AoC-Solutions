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
    int freq[6] = {};
    
    for (const auto& ch: str)
    {
        freq[umap[ch]]++;
    } 

    int total_distance { freq[0] * 6 }, last {};

    for (int i = 5; i >= 1; i--)
    {
        if (freq[i] == 0) continue;
        total_distance += (i > last) ? i - last : 6 - last + i;
        total_distance += (freq[i] - 1) * 6;
        last = i;
    }

    std::cout << total_distance << '\n';

    return EXIT_SUCCESS;
}