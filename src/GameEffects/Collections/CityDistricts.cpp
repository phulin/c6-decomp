#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Collections/CityDistricts.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/CityDistricts.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b320
void CityDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239b310
const char* CityDistricts::GetTypeName() { return "COLLECTION_CITY_DISTRICTS"; }

// Linux XP2 RVA 0x239b280
// Linux XP2 RVA 0x239b2f0
CityDistricts::~CityDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b330
bool CityDistricts::GetItems(ModifierObjectReferenceList& items) {
    ModifierObjectReferenceList list;
    auto* owner = GetOwner()->QueryInterface<ICityInterface>();
    if (!owner) return true;
    const auto* city = owner->GetCity();
    if (!city) return true;
    const auto& districts = city->GetDistricts();
    for (auto id : districts) {
        const auto* district = districts.GetDistrictByID(id);
        if (district && district->IsComplete() && !district->IsMarkedForDelete())
            items.push_back(MakeObject(district));
    }
    return true;
}

// Linux XP2 RVA 0x239b4a0
bool CityDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<ICityInterface>();
    if (!owner) return false;
    const auto id = owner->GetCityComponentId();
    const auto onDistrictBuilt =
        // Linux XP2 RVA 0x240c080
        [this, id](GameCore::District::Instance* district, bool) {
            if (district->GetCity()->GetComponentID() == id && district->IsComplete() && !district->IsMarkedForDelete())
                SimpleCollection::AddItem(MakeObject(district));
        };
    const auto onDistrictDestroyed =
        // Linux XP2 RVA 0x240c220
        [this, id](GameCore::District::Instance* district) {
            if (district->GetCity()->GetComponentID() == id)
                SimpleCollection::RemoveItem(MakeObject(district));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(onDistrictBuilt);
    m_OnDistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(onDistrictDestroyed);
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/CityDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>> autoregCityDistricts;
}
