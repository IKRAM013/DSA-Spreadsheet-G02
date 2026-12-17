#pragma once

#include <string>
#include "Spreadsheet.h"

class FileManager
{
public:
    static bool save(const Spreadsheet& s, const std::string& path, std::string& error);

    static bool load(Spreadsheet& s, const std::string& path,
                     int& loaded, int& skipped, std::string& error);
};
