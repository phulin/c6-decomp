#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllCapitalCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e1b0
const char* AllCapitalCities::GetTypeName() { return "COLLECTION_ALL_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x233e1c0
void AllCapitalCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233e540
void AllCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x233e550
void AllCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

// Linux XP2 RVA 0x233e120
// Linux XP2 RVA 0x233e190
AllCapitalCities::~AllCapitalCities() {
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
    m_PlayerRemovedFromGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233e1d0
bool AllCapitalCities::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* player : players) {
        const auto& roster = player->GetCities();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& city = *it;
            if (city.IsCapital() && !city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
        }
    }
    return true;
}

// Linux XP2 RVA 0x233e400
bool AllCapitalCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalCityChangedEventHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x23f9f90
        [this](const GameCore::City::Instance*) {
            OnPlayerCapitalCityChanged();
        });
    m_PlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fa070
        [this](GameCore::Player::Instance*) {
            OnPlayerRemovedFromGame();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllCapitalCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>> autoregAllCapitalCities;
}
