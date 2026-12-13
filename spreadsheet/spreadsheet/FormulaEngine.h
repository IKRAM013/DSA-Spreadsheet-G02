#pragma once

#include <string>

class Spreadsheet;

class FormulaEngine
{
public:

    FormulaEngine();

    bool isFormula(const std::string& text);

    double evaluate(const std::string& formula, Spreadsheet& sheet);

private:

    double getCellValue(const std::string& address, Spreadsheet& sheet);

    bool isOperator(char ch);
};