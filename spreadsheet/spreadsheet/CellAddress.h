#pragma once

#include <string>

using namespace std;

class CellAddress
{
private:
    int row;
    int column;

public:
    CellAddress();

    bool parse(string address);

    int getRow() const;

    int getColumn() const;
};
