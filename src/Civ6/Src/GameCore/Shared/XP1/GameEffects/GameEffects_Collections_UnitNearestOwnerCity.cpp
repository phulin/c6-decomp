#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_UnitNearestOwnerCity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23a0640
const char* UnitNearestOwnerCity::GetTypeName() { return "COLLECTION_UNIT_NEAREST_OWNER_CITY"; }

// Linux XP2 RVA 0x23a0650
void UnitNearestOwnerCity::GetTypeInfo(TypeInfo&) {}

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
            const auto& cities = player->GetCities();
            const auto* city = cities.FindClosest(unit->GetPlot(), true, player->GetID());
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
    auto id = GameCore::PlayerTypes::NO_PLAYER;
    if (auto* owner = GetOwner()->QueryInterface<IPlayerInterface>()) id = owner->GetPlayerId();
    if (city->GetOwner() == id) Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>> autoregUnitNearestOwnerCity;

} // namespace
