#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a1b770
void Stats::RegisterComponent(Simulation::Components::Game& game, const char* name,
                                GameCore::Game::CreateComponentFunc factory) {
    game.stats_index = game.RegisterComponent(name, std::move(factory));
    game.stats_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2a1b7f0
std::unique_ptr<Stats> Stats::CreateComponent() {
    return std::make_unique<Stats>();
}

// Linux XP2 RVA 0x2a1bc40
// Linux XP2 RVA 0x2a1bd80
Stats::~Stats() { Uninitialize(); }

// Linux XP2 RVA 0x2a1b860
Stats::Stats() = default;

// Linux XP2 RVA 0x2a1b730
const Stats* Stats::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Stats*>(game.GetComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1b750
Stats* Stats::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Stats*>(game.EditComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1c4d0
Simulation::Components::Game* Stats::EditParent() { return static_cast<Simulation::Components::Game*>(parent); }

// Linux XP2 RVA 0x2a1bda0
void Stats::Initialize(GameCore::Game::IInstance* game) {
    parent = game;
    auto* owner = EditParent();
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        unit_count = Definitions::GetUnitDefinitions().GetCount();
        building_count = Definitions::GetBuildingDefinitions().GetCount();
    }
    if (owner && owner->state && owner->state->game.signals)
        Initialize(owner->state->game.GetSignals(), unit_count, building_count);
}

} // namespace GameCore::Game
