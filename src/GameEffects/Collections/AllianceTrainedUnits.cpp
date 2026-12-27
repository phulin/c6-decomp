#include "GameEffects/Collections/AllianceTrainedUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllianceTrainedUnits.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ac70
bool AllianceTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239ac60
void AllianceTrainedUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239ac50
const char* AllianceTrainedUnits::GetTypeName() { return "COLLECTION_ALLIANCE_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239abd0
// Linux XP2 RVA 0x239ac30
AllianceTrainedUnits::~AllianceTrainedUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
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

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllianceTrainedUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>> autoregAllianceTrainedUnits;
}
