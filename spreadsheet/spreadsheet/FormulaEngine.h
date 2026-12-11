#pragma once

#include <string>

class Spreadsheet;

class FormulaEngine
{
public:

    FormulaEngine();

    bool isFormula(const std::string& text);

    double evaluate(const std::string& formula, Spreadsheet& sheet);
};