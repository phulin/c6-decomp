#include "GameEffects/Requirements/RequirementSetIsMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IRequirementSet.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23911d0
const char * RequirementSetIsMet::GetTypeName() { return "REQUIREMENT_REQUIREMENTSET_IS_MET"; }

// Linux XP2 RVA 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23913a0
// Linux XP2 RVA 0x2391430
RequirementSetIsMet::~RequirementSetIsMet() {
    if (m_RequirementSet)
        m_RequirementSet->GetOnStateChanged().Unsubscribe(m_OnRequirementSetStateChangedHandle);
}

// Linux XP2 RVA 0x2391450
RequirementState RequirementSetIsMet::Test() {
    return m_RequirementSet ? m_RequirementSet->GetState() : RequirementState::NeverMet;
}

// Linux XP2 RVA 0x2391470
bool RequirementSetIsMet::References(const ModifierObjectReference& object) const {
    return SimpleRequirement::References(object) || (m_RequirementSet && m_RequirementSet->References(object));
}

} // namespace GameEffects::Requirements
