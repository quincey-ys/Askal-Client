#include "askal/bedrock_version.hpp"
#include "askal/catalog.hpp"
#include "askal/config_store.hpp"
#include "askal/pack_installer.hpp"
#include <filesystem>
#include <iostream>
#include <string>

namespace {
void print_usage() {
    std::cout << "Askal Client core scaffold\n"
              << "Usage: askal [--list] [--version BEDROCK_VERSION] [--enable MODULE_ID]\n"
              << "             [--disable MODULE_ID] [--bind MODULE_ID KEY_CODE]\n"
              << "             [--install-pack FILE.mcpack] [--config PATH]\n";
}
}
int main(int argc, char** argv) {
    auto registry = askal::make_default_registry();
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::string(argv[i]) == "--install-pack") {
            const auto result = askal::open_mcpack_importer(argv[i + 1]);
            if (!result) { std::cerr << result.error << std::endl; return 2; }
            std::cout << "Opened Minecraft .mcpack importer. Complete the import in Minecraft." << std::endl;
            return 0;
        }
    }
    std::filesystem::path config_path = "askal-config.json";
    bool list_modules = false;

    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--config" && i + 1 < argc) {
            config_path = argv[i + 1];
            ++i;
        }
    }
    if (std::filesystem::exists(config_path)) {
        const auto loaded = askal::ConfigStore::load(config_path, registry);
        if (!loaded) {
            std::cerr << "Config not loaded: " << loaded.error << '\n';
            return 2;
        }
    }

    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--help" || argument == "-h") {
            print_usage();
            return 0;
        }
        if (argument == "--list") {
            list_modules = true;
        } else if (argument == "--config" && i + 1 < argc) {
            ++i;
        } else if (argument == "--version" && i + 1 < argc) {
            const auto parsed = askal::BedrockVersion::parse(argv[++i]);
            if (!parsed) {
                std::cerr << "Invalid Bedrock version. Expected major.minor.patch.\n";
                return 2;
            }
            std::cout << "Parsed Bedrock version: " << parsed->to_string()
                      << " (parsing only; runtime compatibility is not asserted)\n";
        } else if ((argument == "--enable" || argument == "--disable") && i + 1 < argc) {
            const std::string id = argv[++i];
            const auto result = registry.set_enabled(id, argument == "--enable");
            if (!result) {
                std::cerr << result.error << '\n';
                return 2;
            }
        } else if (argument == "--bind" && i + 2 < argc) {
            const std::string id = argv[++i];
            try {
                const int key = std::stoi(argv[++i]);
                const auto result = registry.set_keybind(id, key);
                if (!result) {
                    std::cerr << result.error << '\n';
                    return 2;
                }
            } catch (const std::exception&) {
                std::cerr << "Invalid key code.\n";
                return 2;
            }
        } else {
            std::cerr << "Unknown or incomplete argument: " << argument << '\n';
            print_usage();
            return 2;
        }
    }

    if (list_modules) {
        for (const auto& module : registry.all()) {
            std::cout << askal::category_name(module.definition.category) << '\t'
                      << module.definition.id << '\t'
                      << module.definition.name << '\t'
                      << (module.enabled ? "enabled" : "disabled") << '\t'
                      << askal::implementation_name(module.definition.implementation) << '\n';
        }
    }

    const auto saved = askal::ConfigStore::save(config_path, registry);
    if (!saved) {
        std::cerr << "Config not saved: " << saved.error << '\n';
        return 2;
    }
    std::cout << "Loaded " << registry.size() << " catalog entries. Config: "
              << config_path.string() << '\n';
    return 0;
}
