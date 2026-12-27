#include "GameEffects/Collections/PlayerUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342060
void PlayerUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342050
const char* PlayerUnits::GetTypeName() { return "COLLECTION_PLAYER_UNITS"; }

// Linux XP2 RVA 0x2341fc0
// Linux XP2 RVA 0x2342030
PlayerUnits::~PlayerUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342070
bool PlayerUnits::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* player = owner->GetPlayer();
    if (!player) return true;
    const auto& roster = player->GetUnits();
    for (auto it = roster.Begin(); it != roster.End(); ++it) {
        const auto& unit = *it;
        if (!unit.IsDelayedDeath()) items.emplace_back(MakeObject(&unit));
    }
    return true;
}

// Linux XP2 RVA 0x23421b0
bool PlayerUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x23fc1c0
        [this, id](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            if (unit->GetOwner() == id)
                SimpleCollection::AddItem(MakeObject(unit));
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fc2f0
        [this, id](GameCore::Unit::Instance* unit) {
            if (unit->GetOwner() == id)
                SimpleCollection::RemoveItem(MakeObject(unit));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>> autoregPlayerUnits;
}
