#include "askal/bedrock_version.hpp"
#include <charconv>

namespace askal {
namespace {
bool parse_number(std::string_view text, std::size_t& position, int& value) {
    const auto start = position;
    while (position < text.size() && text[position] >= '0' && text[position] <= '9') ++position;
    if (start == position) return false;
    const auto result = std::from_chars(text.data() + start, text.data() + position, value);
    return result.ec == std::errc{};
}
}
std::optional<BedrockVersion> BedrockVersion::parse(std::string_view text) {
    std::size_t position = 0;
    BedrockVersion version;
    if (!parse_number(text, position, version.major) || position >= text.size() || text[position++] != '.')
        return std::nullopt;
    if (!parse_number(text, position, version.minor) || position >= text.size() || text[position++] != '.')
        return std::nullopt;
    if (!parse_number(text, position, version.patch)) return std::nullopt;
    if (position < text.size()) {
        if (text[position] != '-' && text[position] != '+') return std::nullopt;
        version.suffix = std::string(text.substr(position));
    }
    return version;
}
std::string BedrockVersion::to_string() const {
    return std::to_string(major) + "." + std::to_string(minor) + "." +
           std::to_string(patch) + suffix;
}
} // namespace askal
