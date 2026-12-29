#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CombatAttackerIsEmergencyMember.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Requirements/CombatAttackerIsEmergencyMember.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4570
const char * CombatAttackerIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4580
void CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4590
bool CombatAttackerIsEmergencyMember::OnInitialize(const RequirementParameters &) {
    auto & manager = GameCore::Emergency::Manager::Edit();
    const auto * context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto * subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    RequirementState state = RequirementState::NeverMet;
    if (context && subject) {
        const auto * emergency = manager.EditEmergency(context->GetEmergency());
        const auto * combat = subject->GetCombat();
        if (emergency && combat && (combat->AttackingUnit || combat->AttackingDistrict)) {
            const auto attacker = combat->AttackingUnit
                ? combat->AttackingUnit->GetOwner()
                : combat->AttackingDistrict->GetOwner();
            if (emergency->ContainsPlayerID(attacker)) {
                state = emergency->GetTarget() == attacker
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatAttackerIsEmergencyMember>> autoregCombatAttackerIsEmergencyMember;
}
