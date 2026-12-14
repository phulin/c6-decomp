#include "GameEffects/Collections/AllTeams.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/external_types.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x245a630
AllTeams::AllTeams(c6::modifiers::collections::Roster& roster)
    : RosterCollection(roster) {}

// Linux XP2 RVA 0x233ed60
// Linux XP2 RVA 0x233ee00
AllTeams::~AllTeams() {
    Disconnect();
}

// Linux XP2 RVA 0x233ee20
const char* AllTeams::GetTypeName() { return "COLLECTION_ALL_TEAMS"; }

// Linux XP2 RVA 0x233ee30
void AllTeams::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x233ee40
bool AllTeams::GetItems(c6::modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& game = data_.team_objects->world.grants.game;
    const auto& players = game.GetAlive();
    items.reserve(players.size());
    for (const auto id : players) {
        if (game.turn_state(id).IsAlive())
            items.push_back(c6::modifiers::events::MakeObject(*data_.team_objects, game.GetTeam(id)));
    }
    items.erase(std::unique(items.begin(), items.end()), items.end());
    return true;
}

// Linux XP2 RVA 0x233ef60
bool AllTeams::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    // Linux XP2 RVA 0x23fa580
    auto changed = [this](const c6::initialization::Player*) { OnPlayerRemovedFromOrAddedToGame(); };
    handles_[0] = signals.player_destroyed.Subscribe(
        [this](c6::modifiers::Id) { OnPlayerRemovedFromOrAddedToGame(); });
    handles_[1] = signals.player_initialized.Subscribe(changed);
    handles_[2] = signals.player_revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x233f100
void AllTeams::OnPlayerRemovedFromOrAddedToGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
