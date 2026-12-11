#include "FormulaEngine.h"
#include "Spreadsheet.h"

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

double FormulaEngine::evaluate(const string& formula, Spreadsheet& sheet)
{
    // Formula evaluation will be implemented
    // in the next step.

    return 0;
}