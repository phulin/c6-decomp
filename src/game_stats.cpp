#include "c6/game_stats.hpp"
#include "c6/game_instance.hpp"

namespace c6::stats {

// Linux XP2 RVA 0x2a1b860
GameStats::GameStats() = default;

// Linux XP2 RVA 0x2a1b730
const GameStats* GameStats::Get(const components::Game& game) {
    return dynamic_cast<const GameStats*>(game.GetComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1b750
GameStats* GameStats::Edit(components::Game& game) {
    return dynamic_cast<GameStats*>(game.EditComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1c4d0
components::Game* GameStats::EditParent() { return parent; }

void GameStats::Initialize() {
    auto* owner = EditParent();
    if (owner && owner->state && owner->state->game.signals)
        Initialize(owner->state->game.GetSignals(), unit_count, building_count);
}

} // namespace c6::stats

#if 0 // XP2 scaffold
// GameCore::Game::Stats
// XP2 pending 0x2a1b770
void c6::stats::GameStats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2a1b770";
}
// XP2 pending 0x2a1b7f0
GameCore::Game::Stats * c6::stats::GameStats::CreateComponent() {
    throw "TODO: reconstruct 0x2a1b7f0";
}
// XP2 pending 0x2a1bc40
c6::stats::GameStats::~GameStats() {
    throw "TODO: reconstruct 0x2a1bc40";
}
// XP2 pending 0x2a1bd80
c6::stats::GameStats::~GameStats() {
    throw "TODO: reconstruct 0x2a1bd80";
}
#endif // XP2 scaffold
