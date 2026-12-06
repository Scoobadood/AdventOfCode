#pragma once

#include <filesystem>
#include <map>
#include <vector>

std::map<int, std::vector<int> > load_connections(const std::filesystem::path &path);
