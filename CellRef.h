#pragma once

#include <cctype>
#include <string>

// Converts between names ("B7") and ids. Columns A-Z, rows 1-99.
// id = (row - 1) * 26 + column, so A1 = 0 and Z99 = 2573.
namespace CellRef
{
    const int COLS = 26;
    const int ROWS = 99;

    inline bool parse(const std::string& text, int& id)
    {
        if (text.length() < 2 || text.length() > 3)
            return false;

        int column = std::toupper(static_cast<unsigned char>(text[0])) - 'A';

        if (column < 0 || column >= COLS)
            return false;

        int row = 0;

        for (std::size_t i = 1; i < text.length(); i++)
        {
            if (!std::isdigit(static_cast<unsigned char>(text[i])))
                return false;

            row = row * 10 + (text[i] - '0');
        }

        if (row < 1 || row > ROWS)
            return false;

        id = (row - 1) * COLS + column;
        return true;
    }

    inline std::string name(int id)
    {
        return std::string(1, static_cast<char>('A' + id % COLS))
            + std::to_string(id / COLS + 1);
    }
}
