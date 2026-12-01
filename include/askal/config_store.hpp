#pragma once
#include "askal/module_registry.hpp"

#include <filesystem>

namespace askal {
class ConfigStore {
public:
    [[nodiscard]] static OperationResult save(const std::filesystem::path& path,
                                              const ModuleRegistry& registry);
    [[nodiscard]] static OperationResult load(const std::filesystem::path& path,
                                              ModuleRegistry& registry);
};
} // namespace askal
