#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

// E, S, W, N
const int dx[4] = {1, 0, -1, 0};
const int dy[4] = {0, -1, 0, 1};

typedef struct 
{
    int x;
    int y;
    int direction;
} Ship;

void turn(Ship& ship, char action, int degrees)
{
    int idx {ship.direction};
    
    if (action == 'R')
    {
        ship.direction = (idx + degrees / 90) % 4;
    }
    else
    {
        ship.direction = (idx - degrees / 90 + 4) % 4;   
    }
}

void forward(Ship& ship, int val)
{
    ship.x += dx[ship.direction] * val;
    ship.y += dy[ship.direction] * val;
}

void process(Ship& ship, char action, int val)
{
    switch (action)
    {
        case 'N': ship.y += val; break;
        case 'S': ship.y -= val; break;
        case 'E': ship.x += val; break;
        case 'W': ship.x -= val; break;
        case 'R': 
        case 'L': turn(ship, action, val); break;
        case 'F': forward(ship, val); break; // Move in the current direction
        default:
            throw std::invalid_argument(std::string("Unkwown action: " + action));
    }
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
    std::string line;
    Ship ship {0, 0, 0}; // Initially east
    
    while (std::getline(inputFile, line))
    {
        char action {line[0]};
        int value {std::stoi(line.substr(1))};
    
        process(ship, action, value);
    }
    
    std::cout << std::abs(ship.x) + std::abs(ship.y) << '\n';    

    return EXIT_SUCCESS;
}