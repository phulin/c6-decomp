#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerCapturedCities.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e7b0
bool PlayerCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239e790
const char* PlayerCapturedCities::GetTypeName() { return "COLLECTION_PLAYER_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x239e7a0
void PlayerCapturedCities::GetTypeInfo(TypeInfo&) {}



// Linux XP2 RVA 0x239e7c0
bool PlayerCapturedCities::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239e7d0
bool PlayerCapturedCities::OnInitialize(const CollectionParameters& parameters) {
    if (auto* owner = GetOwner()->QueryInterface<IPlayerInterface>())
        m_PlayerId = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals.OnCityConquered.Subscribe(
        std::bind(&PlayerCapturedCities::OnCityConquered, this, std::placeholders::_1, std::placeholders::_2));
    m_OnCityOccupiedEventHandle = signals.OnCityOccupied.Subscribe(
        std::bind(&PlayerCapturedCities::OnCityOccupied, this, std::placeholders::_1, std::placeholders::_2));
    m_OnLastCityOccupiedEventHandle = signals.OnLastCityOccupied.Subscribe(
        std::bind(&PlayerCapturedCities::OnCityOccupied, this, std::placeholders::_1, std::placeholders::_2));
    return true;
}

// Linux XP2 RVA 0x239e9f0
void PlayerCapturedCities::OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    const auto id = pCity->GetOwner();
    if (pCity && id == m_PlayerId && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::AddItem(MakeObject(pCity));
}



} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>> autoregPlayerCapturedCities;
}

namespace GameEffects::Collections {

PlayerCapturedCities::~PlayerCapturedCities() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityOccupiedEventHandle.Unsubscribe();
    m_OnLastCityOccupiedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Collections
