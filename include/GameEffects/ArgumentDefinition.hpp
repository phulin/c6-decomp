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
    ArgumentDefinition& operator=(ArgumentDefinition&&) noexcept = default;
    ArgumentDefinition& operator=(const ArgumentDefinition&) = default;
    ArgumentDefinition(std::string name, std::string value);
    ArgumentDefinition(std::string name, std::string value, std::string type,
                       std::string extra, std::string second_extra);
    bool operator==(const ArgumentDefinition&) const;

public:
    // XP2 declaration 0x2439be0
    void Destruct();
    // XP2 declaration 0x2456060
    GameEffects::ArgumentDefinition & Assign(GameEffects::ArgumentDefinition &&);
    // XP2 declaration 0x24d0f70
    GameEffects::ArgumentDefinition & Assign(const GameEffects::ArgumentDefinition &);
};

} // namespace GameEffects

namespace Simulation::Modifiers {
using ModifierArguments = GameEffects::ArgumentList;

} // namespace Simulation::Modifiers
