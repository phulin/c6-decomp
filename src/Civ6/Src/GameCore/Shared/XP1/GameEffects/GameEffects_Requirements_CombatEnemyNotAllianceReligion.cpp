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
    const auto* allianceInterface = GetContext()->QueryInterface<IAllianceInterface>();
    if (allianceInterface) {
        const auto alliance = allianceInterface->GetAlliance();
        const GameCore::PlayerTypes playera = std::get<0>(alliance);
        const GameCore::PlayerTypes playerb = std::get<1>(alliance);
        auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
        const auto& playerManager = GameCore::Context::Globals::GetPlayerManager();
        if (combatInterface) {
            auto* combatInstance = combatInterface->EditCombat();
            if (combatInstance->CombatType == GameCore::CombatTypes::COMBAT_RELIGIOUS) {
                const GameCore::Unit::Instance* unitToTest = nullptr;
                if (combatInstance->AttackingUnit != nullptr) {
                    const GameCore::PlayerTypes attackerOwner = combatInstance->AttackingUnit->GetOwner();
                    if (attackerOwner == playera || attackerOwner == playerb) {
                        if (combatInstance->DefendingUnit != nullptr) {
                            const GameCore::PlayerTypes defenderOwner = combatInstance->DefendingUnit->GetOwner();
                            if (defenderOwner != playera && defenderOwner != playerb) unitToTest = combatInstance->DefendingUnit;
                        }
                    } else {
                        unitToTest = combatInstance->AttackingUnit;
                    }
                }
                if (unitToTest != nullptr) {
                    const auto enemyReligion = unitToTest->GetReligion().GetReligionType();
                    const auto* pPlayera = playerManager.GetValidPlayer(playera);
                    const auto* pPlayerb = playerManager.GetValidPlayer(playerb);
                    if (pPlayera && pPlayerb) {
                        const auto& playeraReligion = pPlayera->GetReligion();
                        const auto& playerbReligion = pPlayerb->GetReligion();
                        bool hasPlayerReligion = false;
                        hasPlayerReligion |= enemyReligion == playeraReligion.GetReligionTypeCreated();
                        hasPlayerReligion |= enemyReligion == playerbReligion.GetReligionTypeCreated();
                        if (!hasPlayerReligion) state = RequirementState::Met;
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceNotCombatTargetReligion>> autoregAllianceNotCombatTargetReligion;
}
