#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_PlayerCapitalCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>> autoregPlayerCapitalCity;
}
