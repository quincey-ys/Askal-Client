#pragma once
#include <optional>
#include <string>
#include <string_view>

namespace askal {
inline constexpr std::string_view k_target_bedrock_release = "26.63";

struct BedrockVersion {
    int major{};
    int minor{};
    int patch{};
    bool has_patch{false};
    std::string suffix;
    [[nodiscard]] static std::optional<BedrockVersion> parse(std::string_view text);
    [[nodiscard]] std::string to_string() const;
};
} // namespace askal
