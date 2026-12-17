#include "Menu.h"
#include "Cell.h"
#include "CellRef.h"
#include "FileManager.h"
#include <iomanip>
#include <iostream>

using namespace std;

// Size of the part of the sheet shown at one time
const int VIEW_COLS = 7;
const int VIEW_ROWS = 15;

// Reads a whole line, so spaces are kept. Returns false when input ends.
bool Menu::readLine(const string& prompt, string& out)
{
    cout << prompt;
    return static_cast<bool>(getline(cin, out));
}

bool Menu::readCell(int& id)
{
    string text;

    if (!readLine("Cell address (example B7): ", text))
        return false;

    if (!CellRef::parse(text, id))
    {
        cout << "Invalid address. Use A1 to Z99.\n";
        return false;
    }

    return true;
}

void Menu::display()
{
    string text;
    int start = 0;   // default view starts at A1

    if (!readLine("Top-left cell (Enter for A1): ", text))
        return;

    if (!text.empty() && !CellRef::parse(text, start))
    {
        cout << "Invalid address.\n";
        return;
    }

    int firstCol = start % CellRef::COLS;
    int firstRow = start / CellRef::COLS;

    cout << '\n' << setw(4) << "";

    for (int c = firstCol; c < firstCol + VIEW_COLS && c < CellRef::COLS; c++)
        cout << '|' << setw(9) << static_cast<char>('A' + c);

    cout << "|\n";

    for (int r = firstRow; r < firstRow + VIEW_ROWS && r < CellRef::ROWS; r++)
    {
        cout << setw(3) << r + 1 << ' ';

        for (int c = firstCol; c < firstCol + VIEW_COLS && c < CellRef::COLS; c++)
        {
            string shown = sheet_.displayValue(r * CellRef::COLS + c);
            cout << '|' << setw(9) << shown.substr(0, 9);
        }

        cout << "|\n";
    }
}

void Menu::editCell()
{
    int id = 0;
    string raw;
    string message;

    if (!readCell(id) || !readLine("Value or formula: ", raw))
        return;

    if (raw.empty())
    {
        cout << "Nothing entered. Use Clear Cell to empty a cell.\n";
        return;
    }

    if (sheet_.setCell(id, raw, message) == SetResult::Ok)
        cout << CellRef::name(id) << " = " << sheet_.displayValue(id) << '\n';
    else
        cout << "Not updated: " << message << '\n';
}

void Menu::inspectCell()
{
    int id = 0;

    if (!readCell(id))
        return;

    const Cell* cell = sheet_.getCell(id);

    if (cell == nullptr)
    {
        cout << CellRef::name(id) << " is empty.\n";
        return;
    }

    cout << "Content: " << cell->raw << '\n';
    cout << "Shows  : " << sheet_.displayValue(id) << '\n';

    if (cell->state == CellState::Error)
        cout << "Error  : " << cell->error << '\n';
}

void Menu::clearCell()
{
    int id = 0;

    if (!readCell(id))
        return;

    cout << (sheet_.clearCell(id) ? "Cell cleared.\n" : "Cell was already empty.\n");
}

void Menu::saveFile()
{
    string path;
    string error;

    if (!readLine("File name: ", path))
        return;

    if (FileManager::save(sheet_, path, error))
        cout << "Saved.\n";
    else
        cout << error << '\n';
}

void Menu::loadFile()
{
    string path;
    string error;
    int loaded = 0;
    int skipped = 0;

    if (!readLine("File name: ", path))
        return;

    if (FileManager::load(sheet_, path, loaded, skipped, error))
        cout << "Loaded " << loaded << " cells, skipped " << skipped << " lines.\n";
    else
        cout << error << '\n';
}

void Menu::run()
{
    string choice;

    while (true)
    {
        cout << "\n========= MINI SPREADSHEET =========\n"
             << "1. Display\n2. Edit Cell\n3. Inspect Cell\n4. Clear Cell\n"
             << "5. Clear All\n6. Save\n7. Load\n8. Exit\n";

        if (!readLine("Enter choice: ", choice) || choice == "8")
            break;

        if (choice == "1")
            display();
        else if (choice == "2")
            editCell();
        else if (choice == "3")
            inspectCell();
        else if (choice == "4")
            clearCell();
        else if (choice == "5")
        {
            string answer;

            if (readLine("Clear the whole sheet? (y/n): ", answer)
                && (answer == "y" || answer == "Y"))
            {
                sheet_.clearAll();
                cout << "Sheet cleared.\n";
            }
        }
        else if (choice == "6")
            saveFile();
        else if (choice == "7")
            loadFile();
        else
            cout << "Invalid choice.\n";
    }

    cout << "Exiting Spreadsheet...\n";
}
