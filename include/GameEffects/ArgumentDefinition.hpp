#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Memory/Allocator.hpp"

#include <string>
#include <vector>

namespace GameEffects {

struct ArgumentDefinition {
    std::string name, value, type, extra, second_extra;
    ArgumentDefinition();
    // Linux XP2 RVA 0x24404b0
    ArgumentDefinition(ArgumentDefinition&&) noexcept = default;
    // Linux XP2 RVA 0x2442100
    ArgumentDefinition(const ArgumentDefinition&) = default;
    ArgumentDefinition& operator=(ArgumentDefinition&&) noexcept;
    ArgumentDefinition& operator=(const ArgumentDefinition&);
    ArgumentDefinition(std::string name, std::string value);
    ArgumentDefinition(std::string name, std::string value, std::string type,
                       std::string extra, std::string second_extra);
    bool operator==(const ArgumentDefinition&) const;
    ~ArgumentDefinition();
};

} // namespace GameEffects

namespace Simulation::Modifiers {
using ModifierArguments = GameEffects::ArgumentList;

} // namespace Simulation::Modifiers
