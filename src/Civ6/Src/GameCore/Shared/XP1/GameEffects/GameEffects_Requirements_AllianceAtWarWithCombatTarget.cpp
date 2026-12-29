#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceAtWarWithCombatTarget.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/AllianceAtWarWithCombatTarget.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af830
const char * AllianceAtWarWithCombatTarget::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET";
}

// Linux XP2 RVA 0x23af840
void AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23af850
bool AllianceAtWarWithCombatTarget::OnInitialize(const GameEffects::RequirementParameters &) {
    RequirementState state = RequirementState::NeverMet;
    auto* allianceInterface = GetContext()->QueryInterface<IAllianceInterface>();
    if (allianceInterface) {
        auto alliance = allianceInterface->GetAlliance();
        const auto playera = std::get<0>(alliance);
        const auto playerb = std::get<1>(alliance);
        const auto alliancetype = std::get<2>(alliance);
        (void)alliancetype;

        auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
        auto& playerManager = GameCore::Context::Globals::GetPlayerManager();
        if (combatInterface) {
            auto* combatInstance = combatInterface->EditCombat();
            const GameCore::Player::Instance* playerToTest = nullptr;

            if (combatInstance->AttackingDistrict) {
                auto attackerOwner = combatInstance->AttackingDistrict->GetOwner();
                if (attackerOwner != playera && attackerOwner != playerb) {
                    playerToTest = playerManager.GetValidPlayer(attackerOwner);
                }
            } else if (combatInstance->AttackingUnit) {
                auto attackerOwner = combatInstance->AttackingUnit->GetOwner();
                if (attackerOwner != playera && attackerOwner != playerb) {
                    playerToTest = playerManager.GetValidPlayer(attackerOwner);
                }
            }

            if (!playerToTest) {
                if (combatInstance->DefendingDistrict) {
                    auto defenderOwner = combatInstance->DefendingDistrict->GetOwner();
                    if (defenderOwner != playera && defenderOwner != playerb) {
                        playerToTest = playerManager.GetValidPlayer(defenderOwner);
                    }
                } else if (combatInstance->AttackingUnit && combatInstance->DefendingUnit) {
                    auto defenderOwner = combatInstance->DefendingUnit->GetOwner();
                    if (defenderOwner != playera && defenderOwner != playerb) {
                        playerToTest = playerManager.GetValidPlayer(defenderOwner);
                    }
                }
            }

            if (playerToTest) {
                if ((playerToTest->IsMinor() || playerToTest->IsMajor()) &&
                    playerToTest->GetDiplomacy().IsAtWarWith(playera) &&
                    playerToTest->GetDiplomacy().IsAtWarWith(playerb)) {
                    state = RequirementState::AlwaysMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceAtWarWithCombatTarget>> autoregAllianceAtWarWithCombatTarget;
}
