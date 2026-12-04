#pragma once

#include <fstream>
#include <vector>

bool load_input(const std::filesystem::path &file_path, uint32_t &width, uint32_t &height,
                       std::vector<std::string> &grid);
