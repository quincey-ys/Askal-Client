#include "askal/module_registry.hpp"
#include <algorithm>
#include <utility>

namespace askal {
OperationResult OperationResult::success() { return {true, {}}; }
OperationResult OperationResult::failure(std::string message) { return {false, std::move(message)}; }

OperationResult ModuleRegistry::add(ModuleDefinition definition) {
    if (definition.id.empty() || definition.name.empty())
        return OperationResult::failure("module id and name must not be empty");
    if (find(definition.id) != nullptr)
        return OperationResult::failure("duplicate module id: " + definition.id);
    modules_.push_back(ModuleState{std::move(definition), false, 0});
    return OperationResult::success();
}

OperationResult ModuleRegistry::set_enabled(std::string_view id, bool enabled) {
    auto* module = find(id);
    if (module == nullptr) return OperationResult::failure("unknown module: " + std::string(id));
    if (module->enabled == enabled) return OperationResult::success();
    module->enabled = enabled;
    if (enabled && on_enable_) on_enable_(*module);
    else if (!enabled && on_disable_) on_disable_(*module);
    return OperationResult::success();
}

OperationResult ModuleRegistry::toggle(std::string_view id) {
    const auto* module = find(id);
    if (module == nullptr) return OperationResult::failure("unknown module: " + std::string(id));
    return set_enabled(id, !module->enabled);
}

OperationResult ModuleRegistry::set_keybind(std::string_view id, int keybind) {
    if (keybind < 0)
        return OperationResult::failure("keybind must be zero (unbound) or a positive key code");
    auto* module = find(id);
    if (module == nullptr) return OperationResult::failure("unknown module: " + std::string(id));
    module->keybind = keybind;
    return OperationResult::success();
}

ModuleState* ModuleRegistry::find(std::string_view id) noexcept {
    const auto it = std::find_if(modules_.begin(), modules_.end(),
        [id](const auto& module) { return module.definition.id == id; });
    return it == modules_.end() ? nullptr : &*it;
}
const ModuleState* ModuleRegistry::find(std::string_view id) const noexcept {
    const auto it = std::find_if(modules_.begin(), modules_.end(),
        [id](const auto& module) { return module.definition.id == id; });
    return it == modules_.end() ? nullptr : &*it;
}
const std::vector<ModuleState>& ModuleRegistry::all() const noexcept { return modules_; }
std::size_t ModuleRegistry::size() const noexcept { return modules_.size(); }
void ModuleRegistry::set_lifecycle_hooks(LifecycleHook on_enable, LifecycleHook on_disable) {
    on_enable_ = std::move(on_enable);
    on_disable_ = std::move(on_disable);
}

std::string_view category_name(Category category) noexcept {
    switch (category) {
    case Category::combat: return "Combat";
    case Category::visual: return "Visual";
    case Category::movement: return "Movement";
    case Category::player: return "Player";
    case Category::world: return "World";
    case Category::misc: return "Misc";
    case Category::gui: return "Gui";
    }
    return "Unknown";
}
std::string_view implementation_name(Implementation implementation) noexcept {
    switch (implementation) {
    case Implementation::catalog_only: return "catalog-only";
    case Implementation::planned_ui: return "planned-ui";
    case Implementation::diagnostics: return "diagnostics";
    case Implementation::unsupported: return "unsupported";
    }
    return "unknown";
}
} // namespace askal
