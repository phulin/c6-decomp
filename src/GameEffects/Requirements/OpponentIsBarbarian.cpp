#include "GameEffects/Requirements/OpponentIsBarbarian.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Combat/Member.inl"
#include "GameCore/Combat/Results.inl"
#include "au/GameEffects/Requirements/OpponentIsBarbarian.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6790
const char * OpponentIsBarbarian::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_BARBARIAN";
}

// Linux XP2 RVA 0x23b67a0
void OpponentIsBarbarian::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b67b0
bool OpponentIsBarbarian::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!owner) {
        return false;
    }

    const auto * proposedCombatInterface =
        GetSubject()->TryQueryInterface<GameEffects::IProposedCombatInterface>();
    const auto * combatResultsInterface =
        GetSubject()->TryQueryInterface<GameEffects::ICombatResultsInterface>();
    if (proposedCombatInterface) {
        const auto * player = owner->GetPlayer();
        const auto * combat = proposedCombatInterface->GetCombat();
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingDistrict &&
                GameCore::Player::Manager::GetInstance().IsBarbarian(combat->DefendingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->DefendingUnit &&
                       GameCore::Player::Manager::GetInstance().IsBarbarian(combat->DefendingUnit->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            }
        } else {
            if (combat->AttackingDistrict &&
                GameCore::Player::Manager::GetInstance().IsBarbarian(combat->AttackingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->AttackingUnit &&
                       GameCore::Player::Manager::GetInstance().IsBarbarian(combat->AttackingUnit->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            }
        }
        SetState(state);
        return true;
    }
    if (!combatResultsInterface) {
        return false;
    }

    const auto * player = owner->GetPlayer();
    const auto * results = combatResultsInterface->GetCombatResults();
    const auto & playerManager = GameCore::Player::Manager::GetInstance();
    const auto * attacker = results->GetCombatMember(GameCore::Combat::MEMBER_ATTACKER);
    const auto * defender = results->GetCombatMember(GameCore::Combat::MEMBER_DEFENDER);
    GameCore::PlayerTypes attackerPlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::PlayerTypes defenderPlayer = static_cast<GameCore::PlayerTypes>(-1);
    if (attacker) {
        attackerPlayer = attacker->GetPlayer();
    }
    if (defender) {
        defenderPlayer = defender->GetPlayer();
    }

    if (attackerPlayer == player->GetID() && playerManager.IsBarbarian(defenderPlayer)) {
        state = GameEffects::RequirementState::AlwaysMet;
    } else if (defenderPlayer == player->GetID()) {
        state = static_cast<GameEffects::RequirementState>(
            3 - static_cast<int>(playerManager.IsBarbarian(attackerPlayer)));
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpponentIsBarbarian.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsBarbarian>> autoregOpponentIsBarbarian;
}
