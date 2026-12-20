#include "GameEffects/SimpleModifierDefinition.hpp"

// Linux XP2 RVA 0x233b500
const GameEffects::ModifierId & GameEffects::SimpleModifierDefinition::GetId() const { return m_Id; }

// Linux XP2 RVA 0x233b580
const GameEffects::ArgumentList & GameEffects::SimpleModifierDefinition::GetArguments() const { return m_Arguments; }

// Linux XP2 RVA 0x233b590
GameEffects::ArgumentList & GameEffects::SimpleModifierDefinition::EditArguments() { return m_Arguments; }

// Linux XP2 RVA 0x233b5a0
const GameEffects::RequirementSetId & GameEffects::SimpleModifierDefinition::GetOwnerRequirementSetId() const { return m_OwnerRequirementSetId; }

// Linux XP2 RVA 0x233b5b0
const GameEffects::RequirementSetId & GameEffects::SimpleModifierDefinition::GetSubjectRequirementSetId() const { return m_SubjectRequirementSetId; }
