#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_RequirementSetIsMet.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "au/GameEffects/Requirements/RequirementSetIsMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23911d0
const char * RequirementSetIsMet::GetTypeName() { return "REQUIREMENT_REQUIREMENTSET_IS_MET"; }

// Linux XP2 RVA 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23911f0
bool RequirementSetIsMet::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    const auto requirementSetId = arguments.GetStringValue("RequirementSetId", "");
    m_RequirementSet = parameters.GameEffects.GetRequirementSystem().GetRequirementSet(
        GetContext(), GetSubject(), requirementSetId);
    if (!m_RequirementSet)
        return false;
    m_OnRequirementSetStateChangedHandle = m_RequirementSet->GetOnStateChanged().Subscribe(
        [this](const IRequirementSet*, RequirementState, RequirementState state) {
            if (SimpleRequirement::GetState() != state || state == RequirementState::MetOnce)
                Invalidate();
        });
    return true;
}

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
    if (SimpleRequirement::References(object)) return true;
    if (m_RequirementSet && m_RequirementSet->References(object)) return true;
    return false;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RequirementSetIsMet>> autoregRequirementSetIsMet;
}
