#include "askal/bedrock_version.hpp"
#include "askal/catalog.hpp"
#include "askal/config_store.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

int main() {
    auto registry = askal::make_default_registry();
    assert(registry.size() == 122);
    assert(registry.find("player.offhand") != nullptr);
    assert(registry.find("gui.clickgui") != nullptr);

    int enabled_calls = 0;
    int disabled_calls = 0;
    registry.set_lifecycle_hooks(
        [&enabled_calls](const askal::ModuleState&) { ++enabled_calls; },
        [&disabled_calls](const askal::ModuleState&) { ++disabled_calls; });

    assert(registry.set_enabled("gui.clickgui", true));
    assert(registry.toggle("gui.clickgui"));
    assert(enabled_calls == 1);
    assert(disabled_calls == 1);
    assert(!registry.set_enabled("missing.module", true));
    assert(!registry.set_keybind("gui.clickgui", -1));
    assert(registry.set_keybind("gui.clickgui", 45));

    const auto current = askal::BedrockVersion::parse(askal::k_target_bedrock_release);
    assert(current.has_value());
    assert(current->to_string() == "26.63");
    const auto parsed = askal::BedrockVersion::parse("26.63.1-preview.2");
    assert(parsed.has_value());
    assert(parsed->to_string() == "26.63.1-preview.2");
    assert(!askal::BedrockVersion::parse("26."));
    assert(!askal::BedrockVersion::parse("26.x.63"));

    const auto path = std::filesystem::temp_directory_path() / "askal-core-test.json";
    assert(askal::ConfigStore::save(path, registry));
    auto restored = askal::make_default_registry();
    assert(askal::ConfigStore::load(path, restored));
    const auto* clickgui = restored.find("gui.clickgui");
    assert(clickgui != nullptr);
    assert(!clickgui->enabled);
    assert(clickgui->keybind == 45);
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
    std::cout << "All Askal core tests passed.\n";
    return 0;
}
