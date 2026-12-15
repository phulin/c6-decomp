#pragma once

#include "GameCore/Unit/Movement.hpp"
#include "Simulation/Movement/Types.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace Simulation::Initialization { struct GrantPlayer; }

namespace Simulation::Movement {

struct Unit {
    std::optional<Id> formation;
    std::int32_t remaining_q8 = 0;
    std::int32_t attacks_remaining = 1;
    std::int32_t base_attacks = 1;
    std::int32_t bonus_attacks = 0; // Resolved input for standalone movement snapshots.
    std::uint32_t activity = 0;
    std::int32_t move_after_attacking = 0;
    bool can_heal_after_action = false;
    bool eligible_to_heal = false;
    bool needs_attention = false;

    std::optional<std::int32_t> base_moves;
    std::int32_t domain = -1;
    bool embarked = false;
    bool can_embark = false;
    bool fight_while_embarked = false;
    GameCore::Unit::MovementModifiers modifiers{};

    bool escort_mobility = false;
    bool ignore_shores = false;
    bool ignore_rivers = false;
    std::vector<bool> invalid_terrain;
    std::vector<bool> ignore_terrain;
    std::vector<bool> ignore_feature;

    bool can_attack = false;
    bool ignores_zoc = false;
    std::optional<bool> can_capture;
    std::int32_t combat = 0;
    std::int32_t ranged_combat = 0;
    std::int32_t bombard_combat = 0;

    std::int32_t type = -1, owner = -1, original_owner = -1, layer = 0, tribe = -1;
    std::int32_t formation_class = -1, religion = -1, religious_strength = 0;
    bool hidden_visibility = false, bypass_combat = false;
    bool ignore_cliffs = false, enter_foreign = false;
    std::optional<std::int32_t> movement_plot{}; // Dynamic property 0xa281ca07
    bool ignore_terrain_cost = false;
    // Roster units borrow the owner's live embark modifier. Standalone units
    // use the resolved bonus in MovementModifiers.
    const Initialization::GrantPlayer* movement_owner = nullptr;
    // Resolve combat state by ID so copied views never retain a unit address.
    Id combat_unit_id = UINT32_MAX;
    bool immobile = false;

    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IsEmbarked() const;
    [[nodiscard]] const GameCore::Unit::MovementModifiers& GetMovementModifiers() const;
    void ResetMovementModifiers();
    void SetIgnoreTerrain(std::int32_t index, bool value);
    void SetIgnoreFeature(std::int32_t index, bool value);
    void RemoveInvalidTerrain(std::int32_t index);
    void SetIgnoreZOC(bool value);
    [[nodiscard]] bool IgnoresZOC() const;
    void SetCanMoveAfterAttacking(std::int32_t delta);
    void SetEnterForeignLands(bool);
    void SetEscortMobility(bool);
    void SetIgnoreRivers(bool);
    void SetIgnoreCliffs(bool);
    void SetIgnoreShores(bool);
    [[nodiscard]] bool IsEnterForeignLands() const;
    [[nodiscard]] bool CanIgnoreRivers() const;
    [[nodiscard]] bool CanIgnoreCliffs() const;
    [[nodiscard]] bool CanIgnoreShores() const;
    [[nodiscard]] bool HasEscortMobility() const;
    [[nodiscard]] bool GetIgnoreTerrainCost() const;
    [[nodiscard]] std::int32_t GetOriginalOwner() const;
    void SetOriginalOwner(std::int32_t);
    [[nodiscard]] std::vector<std::int32_t> GetInvalidTerrains() const;
    [[nodiscard]] bool GetInvalidTerrain(std::int32_t index) const;
    [[nodiscard]] bool IsCargo() const;
    [[nodiscard]] bool NeedsAttention() const noexcept;
    void SetNeedsAttention(bool value);
    [[nodiscard]] bool GetIgnoreTerrain(std::int32_t index) const;
    [[nodiscard]] bool GetIgnoreFeature(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBaseMoves(std::int32_t requested_domain = -1) const;
    [[nodiscard]] std::int32_t GetMaxMoves() const;
    [[nodiscard]] std::int32_t GetMovesRemaining() const;
    [[nodiscard]] std::int32_t GetMovementMovesRemaining() const;
    [[nodiscard]] bool CanMove() const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] std::int32_t GetMaxNumAttacks() const;
    [[nodiscard]] bool IsEligibleToHeal() const;
    [[nodiscard]] std::int32_t GetAttacksRemaining() const;
    [[nodiscard]] bool HasAttacked() const;
    [[nodiscard]] bool MovementDisabledThisTurn() const;
};

} // namespace Simulation::Movement
