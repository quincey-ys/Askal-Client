#pragma once
#include <filesystem>
#include <string>
namespace askal {
struct InstallResult { bool ok{false}; std::string error; explicit operator bool() const noexcept { return ok; } };
[[nodiscard]] InstallResult open_mcpack_importer(const std::filesystem::path& pack_path);
}
