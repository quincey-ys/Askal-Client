#include "askal/config_store.hpp"
#include <charconv>
#include <fstream>
#include <regex>
#include <sstream>
#include <system_error>

namespace askal {
namespace {
std::string escape_json(std::string_view input) {
    std::string output;
    output.reserve(input.size() + 8);
    for (const char ch : input) {
        switch (ch) {
        case '\\': output += "\\\\"; break;
        case '"': output += "\\\""; break;
        case '\n': output += "\\n"; break;
        case '\r': output += "\\r"; break;
        case '\t': output += "\\t"; break;
        default: output.push_back(ch); break;
        }
    }
    return output;
}
}

OperationResult ConfigStore::save(const std::filesystem::path& path,
                                  const ModuleRegistry& registry) {
    if (path.empty()) return OperationResult::failure("configuration path is empty");
    auto temporary = path;
    temporary += ".tmp";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output) return OperationResult::failure("could not open temporary config for writing");
        output << "{\n  \"schema\": 1,\n  \"modules\": [\n";
        const auto& modules = registry.all();
        for (std::size_t i = 0; i < modules.size(); ++i) {
            const auto& module = modules[i];
            output << "    {\"id\": \"" << escape_json(module.definition.id)
                   << "\", \"enabled\": " << (module.enabled ? "true" : "false")
                   << ", \"keybind\": " << module.keybind << "}";
            output << (i + 1 == modules.size() ? "\n" : ",\n");
        }
        output << "  ]\n}\n";
        output.flush();
        if (!output) {
            std::error_code ignored;
            std::filesystem::remove(temporary, ignored);
            return OperationResult::failure("failed while writing configuration");
        }
    }
    std::error_code error;
    std::filesystem::rename(temporary, path, error);
    if (error) {
        std::filesystem::remove(path, error);
        error.clear();
        std::filesystem::rename(temporary, path, error);
    }
    if (error) {
        std::filesystem::remove(temporary, error);
        return OperationResult::failure("could not replace configuration file");
    }
    return OperationResult::success();
}

OperationResult ConfigStore::load(const std::filesystem::path& path,
                                  ModuleRegistry& registry) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return OperationResult::failure("could not open configuration file");
    std::ostringstream buffer;
    buffer << input.rdbuf();
    const std::string json = buffer.str();
    if (json.find("\"schema\": 1") == std::string::npos ||
        json.find("\"modules\"") == std::string::npos)
        return OperationResult::failure("unsupported or malformed configuration schema");

    const std::regex entry(R"CFG(\{"id":\s*"([a-zA-Z0-9_.-]+)"\s*,\s*"enabled":\s*(true|false)\s*,\s*"keybind":\s*(-?[0-9]+)\})CFG");
    for (auto it = std::sregex_iterator(json.begin(), json.end(), entry);
         it != std::sregex_iterator(); ++it) {
        const auto id = (*it)[1].str();
        const bool enabled = (*it)[2].str() == "true";
        int keybind = 0;
        const auto key_text = (*it)[3].str();
        const auto parsed = std::from_chars(key_text.data(), key_text.data() + key_text.size(), keybind);
        if (parsed.ec != std::errc{} || keybind < 0)
            return OperationResult::failure("invalid keybind for module: " + id);
        if (auto result = registry.set_enabled(id, enabled); !result) return result;
        if (auto result = registry.set_keybind(id, keybind); !result) return result;
    }
    return OperationResult::success();
}
} // namespace askal
