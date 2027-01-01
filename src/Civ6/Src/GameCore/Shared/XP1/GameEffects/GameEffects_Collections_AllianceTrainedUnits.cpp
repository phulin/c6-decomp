#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceTrainedUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <functional>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239abd0
// Linux XP2 RVA 0x239ac30
AllianceTrainedUnits::~AllianceTrainedUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239ac50
const char* AllianceTrainedUnits::GetTypeName() { return "COLLECTION_ALLIANCE_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239ac60
void AllianceTrainedUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239ac70
bool AllianceTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239ac80
bool AllianceTrainedUnits::OnInitialize(const CollectionParameters& parameters) {
    if (auto* owner = GetOwner()->QueryInterface<IAllianceInterface>())
        m_Alliance = owner->GetAlliance();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        std::bind(&AllianceTrainedUnits::OnUnitCreated, this, std::placeholders::_1));
    return true;
}

// Linux XP2 RVA 0x239add0
bool AllianceTrainedUnits::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239ad60
void AllianceTrainedUnits::OnUnitCreated(const UnitReference& unit) {
    if (unit->GetOwner() == std::get<0>(m_Alliance) || unit->GetOwner() == std::get<1>(m_Alliance))
        SimpleCollection::AddItem(MakeObject(unit));
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>> autoregAllianceTrainedUnits;

} // namespace
