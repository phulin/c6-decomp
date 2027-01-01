#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_PlayerUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2341fc0
// Linux XP2 RVA 0x2342030
PlayerUnits::~PlayerUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342050
const char* PlayerUnits::GetTypeName() { return "COLLECTION_PLAYER_UNITS"; }

// Linux XP2 RVA 0x2342060
void PlayerUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342070
bool PlayerUnits::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (owner) {
        const auto* player = owner->GetPlayer();
        if (player) {
            const auto& roster = player->GetUnits();
            for (auto it = roster.Begin(); it != roster.End(); ++it) {
                const auto* unit = &*it;
                if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23421b0
bool PlayerUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    const auto added =
        // Linux XP2 RVA 0x23fc1c0
        [this, id](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            if (unit->GetOwner() == id)
                SimpleCollection::AddItem(MakeObject(unit));
        };
    const auto removed =
        // Linux XP2 RVA 0x23fc2f0
        [this, id](GameCore::Unit::Instance* unit) {
            if (unit->GetOwner() == id)
                SimpleCollection::RemoveItem(MakeObject(unit));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(added);
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(removed);
    return true;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>> autoregPlayerUnits;

} // namespace
