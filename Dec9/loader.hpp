#pragma once
#include <filesystem>

#include "board.hpp"


Board load_board(const std::filesystem::path &path);
