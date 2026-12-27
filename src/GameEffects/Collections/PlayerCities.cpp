#include "GameEffects/Collections/PlayerCities.hpp"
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
#include "au/GameEffects/Collections/PlayerCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239eb90
void PlayerCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239eb80
const char* PlayerCities::GetTypeName() { return "COLLECTION_PLAYER_CITIES"; }

// Linux XP2 RVA 0x239eaf0
// Linux XP2 RVA 0x239eb60
PlayerCities::~PlayerCities() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239eba0
bool PlayerCities::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* player = owner->GetPlayer();
    if (!player) return true;
    const auto& roster = player->GetCities();
    for (auto it = roster.Begin(); it != roster.End(); ++it) {
        const auto& city = *it;
        if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
    }
    return true;
}

// Linux XP2 RVA 0x239ece0
bool PlayerCities::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240d970
        [this, id](GameCore::City::Instance* city, bool) {
            if (city->GetOwner() == id && !city->IsDelayedDeath())
                SimpleCollection::AddItem(MakeObject(city));
        });
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240dab0
        [this, id](GameCore::City::Instance* city) {
            if (city->GetOwner() == id)
                SimpleCollection::RemoveItem(MakeObject(city));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>> autoregPlayerCities;
}
