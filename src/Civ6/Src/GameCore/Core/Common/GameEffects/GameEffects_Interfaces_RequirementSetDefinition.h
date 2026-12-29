#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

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
