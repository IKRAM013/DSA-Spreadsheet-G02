#include "FileManager.h"
#include "Cell.h"
#include "CellRef.h"
#include <fstream>

bool FileManager::save(const Spreadsheet& s, const std::string& path, std::string& error)
{
    std::ofstream file(path);

    if (!file)
    {
        error = "Cannot open file for writing: " + path;
        return false;
    }

    file << "#SHEET_V1\n";

    for (int id = 0; id < CellRef::COLS * CellRef::ROWS; id++)
    {
        const Cell* cell = s.getCell(id);

        if (cell != nullptr && !cell->raw.empty())
            file << CellRef::name(id) << '|' << cell->raw << '\n';
    }

    file.close();

    if (!file)
    {
        error = "Could not finish writing: " + path;
        return false;
    }

    return true;
}

bool FileManager::load(Spreadsheet& s, const std::string& path,
                       int& loaded, int& skipped, std::string& error)
{
    loaded = 0;
    skipped = 0;

    std::ifstream file(path);

    if (!file)
    {
        error = "Cannot open file: " + path;
        return false;
    }

    std::string line;

    if (!std::getline(file, line) || line.substr(0, line.find('\r')) != "#SHEET_V1")
    {
        error = "Not a spreadsheet file (missing #SHEET_V1).";
        return false;
    }

    // Clear only after the header is confirmed, so a wrong file loses nothing
    s.clearAll();

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        std::size_t bar = line.find('|');
        int id = 0;
        std::string message;

        if (bar != std::string::npos
            && CellRef::parse(line.substr(0, bar), id)
            && s.setCell(id, line.substr(bar + 1), message) == SetResult::Ok)
        {
            loaded++;
        }
        else
        {
            skipped++;
        }
    }

    return true;
}
