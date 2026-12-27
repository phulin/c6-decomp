#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Requirements/OpponentIsOtherReligion.hpp"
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
#include "GameCore/Unit/Instance.hpp"
#include "au/GameEffects/Requirements/OpponentIsOtherReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b520
const char * OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b6a0
bool OpponentIsOtherReligion::ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) {
    const auto& first = GameCore::Context::Globals::GetPlayer(ePlayer1);
    const auto& second = GameCore::Context::Globals::GetPlayer(ePlayer2);
    auto a = first.GetReligion().GetReligionTypeCreated();
    if (a == GameCore::ReligionTypes::NO_RELIGION)
        a = first.GetReligion().GetReligionInMajorityOfCities();
    auto b = second.GetReligion().GetReligionTypeCreated();
    if (b == GameCore::ReligionTypes::NO_RELIGION)
        b = second.GetReligion().GetReligionInMajorityOfCities();
    return a != GameCore::ReligionTypes::NO_RELIGION && b != GameCore::ReligionTypes::NO_RELIGION && a != b;
}

// Linux XP2 RVA 0x237b540
bool OpponentIsOtherReligion::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    auto state = GameEffects::RequirementState::NotMet;
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        const auto * combat = subject->GetCombat();
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingDistrict &&
                ArePlayersFollowingDifferentReligions(player->GetID(), combat->DefendingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            } else if (combat->DefendingUnit &&
                       ArePlayersFollowingDifferentReligions(player->GetID(), combat->DefendingUnit->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            }
        } else {
            if (combat->AttackingDistrict &&
                ArePlayersFollowingDifferentReligions(player->GetID(), combat->AttackingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            } else if (combat->AttackingUnit &&
                       ArePlayersFollowingDifferentReligions(player->GetID(), combat->AttackingUnit->GetOwner())) {
                state = GameEffects::RequirementState::Met;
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
#include "GameEffects/Requirements/OpponentIsOtherReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsOtherReligion>> autoregOpponentIsOtherReligion;
}
