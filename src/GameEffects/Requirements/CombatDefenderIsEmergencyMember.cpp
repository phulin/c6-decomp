#include "GameEffects/Requirements/CombatDefenderIsEmergencyMember.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatDefenderIsEmergencyMember.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsEmergencyMember>> autoregCombatDefenderIsEmergencyMember;
}
