#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/TeamUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342fd0
const char* TeamUnits::GetTypeName() { return "COLLECTION_TEAM_UNITS"; }

// Linux XP2 RVA 0x2342fe0
void TeamUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2343330
void TeamUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x2342f40
// Linux XP2 RVA 0x2342fb0
TeamUnits::~TeamUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342ff0
bool TeamUnits::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (!owner) return true;
    const auto team = owner->GetTeam();
    unsigned long long count = 0;
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        count += player->GetUnits().GetCount();
    }
    items.reserve(count);
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        const auto& roster = player->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.emplace_back(MakeObject(&unit));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23431f0
bool TeamUnits::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x23fc8d0
        [this](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            OnUnitCreatedOrDestroyed();
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fc9b0
        [this](GameCore::Unit::Instance* unit) {
            OnUnitCreatedOrDestroyed();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/TeamUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>> autoregTeamUnits;
}
