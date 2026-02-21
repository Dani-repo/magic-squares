#include <iostream>
#include <iomanip> // for std::setw
#include <string>
#include <stdio.h>
#include <vector>
// #include <regex>

void intro()
{
    std::cout << "\x1b[33m";
    std::cout << "*********************************************\n";
    std::cout << "*                                           *\n";
    std::cout << "* MAGIC SQUARE GENERATOR for Any Odd Number *\n";
    std::cout << "* 2025            in C++            by Dani *\n";
    std::cout << "*                                           *\n";
    std::cout << "*********************************************\n\n";
    std::cout << "\x1b[0m";
    std::cout << "Magic square is a square grid of numbers\nwhere the sum of each row/column/diagonal\nhas exactly the same value\n\n";
}

// Global variables
std::vector<std::vector<int>> cell; // 2D vector to hold magic square cells
int size = 0;                       // size of magic square
int row, col = 0;                   // current row and column being processed

// Render the magic square with borders and colors in terminal
// populate the contents of the "cell" 2D vector into a formatted grid
//
void renderSquares()
{
    for (int topBorder = 0; topBorder < size; topBorder++)
    {
        std::cout << "+---";
    }
    std::cout << "+\n";

    for (int row = 1; row <= size; row++)
    {
        for (int col = 1; col <= size; col++)
        {
            std::cout << "|" << "\x1b[33m" << std::setw(3) << cell[row][col] << "\x1b[0m";
        }
        std::cout << "|\n";
        for (int i = 0; i < size; i++)
        {
            std::cout << "+---";
        }
        std::cout << "+\n";
    }
}

void cancelLastPosChange()
{
    // upon invalid move is detected,cancel last position change
    row = row + 1;
    col = col - 1;
}

void checkCell()
{
    // 1. check if out of bounds (top right corner)
    // move down 1 row, same column
    if (row == 0 && col == size + 1)
    {
        // invalid move detected, cancel last position change
        cancelLastPosChange();

        // new move: move down 1 row
        row = row + 1;
        return;
    }

    // 2. check if out of bounds (top)
    // move to bottom/last row, next column on right
    if (row < 1)
    {
        // invalid move detected, cancel last position change
        cancelLastPosChange();

        // new move: move to bottom row, next column
        row = size;
        col = col + 1;
        return;
    }

    // 3. check if out of bounds (right)
    // move to leftmost column, previous row up
    if (col > size)
    {
        // invalid move detected, cancel last position change
        cancelLastPosChange();

        // new move: move to leftmost column, previous row up
        row = row - 1;
        col = 1;
        return;
    }

    // 4. check if cell is occupied
    // move down 1 row, same column
    if (cell[row][col] != 0)
    {
        // invalid move detected, cancel last position change
        cancelLastPosChange();

        // new move: move down 1 row, same column
        row = row + 1;
        return;
    }
}

// move to next cell based on Dani's method
void nextMove()
{
    row = row - 1;
    col = col + 1;
    checkCell();
    return;
}

void fillNumbers()
{
    // start with middle of 1st row - fill 1st number (1)
    row = 1;
    col = (size + 1) / 2;
    cell[row][col] = 1;

    for (int number = 2; number <= size * size; number++)
    {
        nextMove();
        cell[row][col] = number;
    }
}

int main()
{
    int row = 0, col = 0;
    // std::regex validSize("\\d*[13579]\\b");
    size = 0;
    
    // 1. Gets input size of magic square from user
    std::cout<< "\n";
    intro();

    while (true) {
 
        std::string input;
        std::cout << "Q or q to QUIT\n";
        std::cout << "Enter size of magic square (any odd number >= 3) : ";
        std::cin >> input;

        if (input == "Q" || input == "q") {
            std::cout << "\n";
            break;
        }

        try {
            size = std::stoi(input);
        } catch (...) {
            std::cout << "Invalid input. Enter an odd integer >= 3 : \n";
            continue;
        }

        // Check if it's odd number and >= 3
        if (!(size >= 3 && size % 2 != 0)) {
            std::cout << "Invalid input. Must be an odd number >= 3.\n";
            continue;
        }

        // calculate the sum of each row, column, and diagonal
        // magic sum formula: (x^3 + x ) / 2;
        int magicSum = (size * size * size + size) / 2;
        std::cout << "\nSum of each row/column/diagonal is " << "\x1b[33m"<< magicSum << "\x1b[0m" << "\n";

        // 2. initialize 2D vector based on size
        cell.clear();
        cell.resize(size + 1, std::vector<int>(size + 1, 0));

        // 3. Fill magic square with into 2D vector
        fillNumbers();

        // 4. Initialize magic square
        renderSquares();
        std::cout << "\n";
    }

}