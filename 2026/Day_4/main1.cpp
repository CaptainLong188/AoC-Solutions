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

    std::vector<std::string> barcodes;
    std::string line;

    while (std::getline(inputFile, line))
    {
        barcodes.push_back(line);
    }

    int instructions {};

    for (const auto& barcode: barcodes)
    {
        int barcode_length {(int) barcode.length()};

        for (int length = 1; length <= barcode_length; length++) // Try every length possible
        {
            bool flag {true};

            for (int i = 0; i < length; i++)
            {
                int idx {i};

                while (idx < barcode_length && barcode[idx] == '?')
                {
                    idx += length;
                }
                
                if (idx >= barcode_length) { continue; } // All the characters were '?'

                char ch {barcode[idx]}; // All the remaining characters should be equal to this one
                
                for (int j = idx + length; j < barcode_length; j += length)
                {
                    if (barcode[j] == '?') { continue; }
                    if (barcode[j] != ch) { flag = false; break; }
                }

                if (!flag) { break; }
            }

            if (flag)
            {
                instructions += length;
                break;
            }
        }

    }

    std::cout << "Total instructions: " << instructions << '\n';

    return EXIT_SUCCESS;
}