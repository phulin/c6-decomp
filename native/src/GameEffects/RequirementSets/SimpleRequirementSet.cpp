#include "GameEffects/RequirementSets/SimpleRequirementSet.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSetParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2337170
bool SimpleRequirementSet::GetProgress(int &, int &) const { return false; }

// Linux XP2 RVA 0x23374f0
void SimpleRequirementSet::OnStateInvalid() { SetState(Test(), true); }

} // namespace GameEffects::RequirementSets

// Linux XP2 RVA 0x2337100
int GameEffects::RequirementSets::SimpleRequirementSet::GetInstanceId() const { return m_Id; }

// Linux XP2 RVA 0x2337110
void GameEffects::RequirementSets::SimpleRequirementSet::SetInstanceId(int value) { this->m_Id = value; }

// Linux XP2 RVA 0x2337120
const GameEffects::RequirementSetDefinitionReference & GameEffects::RequirementSets::SimpleRequirementSet::GetDefinition() const { return m_Definition; }

// Linux XP2 RVA 0x2337130
const GameEffects::ModifierObjectReference & GameEffects::RequirementSets::SimpleRequirementSet::GetContext() const { return m_Context; }

// Linux XP2 RVA 0x2337140
const GameEffects::ModifierObjectReference & GameEffects::RequirementSets::SimpleRequirementSet::GetSubject() const { return m_Subject; }

// Linux XP2 RVA 0x2337150
GameEffects::RequirementState GameEffects::RequirementSets::SimpleRequirementSet::GetState() { return m_State; }

// Linux XP2 RVA 0x23371a0
GameEffects::IRequirementSet::OnStateChangedEvent & GameEffects::RequirementSets::SimpleRequirementSet::GetOnStateChanged() { return m_OnStateChanged; }

// Linux XP2 RVA 0x23371b0
const GameEffects::RequirementReferenceList & GameEffects::RequirementSets::SimpleRequirementSet::GetRequirements() const { return m_Requirements; }
