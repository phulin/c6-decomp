#include "GameEffects/SimpleRequirementDefinition.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentDefinition.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233b720
bool SimpleRequirementDefinition::Matches(GameEffects::IRequirementDefinition * other) const {
    return other && GetTypeId() == other->GetTypeId() && GetImpact() == other->GetImpact() &&
           GetLikeliness() == other->GetLikeliness() && GetProgressWeight() == other->GetProgressWeight() &&
           IsInverse() == other->IsInverse() && IsPersistent() == other->IsPersistent() &&
           IsReverse() == other->IsReverse() && IsTriggered() == other->IsTriggered() &&
           GetArguments() == other->GetArguments();
}

} // namespace GameEffects

// Linux XP2 RVA 0x233b670
const GameEffects::RequirementId & GameEffects::SimpleRequirementDefinition::GetId() const { return m_Id; }

// Linux XP2 RVA 0x233b690
const GameEffects::ArgumentList & GameEffects::SimpleRequirementDefinition::GetArguments() const { return m_Arguments; }

// Linux XP2 RVA 0x233b6a0
GameEffects::ArgumentList & GameEffects::SimpleRequirementDefinition::EditArguments() { return m_Arguments; }

// Linux XP2 RVA 0x233b6b0
int GameEffects::SimpleRequirementDefinition::GetImpact() const { return m_Impact; }

// Linux XP2 RVA 0x233b6c0
int GameEffects::SimpleRequirementDefinition::GetLikeliness() const { return m_Likeliness; }

// Linux XP2 RVA 0x233b6d0
int GameEffects::SimpleRequirementDefinition::GetProgressWeight() const { return m_ProgressWeight; }

// Linux XP2 RVA 0x233b6e0
bool GameEffects::SimpleRequirementDefinition::IsInverse() const { return m_Inverse; }

// Linux XP2 RVA 0x233b6f0
bool GameEffects::SimpleRequirementDefinition::IsPersistent() const { return m_Persistent; }

// Linux XP2 RVA 0x233b700
bool GameEffects::SimpleRequirementDefinition::IsReverse() const { return m_Reverse; }

// Linux XP2 RVA 0x233b710
bool GameEffects::SimpleRequirementDefinition::IsTriggered() const { return m_Triggered; }
