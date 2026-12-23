#pragma once
// Equivalente di import.h.in di sst-plugininfra con std::filesystem
#include <filesystem>
#include <string>
#include <utility>
namespace fs = std::filesystem;
#define SST_PLUGININFRA_STD_FS 1

inline std::string path_to_string(const fs::path& path)
{
#ifdef _WIN32
    return path.u8string();
#else
    return path.generic_string();
#endif
}

template <typename T> inline fs::path string_to_path(T&& path)
{
#ifdef _WIN32
    return fs::u8path(std::forward<T>(path));
#else
    return fs::path(std::forward<T>(path));
#endif
}

void string_to_path(fs::path) = delete;
