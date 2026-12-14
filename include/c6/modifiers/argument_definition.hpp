#pragma once

#include <string>
#include <vector>

namespace c6::modifiers {
struct ArgumentDefinition {
    std::string name, value, type, extra, second_extra;
    ArgumentDefinition();
    // Linux XP2 RVA 0x24404b0
    ArgumentDefinition(ArgumentDefinition&&) noexcept = default;
    // Linux XP2 RVA 0x2442100
    ArgumentDefinition(const ArgumentDefinition&) = default;
    ArgumentDefinition& operator=(ArgumentDefinition&&) noexcept = default;
    ArgumentDefinition& operator=(const ArgumentDefinition&) = default;
    ArgumentDefinition(std::string name, std::string value);
    ArgumentDefinition(std::string name, std::string value, std::string type,
                       std::string extra, std::string second_extra);
    bool operator==(const ArgumentDefinition&) const;

};
using ModifierArguments = std::vector<ArgumentDefinition>;

} // namespace c6::modifiers
