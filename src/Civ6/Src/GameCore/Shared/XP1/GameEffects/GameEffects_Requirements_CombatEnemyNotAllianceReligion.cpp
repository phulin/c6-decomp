#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CombatEnemyNotAllianceReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/AllianceNotCombatTargetReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b48f0
const char * AllianceNotCombatTargetReligion::GetTypeName() {
    return "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION";
}

// Linux XP2 RVA 0x23b4900
void AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4910
bool AllianceNotCombatTargetReligion::OnInitialize(const RequirementParameters&) {
    auto state = RequirementState::NeverMet;
    if (const auto* alliance = GetContext()->QueryInterface<IAllianceInterface>()) {
        const auto  c6b35 = alliance->GetAlliance(); auto& first = std::get<0>(c6b35); (void)first; auto& second = std::get<1>(c6b35); (void)second; auto& type = std::get<2>(c6b35); (void)type;
        auto* subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
        const auto& players = GameCore::Context::Globals::GetPlayerManager();
        if (subject) {
            const auto* combat = subject->EditCombat();
            if (combat->CombatType == GameCore::CombatTypes::COMBAT_RELIGIOUS && combat->AttackingUnit) {
                const auto attacker = combat->AttackingUnit->GetOwner();
                const auto* target = combat->AttackingUnit;
                if (attacker == first || attacker == second) {
                    target = combat->DefendingUnit;
                    if (target) {
                        const auto defender = target->GetOwner();
                        target = defender == first || defender == second ? nullptr : combat->DefendingUnit;
                    }
                }
                if (target) {
                    const auto religion = target->GetReligion().GetReligionType();
                    const auto* a = players.GetValidPlayer(first);
                    const auto* b = players.GetValidPlayer(second);
                    if (a && b) {
                        const auto& firstReligion = a->GetReligion();
                        const auto& secondReligion = b->GetReligion();
                        const auto firstType = firstReligion.GetReligionTypeCreated();
                        const auto secondType = secondReligion.GetReligionTypeCreated();
                        if (religion != firstType && religion != secondType) state = RequirementState::Met;
                    }
                }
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceNotCombatTargetReligion>> autoregAllianceNotCombatTargetReligion;
}
