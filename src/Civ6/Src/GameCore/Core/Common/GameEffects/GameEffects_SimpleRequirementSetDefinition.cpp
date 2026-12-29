#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleRequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include <utility>

// Linux XP2 RVA 0x233b920
GameEffects::RequirementSetTypeId GameEffects::SimpleRequirementSetDefinition::GetTypeId() const {
    return m_TypeId;
}

// Linux XP2 RVA 0x233b910
const GameEffects::RequirementSetId & GameEffects::SimpleRequirementSetDefinition::GetId() const { return m_Id; }

// Linux XP2 RVA 0x233b930
const std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > & GameEffects::SimpleRequirementSetDefinition::GetRequirements() const { return m_Requirements; }
