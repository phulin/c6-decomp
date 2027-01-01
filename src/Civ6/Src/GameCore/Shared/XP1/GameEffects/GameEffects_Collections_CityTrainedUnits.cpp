#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_CityTrainedUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b6f0
// Linux XP2 RVA 0x239b750
CityTrainedUnits::~CityTrainedUnits() {
    m_OnUnitInitializedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b770
const char* CityTrainedUnits::GetTypeName() { return "COLLECTION_CITY_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239b780
void CityTrainedUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239b790
bool CityTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239b7a0
bool CityTrainedUnits::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239b7b0
bool CityTrainedUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<ICityInterface>();
    if (!owner || !owner->GetCity()) return false;
    const auto handler =
        // Linux XP2 RVA 0x240c370
        [owner, this](const GameCore::Unit::Instance* unit, const GameCore::City::Instance* city) {
            if (city && city == owner->GetCity()) SimpleCollection::AddItem(MakeObject(unit));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitInitializedEventHandle = signals.OnUnitInitialized.Subscribe(handler);
    return true;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>> autoregCityTrainedUnits;

} // namespace
