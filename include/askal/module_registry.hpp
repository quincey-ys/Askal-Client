#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace askal {

enum class Category { combat, visual, movement, player, world, misc, gui };
enum class Implementation { catalog_only, planned_ui, diagnostics, unsupported };

struct ModuleDefinition {
    std::string id;
    std::string name;
    Category category{};
    Implementation implementation{Implementation::catalog_only};
};

struct ModuleState {
    ModuleDefinition definition;
    bool enabled{false};
    int keybind{0};
};

struct OperationResult {
    bool ok{false};
    std::string error;
    explicit operator bool() const noexcept { return ok; }
    static OperationResult success();
    static OperationResult failure(std::string message);
};

class ModuleRegistry {
public:
    using LifecycleHook = std::function<void(const ModuleState&)>;
    OperationResult add(ModuleDefinition definition);
    OperationResult set_enabled(std::string_view id, bool enabled);
    OperationResult toggle(std::string_view id);
    OperationResult set_keybind(std::string_view id, int keybind);
    [[nodiscard]] ModuleState* find(std::string_view id) noexcept;
    [[nodiscard]] const ModuleState* find(std::string_view id) const noexcept;
    [[nodiscard]] const std::vector<ModuleState>& all() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    void set_lifecycle_hooks(LifecycleHook on_enable, LifecycleHook on_disable);
private:
    std::vector<ModuleState> modules_;
    LifecycleHook on_enable_;
    LifecycleHook on_disable_;
};

[[nodiscard]] std::string_view category_name(Category category) noexcept;
[[nodiscard]] std::string_view implementation_name(Implementation implementation) noexcept;

} // namespace askal
