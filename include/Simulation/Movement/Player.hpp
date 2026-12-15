#pragma once

#include "GameCore/Player/Formations.hpp"
#include "Simulation/Movement/Unit.hpp"

#include <cstdint>
#include <vector>

namespace Simulation::Movement {

// One owner's live units and formations, addressed by resolved component IDs.
struct Player {
    std::uint32_t civilization_level = 0;
    Units units;
    GameCore::Player::Formations formations;
    std::vector<std::int32_t> embark_passes{};
    [[nodiscard]] bool HasEmbarkUnitPass(std::int32_t type) const;
    void AddEmbarkUnitPass(std::int32_t type);
    void RemoveEmbarkUnitPass(std::int32_t type);

    [[nodiscard]] const GameCore::Formation::Instance* GetFormation(Id unit) const;
    [[nodiscard]] std::int32_t GetFormationMovesRemaining(Id unit) const;
    [[nodiscard]] std::int32_t GetFormationMaxMoves(Id unit) const;
    void UpdateAttributes(Id formation, Reporter&);
    void SyncMovesRemaining(Id formation, Reporter&);
    bool ChangeUnitMovesRemaining(Id unit, std::int32_t delta_q8, Reporter&);
    void ChangeFormationMovesRemaining(Id formation, std::int32_t delta_q8, Reporter&);
    void SetHasMovedIntoZOC(Id formation, bool moved, Reporter&);
    void RestoreUnitMovement(Id unit, Reporter&);
    // The manager restores members first. The formation method only refreshes group state.
    void RestoreFormationMovement(Id formation, Reporter&);
    void RestoreMovement(Id formation, Reporter&);
    void FinishUnitMoves(Id unit, Reporter&);
    void FinishFormationMoves(Id formation, Reporter&);
};

} // namespace Simulation::Movement
