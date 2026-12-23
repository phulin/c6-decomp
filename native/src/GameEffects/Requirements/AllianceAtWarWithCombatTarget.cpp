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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af830
const char * AllianceAtWarWithCombatTarget::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET";
}

// Linux XP2 RVA 0x23af840
void AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23af850
bool AllianceAtWarWithCombatTarget::OnInitialize(const GameEffects::RequirementParameters &) {
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    auto * alliance = GetContext()->QueryInterface<GameEffects::IAllianceInterface>();
    if (alliance) {
        const auto [player1, player2, allianceType] = alliance->GetAlliance();
        (void)allianceType;
        auto * combatInterface = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
        auto * manager = &GameCore::Context::Globals::GetPlayerManager();
        if (combatInterface) {
            auto * combat = combatInterface->EditCombat();
            const GameCore::Player::Instance * player = nullptr;
            GameCore::PlayerTypes owner = GameCore::PlayerTypes::NO_PLAYER;
            if (combat->AttackingDistrict) {
                owner = combat->AttackingDistrict->GetOwner();
            } else if (combat->AttackingUnit) {
                owner = combat->AttackingUnit->GetOwner();
            } else {
                goto defending_side;
            }
            if (owner != player1 && owner != player2) {
                player = manager->GetValidPlayer(owner);
                if (player)
                    goto evaluate_player;
            }
        defending_side:
            if (combat->DefendingDistrict) {
                owner = combat->DefendingDistrict->GetOwner();
            } else if (combat->AttackingUnit && combat->DefendingUnit) {
                owner = combat->DefendingUnit->GetOwner();
            } else {
                goto set_state;
            }
            if (owner != player1 && owner != player2) {
                player = manager->GetValidPlayer(owner);
                if (player)
                    goto evaluate_player;
            }
            goto set_state;
        evaluate_player:
            const bool atWar = player && (player->IsMinor() || player->IsMajor()) &&
                               player->GetDiplomacy().IsAtWarWith(player1) &&
                               player->GetDiplomacy().IsAtWarWith(player2);
            state = static_cast<GameEffects::RequirementState>(3 - static_cast<int>(atWar));
            goto set_state;
        }
    }
set_state:
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
