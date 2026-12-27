#include "GameEffects/Collections/PlayerCapitalCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerCapitalCity.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2341000
void PlayerCapitalCity::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2340ff0
const char* PlayerCapitalCity::GetTypeName() { return "COLLECTION_PLAYER_CAPITAL_CITY"; }

// Linux XP2 RVA 0x2340f60
// Linux XP2 RVA 0x2340fd0
PlayerCapitalCity::~PlayerCapitalCity() {
    m_CityDestroyedEventHandle.Unsubscribe();
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2341010
bool PlayerCapitalCity::GetItems(ModifierObjectReferenceList& items) {
    items.reserve(1);
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* player = owner->GetPlayer();
    const auto& roster = player->GetCities();
    for (auto it = roster.Begin(); it != roster.End(); ++it) {
        const auto& city = *it;
        if (city.IsCapital() && !city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
    }
    return true;
}

// Linux XP2 RVA 0x2341150
bool PlayerCapitalCity::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalCityChangedEventHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x23fb6f0
        [this](const GameCore::City::Instance* city) {
            OnPlayerCapitalCityChanged(city);
        });
    m_CityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fb7d0
        [this](const GameCore::City::Instance* city) {
            if (!city->IsTransferring()) OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x2341290
void PlayerCapitalCity::OnPlayerCapitalCityChanged(const GameCore::City::Instance* newCapital) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    const auto id = owner ? owner->GetPlayerId() : GameCore::PlayerTypes::NO_PLAYER;
    if (newCapital->GetOwner() == id) Invalidate();
}

// Linux XP2 RVA 0x23412e0
void PlayerCapitalCity::OnCityDestroyed(const GameCore::City::Instance* city) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    const auto id = owner ? owner->GetPlayerId() : GameCore::PlayerTypes::NO_PLAYER;
    if (id == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerCapitalCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>> autoregPlayerCapitalCity;
}
