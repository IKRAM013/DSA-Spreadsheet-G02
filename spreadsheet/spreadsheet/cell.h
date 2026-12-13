#pragma once

#include <string>
#include "Position.h"

class Cell
{
private:

    Position position;

    std::string rawData;

    double value;

public:

    Cell();

    Cell(Position pos);


    void setData(const std::string& data);

    std::string getData() const;


    void setValue(double val);

    double getValue() const;


    bool isFormula() const;


    Position getPosition() const;
};