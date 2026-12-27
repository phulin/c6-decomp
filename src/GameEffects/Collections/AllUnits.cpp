#include "GameEffects/Collections/AllUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f3e0
void AllUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233f3d0
const char* AllUnits::GetTypeName() { return "COLLECTION_ALL_UNITS"; }

// Linux XP2 RVA 0x233f340
// Linux XP2 RVA 0x233f3b0
AllUnits::~AllUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233f3f0
bool AllUnits::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    unsigned count = 0;
    for (const auto* player : players) {
        count += player->GetUnits().GetCount();
    }
    items.reserve(count);
    for (const auto* player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        const auto& roster = player->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.emplace_back(MakeObject(&unit));
        }
    }
    return true;
}

// Linux XP2 RVA 0x233f670
bool AllUnits::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x23fa8b0
        [this](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            SimpleCollection::AddItem(MakeObject(unit));
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fa9d0
        [this](GameCore::Unit::Instance* unit) {
            SimpleCollection::RemoveItem(MakeObject(unit));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>> autoregAllUnits;
}
