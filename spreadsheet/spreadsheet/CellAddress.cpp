#include "CellAddress.h"
#include <cctype>

using namespace std;

CellAddress::CellAddress()
{
    row = 0;
    column = 0;
}

bool CellAddress::parse(string address)
{
    if (address.length() < 2)
        return false;

    column = toupper(address[0]) - 'A';

    string number = address.substr(1);

    row = stoi(number) - 1;

    if (row < 0 || row >= 10)
        return false;

    if (column < 0 || column >= 10)
        return false;

    return true;
}

int CellAddress::getRow() const
{
    return row;
}

int CellAddress::getColumn() const
{
    return column;
}