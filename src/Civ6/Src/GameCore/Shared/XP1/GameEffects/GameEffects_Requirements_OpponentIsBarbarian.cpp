#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentIsBarbarian.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsBarbarian>> autoregOpponentIsBarbarian;
}
