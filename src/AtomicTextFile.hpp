#pragma once

#include <atomic>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace resonance {
inline bool write_atomic_text(const std::filesystem::path& path, std::string_view text) {
    if (path.filename().empty()) return false;
    std::error_code error;
    if (const auto parent = path.parent_path(); !parent.empty())
        std::filesystem::create_directories(parent, error);
    if (error) return false;

    static std::atomic<unsigned long long> sequence{};
#ifdef _WIN32
    const auto pid = GetCurrentProcessId();
#else
    const auto pid = getpid();
#endif
    auto temporary = path;
    temporary += ".tmp." + std::to_string(pid) + "." +
        std::to_string(sequence.fetch_add(1, std::memory_order_relaxed));
    std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
    if (!file) return false;
    file.write(text.data(), static_cast<std::streamsize>(text.size()));
    file.close();
    if (file) {
#ifdef _WIN32
        if (MoveFileExW(temporary.c_str(), path.c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
#else
        std::filesystem::rename(temporary, path, error);
        if (!error) return true;
#endif
    }
    std::filesystem::remove(temporary, error);
    return false;
}
}
