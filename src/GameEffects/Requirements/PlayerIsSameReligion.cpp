#include "GameEffects/Requirements/PlayerIsSameReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerIsSameReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf740
void PlayerIsSameReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf800
// Linux XP2 RVA 0x23bf860
PlayerIsSameReligion::~PlayerIsSameReligion() {
    m_OnCityConvertedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf730
const char* PlayerIsSameReligion::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SAME_RELIGION";
}

// Linux XP2 RVA 0x23bf750
bool PlayerIsSameReligion::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConvertedHandle = signals.OnCityConverted.Subscribe(
        // Linux XP2 RVA 0x2415040
        [this](
            const GameCore::Player::Instance* pkConvertingPlayer,
            const GameCore::Player::Instance* pkConvertedPlayer,
            const GameCore::City::Instance&) {
            OnCityConverted(pkConvertingPlayer, pkConvertedPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23bf880
RequirementState PlayerIsSameReligion::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            const auto* context = owner->GetPlayer();
            const auto* subject = target->GetPlayer();
            const auto id = context->GetID();
            if (ArePlayersFollowingSameReligion(id, subject->GetID()))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf990
void PlayerIsSameReligion::OnCityConverted(
    const GameCore::Player::Instance* pkConvertingPlayer,
    const GameCore::Player::Instance* pkConvertedPlayer) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == pkConvertedPlayer->GetID())
        Invalidate();
    else if (subject && subject->GetID() == pkConvertedPlayer->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x23bf900
bool PlayerIsSameReligion::ArePlayersFollowingSameReligion(
    GameCore::PlayerTypes first, GameCore::PlayerTypes second) {
    auto& firstPlayer = GameCore::Context::Globals::GetPlayer(first);
    auto& secondPlayer = GameCore::Context::Globals::GetPlayer(second);
    auto firstType = firstPlayer.GetReligion().GetReligionTypeCreated();
    if (firstType == GameCore::ReligionTypes::NO_RELIGION)
        firstType = firstPlayer.GetReligion().GetReligionInMajorityOfCities();

    auto secondType = secondPlayer.GetReligion().GetReligionTypeCreated();
    if (secondType == GameCore::ReligionTypes::NO_RELIGION)
        secondType = secondPlayer.GetReligion().GetReligionInMajorityOfCities();

    return firstType != GameCore::ReligionTypes::NO_RELIGION &&
        secondType != GameCore::ReligionTypes::NO_RELIGION && firstType == secondType;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSameReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameReligion>> autoregPlayerIsSameReligion;
}
