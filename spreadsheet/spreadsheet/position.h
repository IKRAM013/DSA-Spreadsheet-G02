#pragma once
#pragma once

#include <string>

class Position
{
public:
    int row;
    int column;

    Position();
    Position(int r, int c);

    std::string toString() const;
};
