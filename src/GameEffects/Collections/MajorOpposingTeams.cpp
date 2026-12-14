#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameEffects/type_info.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/external_types.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x245dee0
MajorOpposingTeams::MajorOpposingTeams(c6::modifiers::collections::Roster& roster)
    : RosterCollection(roster) {}

// Linux XP2 RVA 0x2340060
// Linux XP2 RVA 0x2340100
MajorOpposingTeams::~MajorOpposingTeams() {
    Disconnect();
}

// Linux XP2 RVA 0x2340120
const char* MajorOpposingTeams::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_TEAMS"; }

// Linux XP2 RVA 0x2340130
void MajorOpposingTeams::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all teams containing major players EXCEPT the owner team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// Linux XP2 RVA 0x2340160
bool MajorOpposingTeams::GetItems(c6::modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& game = data_.team_objects->world.grants.game;
    const auto& players = game.GetAliveMajors();
    items.reserve(players.size());
    for (const auto id : players) {
        const auto team = game.GetTeam(id);
        if (game.turn_state(id).IsAlive() && team != team_)
            items.push_back(c6::modifiers::events::MakeObject(*data_.team_objects, team));
    }
    std::sort(items.begin(), items.end());
    items.erase(std::unique(items.begin(), items.end()), items.end());
    return true;
}

// Linux XP2 RVA 0x2340280
bool MajorOpposingTeams::OnInitialize() {
    if (!data_.team_objects) return false;
    const auto* team = dynamic_cast<const c6::modifiers::events::TeamInterface*>(GetOwner().get());
    if (!team) return false;
    team_ = team->GetTeam();
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    // Linux XP2 RVA 0x23fb060
    auto changed = [this](const c6::initialization::Player* player) { OnPlayerRemovedFromOrAddedToGame(player->GetID()); };
    handles_[0] = signals.player_destroyed.Subscribe(
        [this](c6::modifiers::Id id) { OnPlayerRemovedFromOrAddedToGame(id); });
    handles_[1] = signals.player_initialized.Subscribe(changed);
    handles_[2] = signals.player_revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340480
void MajorOpposingTeams::OnPlayerRemovedFromOrAddedToGame(c6::modifiers::Id id) {
    auto& game = data_.team_objects->world.grants.game;
    if (game.IsMajor(id) && game.GetTeam(id) != team_) Invalidate();
}

} // namespace GameEffects::Collections
