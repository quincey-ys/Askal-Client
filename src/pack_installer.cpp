// C++, file: pack_installer.cpp, runtime: Windows 10/11, target: Bedrock .mcpack import handoff.
#include "askal/pack_installer.hpp"
#include <algorithm>
#include <cwctype>
#include <cstdint>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#endif
namespace askal {
InstallResult open_mcpack_importer(const std::filesystem::path& pack_path) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(pack_path, ec) || ec) return {false, "Pack path is not a readable regular file."};
    auto extension = pack_path.extension().wstring();
    std::transform(extension.begin(), extension.end(), extension.begin(), [](wchar_t ch) { return static_cast<wchar_t>(towlower(ch)); });
    if (extension != L".mcpack") return {false, "Expected a .mcpack file."};
#ifdef _WIN32
    const auto absolute_path = std::filesystem::absolute(pack_path, ec);
    if (ec) return {false, "Could not resolve the pack path."};
    const auto result = reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open", absolute_path.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
    if (result <= 32) return {false, "Windows could not open the .mcpack association. Install/repair Minecraft for Windows and retry."};
    return {true, {}};
#else
    return {false, "The .mcpack import handoff is currently supported on Windows only."};
#endif
}
}
