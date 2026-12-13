#include <iostream>
#include <string>
#include "Spreadsheet.h"
#include "CellAddress.h"

using namespace std;

int main()
{
    Spreadsheet sheet;
    CellAddress address;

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
        {
            sheet.display();
            break;
        }

        case 2:
        {
            string cellAddress;
            string value;

            cout << "\nEnter Cell Address (Example A1): ";
            cin >> cellAddress;

            if (!address.parse(cellAddress))
            {
                cout << "Invalid Cell Address!\n";
                break;
            }

            cout << "Enter Value: ";
            cin >> value;

            sheet.setCell(address.getRow(), address.getColumn(), value);

            cout << "\nCell Updated Successfully!\n";

            break;
        }

        case 3:
            cout << "\nSave feature coming soon...\n";
            break;

        case 4:
            cout << "\nLoad feature coming soon...\n";
            break;

        case 5:
            cout << "\nUndo feature coming soon...\n";
            break;

        case 6:
            cout << "\nRedo feature coming soon...\n";
            break;

        case 7:
            cout << "\nExiting Spreadsheet...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}