#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

typedef struct 
{
    int x;
    int y;
} Point;

void turnRight90(Point& p)
{
    int temp {p.x};
    p.x = p.y;
    p.y = -temp;
}

void turnLeft90(Point& p)
{
    int temp {p.x};
    p.x = -p.y;
    p.y = temp;
}

void turn(Point& waypoint, char action, int val)
{
    if (action == 'R') { for (int i = 0; i < val/ 90; i++) { turnRight90(waypoint); }}
    else { for (int i = 0; i < val/ 90; i++) { turnLeft90(waypoint); }}
}

void forward(Point& ship, const Point& waypoint, int val)
{
    ship.x += waypoint.x * val;
    ship.y += waypoint.y * val;
}

void process(Point& ship, Point& waypoint, char action, int val)
{
    switch (action)
    {
        case 'N': waypoint.y += val; break;
        case 'S': waypoint.y -= val; break;
        case 'E': waypoint.x += val; break;
        case 'W': waypoint.x -= val; break;
        case 'R': 
        case 'L': turn(waypoint, action, val); break;
        case 'F': forward(ship, waypoint, val); break;
        default:
            throw std::invalid_argument(std::string("Unknown action: ") + action);    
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
    Point ship {0, 0};
    Point waypoint {10, 1}; // 10 units east and 1 north
    
    while (std::getline(inputFile, line))
    {
        char action {line[0]};
        int value {std::stoi(line.substr(1))};
    
        process(ship, waypoint, action, value);

        // std::cout << "Ship: " << "x: " << ship.x << " y: " << ship.y << '\n';
        // std::cout << "Waypoint: " << "x: " << waypoint.x << " y: " << waypoint.y << '\n';
    }   
    
    std::cout << std::abs(ship.x) + std::abs(ship.y) << '\n';    

    return EXIT_SUCCESS;
}