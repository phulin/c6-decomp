#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSameReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameReligion>> autoregPlayerIsSameReligion;
}
