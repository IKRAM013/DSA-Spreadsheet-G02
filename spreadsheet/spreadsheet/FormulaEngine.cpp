#include "FormulaEngine.h"
#include "Spreadsheet.h"
#include "CellAddress.h"
#include <cstdlib>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

FormulaEngine::FormulaEngine()
{

}

bool FormulaEngine::isFormula(const string& text)
{
    if (text.empty())
        return false;

    return text[0] == '=';
}

bool FormulaEngine::isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

double FormulaEngine::getCellValue(const string& address, Spreadsheet& sheet)
{
    // Check if it is a number
    bool number = true;

    for (char ch : address)
    {
        if (!isdigit(ch) && ch != '.')
        {
            number = false;
            break;
        }
    }

    if (number)
    {
        return atof(address.c_str());
    }


    CellAddress cell;

    if (!cell.parse(address))
        return 0;


    string value = sheet.getCellData(cell.getRow(), cell.getColumn());


    if (value.empty())
        return 0;


    if (value[0] == '=')
        return sheet.getCell(cell.getRow(), cell.getColumn()).getValue();


    return atof(value.c_str());
}double FormulaEngine::evaluate(const string& formula, Spreadsheet& sheet)
{
    if (!isFormula(formula))
        return atof(formula.c_str());

    string expression = formula.substr(1);

    string left = "";
    string right = "";

    char op = 0;

    int i;

    for (i = 0; i < expression.length(); i++)
    {
        if (isOperator(expression[i]))
        {
            op = expression[i];
            break;
        }

        left += expression[i];
    }

    for (i = i + 1; i < expression.length(); i++)
    {
        right += expression[i];
    }

    double leftValue = getCellValue(left, sheet);
    double rightValue = getCellValue(right, sheet);

    switch (op)
    {
    case '+':
        return leftValue + rightValue;

    case '-':
        return leftValue - rightValue;

    case '*':
        return leftValue * rightValue;

    case '/':
        if (rightValue == 0)
            return 0;

        return leftValue / rightValue;
    }

    return 0;
}