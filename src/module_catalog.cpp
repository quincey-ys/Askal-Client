#include "askal/catalog.hpp"
#include <string>
#include <string_view>

namespace askal {
namespace {
std::string make_id(Category category, std::string_view name) {
    std::string id(category_name(category));
    for (char& ch : id) if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    id.push_back('.');
    for (char ch : name) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
        if (ch == ' ') ch = '-';
        id.push_back(ch);
    }
    return id;
}
void add_group(ModuleRegistry& registry, Category category,
               std::initializer_list<std::string_view> names) {
    for (const auto name : names) {
        const auto implementation = name == "Offhand" ? Implementation::unsupported
            : category == Category::gui ? Implementation::planned_ui : Implementation::catalog_only;
        (void)registry.add({make_id(category, name), std::string(name), category, implementation});
    }
}
}

ModuleRegistry make_default_registry() {
    ModuleRegistry registry;
    add_group(registry, Category::combat, {
        "Aimbot", "AntiCrystal", "AutoClicker", "BowAimbot", "BowSpam", "Criticals",
        "CrystalAura", "GhostHand", "Hitbox", "InfiniteAura", "Killaura", "Reach",
        "TargetHud", "Teams", "TriggerBot"
    });
    add_group(registry, Category::visual, {
        "BlockOutline", "Breadcrumbs", "CameraNoClip", "ChestVisuals", "CustomSky",
        "Coordinates", "FPS", "Ping", "PotionEffects", "Scoreboard", "TimeDisplay",
        "DVDLogo", "ESP", "EntityDespawner", "Freelook", "Fullbright", "NameTags",
        "NoHurtcam", "NoRender", "Swing", "TimeChanger", "Tracer", "TrueSight",
        "ViewModel", "Waypoints", "Zoom"
    });
    add_group(registry, Category::movement, {
        "AirJump", "AntiVoid", "AutoSneak", "AutoSprint", "Bhop", "ElytraFly",
        "FastLadder", "FastStop", "Fly", "FollowPath", "Glide", "HighJump",
        "InventoryMove", "Jesus", "Jetpack", "NoClip", "NoFall", "NoSlowDown",
        "Phase", "Speed", "Spider", "Step", "ToggleSneak", "VHop", "Velocity"
    });
    add_group(registry, Category::player, {
        "AntiBot", "AntiEffect", "AntiImmobile", "AutoArmor", "AutoDisconnect",
        "AutoMine", "AutoRespawn", "AutoTool", "Blink", "BlockReach", "ClickTP",
        "Damage", "DeathPosition", "FastEat", "FastThrow", "HealthCheck", "InvCleaner",
        "JavaFly", "MidClick", "Nbt", "NoFriends", "NoSwing", "Offhand"
    });
    add_group(registry, Category::world, {
        "AutoFish", "AutoMove", "ChestAura", "ChestStealer", "EntityFly", "EntityJesus",
        "EntitySpeed", "Fucker", "InstaBreak", "Scaffold", "Surround", "Tower", "Xray"
    });
    add_group(registry, Category::misc, {
        "Chat", "Crasher", "CustomSkin", "Derp", "DeviceIDSpoofer", "Disabler",
        "EditionFaker", "Freecam", "MurderTool", "NoPacket", "NoPaintingCrash",
        "ShulkerNesting", "SkinStealer", "Spammer", "Timer"
    });
    add_group(registry, Category::gui, {
        "ArmorHud", "Arraylist", "ClickGui", "Compass", "HUD", "HudEditor",
        "Keystrokes", "CPS", "Durability", "ChatTimestamps", "SessionInfo", "WeatherDisplay",
        "InventoryViewer", "Keystrokes", "Radar", "TabGui", "Watermark"
    });
    return registry;
}
} // namespace askal
