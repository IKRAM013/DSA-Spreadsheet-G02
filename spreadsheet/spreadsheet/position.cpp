#include "Position.h"

Position::Position()
{
    row = 0;
    column = 0;
}

Position::Position(int r, int c)
{
    row = r;
    column = c;
}

std::string Position::toString() const
{
    char letter = 'A' + column;
    return std::string(1, letter) + std::to_string(row + 1);
}