#include "GameEffects/Requirements/OpponentIsFreeCity.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameEffects/Requirements/OpponentIsFreeCity.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6a10
const char * OpponentIsFreeCity::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FREE_CITY";
}

// Linux XP2 RVA 0x23b6a20
void OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6a30
bool OpponentIsFreeCity::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!owner) {
        return false;
    }
    const auto * subject = GetSubject()->TryQueryInterface<GameEffects::IProposedCombatInterface>();
    if (!subject) {
        return false;
    }
    const auto * player = owner->GetPlayer();
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * combat = subject->GetCombat();
    if (combat->PlayerIsAttacking(player->GetID())) {
        if (combat->DefendingDistrict &&
            GameCore::Player::Manager::GetInstance().IsFreeCities(combat->DefendingDistrict->GetOwner())) {
            state = GameEffects::RequirementState::AlwaysMet;
        } else if (combat->DefendingUnit) {
            state = GameCore::Player::Manager::GetInstance().IsFreeCities(combat->DefendingUnit->GetOwner())
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    } else {
        if (combat->AttackingDistrict &&
            GameCore::Player::Manager::GetInstance().IsFreeCities(combat->AttackingDistrict->GetOwner())) {
            state = GameEffects::RequirementState::AlwaysMet;
        } else if (combat->AttackingUnit) {
            state = GameCore::Player::Manager::GetInstance().IsFreeCities(combat->AttackingUnit->GetOwner())
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpponentIsFreeCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFreeCity>> autoregOpponentIsFreeCity;
}
