#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2467680
TeamUnits::TeamUnits(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x2342f40
// Linux XP2 RVA 0x2342fb0
TeamUnits::~TeamUnits() {
    Disconnect();
}

// Linux XP2 RVA 0x2342fd0
const char* TeamUnits::GetTypeName() { return "COLLECTION_TEAM_UNITS"; }

// Linux XP2 RVA 0x2342fe0
void TeamUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2342ff0
bool TeamUnits::GetItems(Simulation::Modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& objects = *data_.team_objects;
    auto& game = objects.world.grants.game;
    const auto& players = game.GetAlive();
    IModifierObject* object = GetOwner().get();
    const auto* owner = object ? object->QueryInterface<ITeamInterface>() : nullptr;
    if (!owner) return true;
    const auto team = int(owner->GetTeam());
    std::size_t count = 0;
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto row = objects.world.grants.players.find(id);
        if (row == objects.world.grants.players.end()) continue;
        const auto* manager = &row->second;
        count += manager->GetCount();
    }
    items.reserve(count);
    for (const auto id : players) {
        if (!game.turn_state(id).IsAlive() || game.GetTeam(id) != team) continue;
        const auto row = objects.world.grants.players.find(id);
        if (row == objects.world.grants.players.end()) continue;
        const auto* manager = &row->second;
        for (auto it = manager->Begin(); it != manager->End(); ++it) {
            const auto& unit = it->second;
            if (!unit.operations.IsDelayedDeath()) items.push_back(objects.MakeObject(&unit));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23431f0
bool TeamUnits::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.unit_created.Subscribe(
        // Linux XP2 RVA 0x23fc8d0
        [this](const auto*, const auto*) { OnUnitCreatedOrDestroyed(); });
    handles_[1] = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fc9b0
        [this](const auto*) { OnUnitCreatedOrDestroyed(); });
    return true;
}

// Linux XP2 RVA 0x2343330
void TeamUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
