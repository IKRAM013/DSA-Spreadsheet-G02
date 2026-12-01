#include "Spreadsheet.h"
#include <iostream>
#include <iomanip>

using namespace std;


Spreadsheet::Spreadsheet()
{
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLS; j++)
        {
            cells[i][j] = Cell(Position(i, j));
        }
    }
}



void Spreadsheet::display()
{
    cout << "\n====================================================\n";
    cout << "              MINI SPREADSHEET\n";
    cout << "====================================================\n\n";


    cout << setw(5) << " ";


    for (int j = 0; j < MAX_COLS; j++)
    {
        cout << setw(10) << char('A' + j);
    }


    cout << endl;



    for (int i = 0; i < MAX_ROWS; i++)
    {

        cout << setw(3) << i + 1 << "  ";


        for (int j = 0; j < MAX_COLS; j++)
        {
            cout << "|";
            cout << setw(9) << cells[i][j].getData();
        }


        cout << "|" << endl;
    }



    cout << endl;
}



void Spreadsheet::setCell(int row, int col, const string& data)
{
    cells[row][col].setData(data);
}



Cell Spreadsheet::getCell(int row, int col)
{
    return cells[row][col];
}