#pragma once

#include "Cell.h"

const int MAX_ROWS = 10;
const int MAX_COLS = 10;

class Spreadsheet
{
private:
    Cell cells[MAX_ROWS][MAX_COLS];

public:
    Spreadsheet();

    void display();

    void setCell(int row, int col, const std::string& data);

    Cell& getCell(int row, int col);

    std::string getCellData(int row, int col);
};