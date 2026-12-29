#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CombatDefenderIsEmergencyMember.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/CombatDefenderIsEmergencyMember.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4730
const char * CombatDefenderIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4740
void CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4750
bool CombatDefenderIsEmergencyMember::OnInitialize(const RequirementParameters &) {
    auto & manager = GameCore::Emergency::Manager::Edit();
    const auto * emergencyInterface = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto * combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    RequirementState state = RequirementState::NeverMet;
    if (emergencyInterface && combatInterface) {
        const auto * emergency = manager.EditEmergency(emergencyInterface->GetEmergency());
        const auto * combat = combatInterface->GetCombat();
        if (emergency && combat && (combat->DefendingUnit || combat->DefendingDistrict)) {
            const auto defender = combat->DefendingUnit
                ? combat->DefendingUnit->GetOwner()
                : combat->DefendingDistrict->GetOwner();
            if (emergency->ContainsPlayerID(defender)) {
                state = emergency->GetTarget() == defender
                    ? RequirementState::NeverMet
                    : RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMember>> autoregCombatDefenderIsEmergencyMember;
}
