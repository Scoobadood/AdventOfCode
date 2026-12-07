#pragma once

#include <filesystem>
#include "connection_map.hpp"

ConnectionMap load_connections(const std::filesystem::path &path);
