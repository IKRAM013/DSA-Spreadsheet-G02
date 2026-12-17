#pragma once

#include <string>
#include "Spreadsheet.h"

class Menu
{
private:
    Spreadsheet sheet_;

    bool readLine(const std::string& prompt, std::string& out);
    bool readCell(int& id);

    void display();
    void editCell();
    void inspectCell();
    void clearCell();
    void saveFile();
    void loadFile();

public:
    void run();
};
