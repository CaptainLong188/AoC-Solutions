#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    if (argc < 2) { return EXIT_FAILURE; }

    std::ifstream inputFile {argv[1]};

    if (!inputFile.is_open())
    {
        std::cerr << "Could not open " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    std::vector<int> nums;
    std::string line;

    while (std::getline(inputFile, line))
    {
        nums.push_back(std::stoi(line));
    }
    
    // Bucket sort
    int freq[1000] = {}; // All numbers have three digits at most
    std::vector<std::vector<int>> buckets(1000);

    for (const auto& num: nums)
    {
        freq[num]++;
    }
    
    for (int i = 0; i < 1000; i++)
    {
        if (freq[i] != 0) { buckets[freq[i]].push_back(i); }
    }

    int ans {1}, cnt {};

    for (int i = 0; i < 999; i++)
    {   
        if (buckets[i].size() > 0)
        {
            for (const auto& num: buckets[i])
            {
                ans *= num;
                cnt++;
                
                if (cnt == 3)
                {
                    std::cout << ans << '\n';
                    return EXIT_SUCCESS;
                }
            }
        }
    }   

    return EXIT_SUCCESS;
}