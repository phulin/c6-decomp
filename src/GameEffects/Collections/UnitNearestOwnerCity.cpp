#include "GameEffects/Collections/UnitNearestOwnerCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/UnitNearestOwnerCity.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23a0650
void UnitNearestOwnerCity::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23a0640
const char* UnitNearestOwnerCity::GetTypeName() { return "COLLECTION_UNIT_NEAREST_OWNER_CITY"; }

// Linux XP2 RVA 0x23a0660
// Linux XP2 RVA 0x23a06d0
UnitNearestOwnerCity::~UnitNearestOwnerCity() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23a06f0
bool UnitNearestOwnerCity::GetItems(ModifierObjectReferenceList& items) {
    const auto& owner = GetOwner();
    auto* playerInterface = owner->QueryInterface<IPlayerInterface>();
    auto* unitInterface = owner->TryQueryInterface<IUnitInterface>();
    if (playerInterface && unitInterface) {
        const auto* player = playerInterface->GetPlayer();
        const auto* unit = unitInterface->GetUnit();
        if (unit && unit->GetPlot()) {
            const auto* city = player->GetCities().FindClosest(unit->GetPlot(), true, player->GetID());
            if (city) items.emplace_back(MakeObject(city));
        }
    } else {
        auto* city = owner->TryQueryInterface<ICityInterface>();
        if (playerInterface && city && city->GetCity()) items.emplace_back(MakeObject(city->GetCity()));
    }
    return true;
}

// Linux XP2 RVA 0x23a0850
bool UnitNearestOwnerCity::OnInitialize(const CollectionParameters& parameters) {
    if (!parameters.Owner || !parameters.Owner->QueryInterface<IPlayerInterface>()) return false;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240eba0
        [this](GameCore::City::Instance* city, bool) {
            OnCityBuiltOrDestroyed(city);
        });
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240ec80
        [this](GameCore::City::Instance* city) {
            OnCityBuiltOrDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23a09a0
void UnitNearestOwnerCity::OnCityBuiltOrDestroyed(GameCore::City::Instance* city) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    const auto id = owner ? owner->GetPlayerId() : GameCore::PlayerTypes::NO_PLAYER;
    if (city->GetOwner() == id) Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/UnitNearestOwnerCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>> autoregUnitNearestOwnerCity;
}
