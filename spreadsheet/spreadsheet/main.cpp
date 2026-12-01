#include <iostream>
#include <string>
#include "Spreadsheet.h"

using namespace std;

int main()
{
    Spreadsheet sheet;

    int choice;

    do
    {
        cout << "\n=========================================\n";
        cout << "          MINI SPREADSHEET\n";
        cout << "=========================================\n";

        cout << "1. Display Spreadsheet\n";
        cout << "2. Edit Cell\n";
        cout << "3. Save Spreadsheet\n";
        cout << "4. Load Spreadsheet\n";
        cout << "5. Undo\n";
        cout << "6. Redo\n";
        cout << "7. Exit\n";

        cout << "=========================================\n";
        cout << "Enter choice: ";
        cin >> choice;


        switch (choice)
        {
        case 1:
            sheet.display();
            break;


        case 2:
        {
            int row;
            char column;
            string value;


            cout << "Enter Row (1-10): ";
            cin >> row;


            cout << "Enter Column (A-J): ";
            cin >> column;


            cout << "Enter Value: ";
            cin >> value;


            row = row - 1;
            column = toupper(column);

            int col = column - 'A';


            if (row >= 0 && row < 10 && col >= 0 && col < 10)
            {
                sheet.setCell(row, col, value);

                cout << "Cell Updated Successfully!\n";
            }
            else
            {
                cout << "Invalid Cell Position!\n";
            }

            break;
        }


        case 3:
            cout << "Save feature coming soon...\n";
            break;


        case 4:
            cout << "Load feature coming soon...\n";
            break;


        case 5:
            cout << "Undo feature coming soon...\n";
            break;


        case 6:
            cout << "Redo feature coming soon...\n";
            break;


        case 7:
            cout << "Exiting Spreadsheet...\n";
            break;


        default:
            cout << "Invalid choice!\n";
        }


    } while (choice != 7);


    return 0;
}