#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerOnNonHomeContinent.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerOnNonHomeContinent>> autoregPlayerOnNonHomeContinent;
}
