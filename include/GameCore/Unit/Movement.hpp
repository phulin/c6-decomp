#pragma once

#include <cstdint>
#include <optional>

class AutoVariableString;
namespace GameCore::Player { struct Diplomacy; }

namespace Simulation::Movement {

enum class Territory { none, friendly, neutral, enemy };

} // namespace Simulation::Movement

namespace GameCore::Unit {

// Resolved start-of-move inputs. All bonuses here are in whole points.
struct MovementModifiers {
    std::int32_t embarked_base = 0;
    std::int32_t embarked_bonus = 0;
    std::int32_t extra_moves = 0;
    std::int32_t diplomatic_bonus = 0;
    std::int32_t clear_terrain_bonus = 0;
    std::int32_t friendly_bonus = 0;
    std::int32_t enemy_bonus = 0;
    std::optional<std::int32_t> plot_cost;
    Simulation::Movement::Territory territory = Simulation::Movement::Territory::none;
    std::int32_t jump_range = 0;
    bool can_paradrop = false;

    const GameCore::Player::Diplomacy* diplomacy = nullptr;
    void ChangeExtraMoves(std::int32_t delta);
    void ChangeClearTerrainStartMovement(std::int32_t delta);
    void ChangeFriendlyTerritoryStartMovement(std::int32_t delta);
    void ChangeEnemyTerritoryStartMovement(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraMoves() const;
    [[nodiscard]] std::int32_t GetClearTerrainStartMovement() const;
    [[nodiscard]] std::int32_t GetFriendlyTerritoryStartMovement() const;
    [[nodiscard]] std::int32_t GetEnemyTerritoryStartMovement() const;

    void SetCanParadrop(bool);
    [[nodiscard]] bool CanParadrop() const;
    void SetJumpRange(std::int32_t);
    [[nodiscard]] std::int32_t GetJumpRange() const;

public:
    // XP2 declaration 0x2c2cac0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
