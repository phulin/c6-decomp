#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_CombatAttackerIsEmergencyMemberWithScore.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Requirements/CombatAttackerIsEmergencyMemberWithScore.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2320
const char * CombatAttackerIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2330
void CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2340
bool CombatAttackerIsEmergencyMemberWithScore::OnInitialize(const GameEffects::RequirementParameters &) {
    auto & manager = GameCore::Emergency::Manager::Edit();
    const auto * emergencyInterface = GetContext()->QueryInterface<GameEffects::IEmergencyInterface>();
    const auto * combatInterface = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    RequirementState state = RequirementState::NeverMet;
    if (emergencyInterface && combatInterface) {
        const auto * emergency = manager.EditEmergency(emergencyInterface->GetEmergency());
        const auto * combat = combatInterface->GetCombat();
        if (emergency && combat && (combat->AttackingUnit || combat->AttackingDistrict)) {
            const auto player = combat->AttackingUnit
                ? combat->AttackingUnit->GetOwner()
                : combat->AttackingDistrict->GetOwner();
            if (emergency->ContainsPlayerID(player) && emergency->GetTarget() != player) {
                state = emergency->GetPlayerScore(player) == 0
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore>> autoregCombatAttackerIsEmergencyMemberWithScore;
}
