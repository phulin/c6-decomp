#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct ProposalEffects; }
namespace GameCore::Player { struct Culture; }
namespace GameCore::Game { struct Culture; }



namespace Simulation::Diplomacy {

struct StateAction {
    Int index;
    bool team_only = false;
};

struct DiplomaticActions {
    GameCore::Diplomacy::Manager& sessions;
    ProposalEffects& proposals;
    bool paused = false;
    Int purchase_divisor = 5;
    const GameCore::Game::Culture* civics = nullptr;
    std::array<const GameCore::Player::Culture*, 64> culture{};
    // The host supplies the current diplomatic state for each directed pair.
    std::function<Int(Int actor, Int target)> state{};
    std::map<Int, std::vector<StateAction>> valid_actions{};

    void Bind();
    [[nodiscard]] Int GetIndex(Id action) const;
    [[nodiscard]] Int GetDiplomaticActionCost(Id hash) const;
};

} // namespace Simulation::Diplomacy
