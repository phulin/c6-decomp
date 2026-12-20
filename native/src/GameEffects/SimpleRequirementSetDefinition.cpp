#include "GameEffects/SimpleRequirementSetDefinition.hpp"

// Linux XP2 RVA 0x233b910
const GameEffects::RequirementSetId & GameEffects::SimpleRequirementSetDefinition::GetId() const { return m_Id; }

// Linux XP2 RVA 0x233b930
const std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char> > > & GameEffects::SimpleRequirementSetDefinition::GetRequirements() const { return m_Requirements; }
