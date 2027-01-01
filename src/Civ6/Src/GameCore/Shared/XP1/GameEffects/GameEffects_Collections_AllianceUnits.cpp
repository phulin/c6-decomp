#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ade0
// Linux XP2 RVA 0x239ae50
AllianceUnits::~AllianceUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239ae70
const char* AllianceUnits::GetTypeName() { return "COLLECTION_ALLIANCE_UNITS"; }

// Linux XP2 RVA 0x239ae80
void AllianceUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239ae90
bool AllianceUnits::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (owner) {
        const auto alliance = owner->GetAlliance();
        auto* first = players.EditValidPlayer(std::get<0>(alliance));
        auto* second = players.EditValidPlayer(std::get<1>(alliance));
        int count = 0;
        if (first && second) {
                if (first->IsAlive()) count += first->GetUnits().GetCount();
            if (second->IsAlive()) count += second->GetUnits().GetCount();
            items.reserve(count);
            if (first->IsAlive()) {
                const auto& roster = first->GetUnits();
                for (auto it = roster.Begin(); it != roster.End(); ++it) {
                    const auto* unit = &*it;
                    if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
                }
            }
            if (second->IsAlive()) {
                const auto& roster = second->GetUnits();
                for (auto it = roster.Begin(); it != roster.End(); ++it) {
                    const auto* unit = &*it;
                    if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
                }
            }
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

// Linux XP2 RVA 0x239b270
void AllianceUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>> autoregAllianceUnits;

} // namespace
