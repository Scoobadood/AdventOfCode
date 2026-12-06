#pragma once
#include <filesystem>
#include <vector>

#include "operations.hpp"

std::vector<std::unique_ptr<Operation> > parse_operations(const std::string &op_string);
// Convenience wrapper for above that reads string from a file before parsing it.
std::vector<std::unique_ptr<Operation> > parse_operations_from_file(const std::filesystem::path &path);
