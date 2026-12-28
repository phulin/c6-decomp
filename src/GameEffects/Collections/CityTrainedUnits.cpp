#include "GameEffects/Collections/CityTrainedUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/CityTrainedUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b790
bool CityTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239b780
void CityTrainedUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239b770
const char* CityTrainedUnits::GetTypeName() { return "COLLECTION_CITY_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239b6f0
// Linux XP2 RVA 0x239b750
CityTrainedUnits::~CityTrainedUnits() {
    m_OnUnitInitializedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b7a0
bool CityTrainedUnits::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239b7b0
bool CityTrainedUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<ICityInterface>();
    if (!owner || !owner->GetCity()) return false;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitInitializedEventHandle = signals.OnUnitInitialized.Subscribe(
        // Linux XP2 RVA 0x240c370
        [owner, this](const GameCore::Unit::Instance* unit, const GameCore::City::Instance* city) {
            if (city && owner->GetCity() == city) SimpleCollection::AddItem(MakeObject(unit));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/CityTrainedUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>> autoregCityTrainedUnits;
}
