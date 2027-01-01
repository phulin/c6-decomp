#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_TeamUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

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

// Linux XP2 RVA 0x2342f40
// Linux XP2 RVA 0x2342fb0
TeamUnits::~TeamUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342fd0
const char* TeamUnits::GetTypeName() { return "COLLECTION_TEAM_UNITS"; }

// Linux XP2 RVA 0x2342fe0
void TeamUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342ff0
bool TeamUnits::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (owner) {
        const auto team = owner->GetTeam();
        std::uint64_t count = 0;
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            count += player->GetUnits().GetCount();
        }
        items.reserve(count);
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            const auto& roster = player->GetUnits();
            for (auto it = roster.Begin(); it != roster.End(); ++it) {
                const auto* unit = &*it;
                if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
            }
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

// Linux XP2 RVA 0x2343330
void TeamUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>> autoregTeamUnits;

} // namespace
