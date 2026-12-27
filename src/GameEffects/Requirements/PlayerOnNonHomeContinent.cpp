#include "GameEffects/Requirements/PlayerOnNonHomeContinent.hpp"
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
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameEffects/Requirements/PlayerOnNonHomeContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c1e70
const char * PlayerOnNonHomeContinent::GetTypeName() { return "REQUIREMENT_PLAYER_ON_NON_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23c1e80
void PlayerOnNonHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c20d0
// Linux XP2 RVA 0x23c21a0
PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2300
void PlayerOnNonHomeContinent::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c2440
void PlayerOnNonHomeContinent::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c23a0
void PlayerOnNonHomeContinent::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1e90
bool PlayerOnNonHomeContinent::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2415db0
        [this](GameCore::City::Instance* const& city, bool) {
            OnCityBuilt(city);
        });
    // Linux XP2 RVA 0x2415e90
    const auto changed = [this](GameCore::PlayerTypes player, const GameCore::City::Instance* city) {
        OnCityConquered(player, city);
    };
    m_OnCityConqueredHandle = signals.OnCityOccupied.Subscribe(changed);
    m_OnLastCityConqueredHandle = signals.OnLastCityOccupied.Subscribe(changed);
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2415f70
        [this](GameCore::City::Instance* const& city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23c21c0
RequirementState PlayerOnNonHomeContinent::Test() {
    const auto contextId = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subjectId = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& context = GameCore::Context::Globals::GetPlayer(contextId);
    const auto& subject = GameCore::Context::Globals::GetPlayer(subjectId);
    if (contextId == subjectId) return RequirementState::NotMet;
    if (context.GetCapitalContinent() == GameCore::ContinentTypes::NO_CONTINENT) return RequirementState::NotMet;
    for (auto city = subject.GetCities().Begin(); city != subject.GetCities().End(); ++city) {
        const auto* plot = city->GetPlot();
        if (plot && plot->GetContinentType() != context.GetCapitalContinent()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerOnNonHomeContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOnNonHomeContinent>> autoregPlayerOnNonHomeContinent;
}
