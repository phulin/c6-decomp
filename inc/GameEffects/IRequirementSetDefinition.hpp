#pragma once

#include "Libraries.hpp"

#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/RequirementSetId.hpp"
#include "GameEffects/RequirementSetTypeId.hpp"

namespace GameEffects {

class IRequirementSetDefinition {
public:
    // XP2 declaration 0x243a730
    // XP2 declaration 0x243a740
    virtual ~IRequirementSetDefinition() = default;
    virtual const GameEffects::RequirementSetId & GetId() const = 0;
    virtual GameEffects::RequirementSetTypeId GetTypeId() const = 0;
    virtual const std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > & GetRequirements() const = 0;
};

} // namespace GameEffects
