#include "GameEffects/Requirements/PlayerSharesHomeContinent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "au/GameEffects/Requirements/PlayerSharesHomeContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c2ed0
const char * PlayerSharesHomeContinent::GetTypeName() { return "REQUIREMENT_PLAYER_SHARES_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23c2ee0
void PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c3130
// Linux XP2 RVA 0x23c3200
PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c32c0
void PlayerSharesHomeContinent::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c3400
void PlayerSharesHomeContinent::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c3360
void PlayerSharesHomeContinent::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c2ef0
bool PlayerSharesHomeContinent::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x24163d0
        [this](GameCore::City::Instance* const& city, bool) {
            OnCityBuilt(city);
        });
    // Linux XP2 RVA 0x24164b0
    const auto changed = [this](GameCore::PlayerTypes player, const GameCore::City::Instance* city) {
        OnCityConquered(player, city);
    };
    m_OnCityConqueredHandle = signals.OnCityOccupied.Subscribe(changed);
    m_OnLastCityConqueredHandle = signals.OnLastCityOccupied.Subscribe(changed);
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2416590
        [this](GameCore::City::Instance* const& city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23c3220
RequirementState PlayerSharesHomeContinent::Test() {
    const auto contextId = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subjectId = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& context = GameCore::Context::Globals::GetPlayer(contextId);
    const auto& subject = GameCore::Context::Globals::GetPlayer(subjectId);
    if (contextId != subjectId) {
        if (context.GetCapitalContinent() == subject.GetCapitalContinent()) {
            if (context.GetCapitalContinent() != GameCore::ContinentTypes::NO_CONTINENT)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerSharesHomeContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerSharesHomeContinent>> autoregPlayerSharesHomeContinent;
}
