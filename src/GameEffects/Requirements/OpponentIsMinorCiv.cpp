#include "GameEffects/Requirements/OpponentIsMinorCiv.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameEffects/Requirements/OpponentIsMinorCiv.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6ba0
const char * OpponentIsMinorCiv::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_MINOR_CIV";
}

// Linux XP2 RVA 0x23b6bb0
void OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6bc0
bool OpponentIsMinorCiv::OnInitialize(const GameEffects::RequirementParameters &) {
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        const auto * combat = subject->GetCombat();
        const bool attacking = combat->PlayerIsAttacking(player->GetID());
        if (attacking) {
            if (combat->DefendingDistrict &&
                GameCore::Player::Manager::GetInstance().IsMinor(combat->DefendingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->DefendingUnit) {
                state = GameCore::Player::Manager::GetInstance().IsMinor(combat->DefendingUnit->GetOwner())
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
            }
        } else {
            if (combat->AttackingDistrict &&
                GameCore::Player::Manager::GetInstance().IsMinor(combat->AttackingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->AttackingUnit) {
                state = GameCore::Player::Manager::GetInstance().IsMinor(combat->AttackingUnit->GetOwner())
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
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
#include "GameEffects/Requirements/OpponentIsMinorCiv.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsMinorCiv>> autoregOpponentIsMinorCiv;
}
