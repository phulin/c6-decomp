#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerCapturedCities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
    if (id == m_PlayerId && pCity && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::AddItem(MakeObject(pCity));
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"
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

namespace GameEffects::Collections {

void PlayerCapturedCities::OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    const auto id = pCity->GetOwner();
    if (id == m_PlayerId && pCity && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::RemoveItem(MakeObject(pCity));
}

} // namespace GameEffects::Collections
