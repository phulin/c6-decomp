#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f340
// Linux XP2 RVA 0x233f3b0
AllUnits::~AllUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233f3d0
const char* AllUnits::GetTypeName() { return "COLLECTION_ALL_UNITS"; }

// Linux XP2 RVA 0x233f3e0
void AllUnits::GetTypeInfo(TypeInfo&) {}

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
            const auto* unit = &*it;
            if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>> autoregAllUnits;

} // namespace
