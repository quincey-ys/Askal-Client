#pragma once
#include <optional>
#include <string>
#include <string_view>

namespace askal {
struct BedrockVersion {
    int major{};
    int minor{};
    int patch{};
    std::string suffix;
    [[nodiscard]] static std::optional<BedrockVersion> parse(std::string_view text);
    [[nodiscard]] std::string to_string() const;
};
} // namespace askal
