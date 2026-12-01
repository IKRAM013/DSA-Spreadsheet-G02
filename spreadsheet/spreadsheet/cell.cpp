#include "Cell.h"

Cell::Cell()
{
    position = Position(0, 0);
    rawData = "";
    value = 0;
}

Cell::Cell(Position pos)
{
    position = pos;
    rawData = "";
    value = 0;
}

void Cell::setData(const std::string& data)
{
    rawData = data;
}

std::string Cell::getData() const
{
    return rawData;
}

void Cell::setValue(double val)
{
    value = val;
}

double Cell::getValue() const
{
    return value;
}

Position Cell::getPosition() const
{
    return position;
}