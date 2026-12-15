#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x245dee0
MajorOpposingTeams::MajorOpposingTeams(Simulation::Modifiers::Collections::Roster& roster)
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
bool MajorOpposingTeams::GetItems(Simulation::Modifiers::Objects& items) {
    if (!data_.team_objects) return false;
    auto& game = data_.team_objects->world.grants.game;
    const auto& players = game.GetAliveMajors();
    items.reserve(players.size());
    for (const auto id : players) {
        const auto team = game.GetTeam(id);
        if (game.turn_state(id).IsAlive() && team != int(m_eTeam))
            items.push_back(Simulation::Modifiers::Events::MakeObject(*data_.team_objects, team));
    }
    std::sort(items.begin(), items.end());
    items.erase(std::unique(items.begin(), items.end()), items.end());
    return true;
}

// Linux XP2 RVA 0x2340280
bool MajorOpposingTeams::OnInitialize() {
    if (!data_.team_objects) return false;
    const auto owner = GetOwner();
    IModifierObject* object = owner.get();
    const auto* team = object ? object->QueryInterface<ITeamInterface>() : nullptr;
    if (!team) return false;
    m_eTeam = team->GetTeam();
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    // Linux XP2 RVA 0x23fb060
    auto changed = [this](const GameCore::Player::Instance* player) { OnPlayerRemovedFromOrAddedToGame(player->GetID()); };
    handles_[0] = signals.player_destroyed.Subscribe(
        [this](Simulation::Modifiers::Id id) { OnPlayerRemovedFromOrAddedToGame(id); });
    handles_[1] = signals.player_initialized.Subscribe(changed);
    handles_[2] = signals.player_revived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340480
void MajorOpposingTeams::OnPlayerRemovedFromOrAddedToGame(Simulation::Modifiers::Id id) {
    auto& game = data_.team_objects->world.grants.game;
    if (game.IsMajor(id) && game.GetTeam(id) != int(m_eTeam)) Invalidate();
}

} // namespace GameEffects::Collections
