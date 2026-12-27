#include "GameEffects/Requirements/AllianceAtWarWithCombatTarget.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/AllianceAtWarWithCombatTarget.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceAtWarWithCombatTarget>> autoregAllianceAtWarWithCombatTarget;
}
