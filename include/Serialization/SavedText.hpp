#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace Simulation {

// Building overrides survive capture and replacement. Only the base key
// is queried by gameplay. The argument tags preserve the XP2 save fields.
struct SavedText {
    struct Argument;
    bool operator==(const SavedText&) const = default;
    std::string key{};
    std::vector<Argument> arguments;
};

struct SavedText::Argument {
    // None, int, Linux long, raw float, raw double, nested text.
    std::variant<std::monostate, std::int32_t, std::int64_t, std::uint32_t, std::uint64_t, SavedText> value{};
    bool operator==(const Argument&) const = default;
    std::string name{};
};

} // namespace Simulation
