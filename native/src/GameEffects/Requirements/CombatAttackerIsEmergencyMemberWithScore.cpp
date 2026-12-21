#include "GameEffects/Requirements/CombatAttackerIsEmergencyMemberWithScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"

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
        if (emergency && combat) {
            GameCore::PlayerTypes attacker;
            bool hasAttacker = true;
            if (combat->AttackingUnit) {
                attacker = combat->AttackingUnit->GetOwner();
            } else if (combat->AttackingDistrict) {
                attacker = combat->AttackingDistrict->GetOwner();
            } else {
                hasAttacker = false;
            }
            if (hasAttacker && emergency->ContainsPlayerID(attacker) && emergency->GetTarget() != attacker) {
                state = emergency->GetPlayerScore(attacker) == 0
                    ? RequirementState::NeverMet
                    : RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
