#pragma once

#include <string>

class ExpressionTree;

enum class CellState { Number, Text, Formula, Error };

class Cell
{
public:
    int id;
    std::string raw;
    CellState state;
    double value;
    std::string error;
    ExpressionTree* tree;   // owned by the cell, nullptr if not a formula

    Cell(int id);
    ~Cell();

    Cell(const Cell&) = delete;
    Cell& operator=(const Cell&) = delete;
};
