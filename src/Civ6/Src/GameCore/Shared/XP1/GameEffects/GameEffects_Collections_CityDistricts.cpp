#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_CityDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>> autoregCityDistricts;
}
