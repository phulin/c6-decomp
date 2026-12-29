#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

namespace GameEffects {

class SimpleRequirementSetDefinition final : public GameEffects::IRequirementSetDefinition {
    GameEffects::RequirementSetId m_Id;
    GameEffects::RequirementSetTypeId m_TypeId;
    std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > m_Requirements;
public:
    // XP2 declaration 0x233b870
    SimpleRequirementSetDefinition(GameEffects::RequirementSetId && id, GameEffects::RequirementSetTypeId typeId, std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > && requirements);
    SimpleRequirementSetDefinition(const GameEffects::SimpleRequirementSetDefinition &);
    SimpleRequirementSetDefinition(GameEffects::SimpleRequirementSetDefinition &&);
    GameEffects::SimpleRequirementSetDefinition & operator=(const GameEffects::SimpleRequirementSetDefinition &);
    GameEffects::SimpleRequirementSetDefinition & operator=(GameEffects::SimpleRequirementSetDefinition &&);
    // XP2 declaration 0x2430cd0
    // XP2 declaration 0x2430d00
    virtual ~SimpleRequirementSetDefinition() = default;
    // XP2 declaration 0x233b910
    virtual const GameEffects::RequirementSetId & GetId() const;
    // XP2 declaration 0x233b920
    virtual GameEffects::RequirementSetTypeId GetTypeId() const;
    // XP2 declaration 0x233b930
    virtual const std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > & GetRequirements() const;
};

} // namespace GameEffects

inline GameEffects::SimpleRequirementSetDefinition::SimpleRequirementSetDefinition(
    GameEffects::RequirementSetId && id,
    GameEffects::RequirementSetTypeId typeId,
    std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char>>> && requirements)
    : m_Id(std::move(id)), m_TypeId(typeId), m_Requirements(std::move(requirements)) {}
