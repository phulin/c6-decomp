#include "c6/stats/game_stats.hpp"
#include "c6/initialization/game_instance.hpp"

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
