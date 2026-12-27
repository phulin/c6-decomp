#include "GameEffects/Collections/AllianceUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllianceUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ae80
void AllianceUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239b270
void AllianceUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x239ae70
const char* AllianceUnits::GetTypeName() { return "COLLECTION_ALLIANCE_UNITS"; }

// Linux XP2 RVA 0x239ade0
// Linux XP2 RVA 0x239ae50
AllianceUnits::~AllianceUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239ae90
bool AllianceUnits::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return true;
    const auto alliance = owner->GetAlliance();
    auto* first = players.EditValidPlayer(std::get<0>(alliance));
    auto* second = players.EditValidPlayer(std::get<1>(alliance));
    if (!first || !second) return true;
    int count = 0;
    if (first->IsAlive()) count += first->GetUnits().GetCount();
    if (second->IsAlive()) count += second->GetUnits().GetCount();
    items.reserve(count);
    if (first->IsAlive()) {
        const auto& roster = first->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.emplace_back(MakeObject(&unit));
        }
    }
    if (second->IsAlive()) {
        const auto& roster = second->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.emplace_back(MakeObject(&unit));
        }
    }
    return true;
}

// Linux XP2 RVA 0x239b130
bool AllianceUnits::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x240be90
        [this](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            OnUnitCreatedOrDestroyed();
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x240bf70
        [this](GameCore::Unit::Instance* unit) {
            OnUnitCreatedOrDestroyed();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllianceUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>> autoregAllianceUnits;
}
