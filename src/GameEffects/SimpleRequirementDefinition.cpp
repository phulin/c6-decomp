#include "GameEffects/SimpleRequirementDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "au/GameEffects/SimpleRequirementDefinition.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x233b5c0
SimpleRequirementDefinition::SimpleRequirementDefinition(
    GameEffects::RequirementId && id,
    GameEffects::RequirementTypeId typeId,
    int impact,
    int likeliness,
    int progressweight,
    bool inverse,
    bool persistent,
    bool reverse,
    bool triggered,
    GameEffects::ArgumentList && arguments)
    : m_Id(id), m_TypeId(typeId), m_Arguments(arguments), m_Impact(impact), m_Likeliness(likeliness),
      m_ProgressWeight(progressweight), m_Inverse(inverse), m_Persistent(persistent), m_Reverse(reverse),
      m_Triggered(triggered) {}

// Linux XP2 RVA 0x233b680
GameEffects::RequirementTypeId SimpleRequirementDefinition::GetTypeId() const { return m_TypeId; }

// Linux XP2 RVA 0x233b720
bool SimpleRequirementDefinition::Matches(GameEffects::IRequirementDefinition * other) const {
    return other && SimpleRequirementDefinition::GetTypeId() == other->GetTypeId() &&
           SimpleRequirementDefinition::GetImpact() == other->GetImpact() &&
           SimpleRequirementDefinition::GetLikeliness() == other->GetLikeliness() &&
           SimpleRequirementDefinition::GetProgressWeight() == other->GetProgressWeight() &&
           SimpleRequirementDefinition::IsInverse() == other->IsInverse() &&
           SimpleRequirementDefinition::IsPersistent() == other->IsPersistent() &&
           SimpleRequirementDefinition::IsReverse() == other->IsReverse() &&
           SimpleRequirementDefinition::IsTriggered() == other->IsTriggered() &&
           SimpleRequirementDefinition::GetArguments() == other->GetArguments();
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

// Linux XP2 RVA 0x2430c80
// Linux XP2 RVA 0x2430cb0
GameEffects::SimpleRequirementDefinition::~SimpleRequirementDefinition() = default;
