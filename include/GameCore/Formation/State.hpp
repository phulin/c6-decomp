#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Pathfinder/PathCache.hpp"
#include "Simulation/Movement/Placement.hpp"

#include <cstdint>
#include <vector>

namespace GameCore::Player { struct ComponentID; }
namespace Simulation::Initialization { struct GrantPlayer; struct StartingGrants; }
namespace Simulation::Movement { struct Ignores; }

namespace GameCore::Player { class Formations; }

namespace GameCore::Formation {

struct Instance {
    Instance(Simulation::ArchiveSync* sync = nullptr);
    explicit Instance(std::vector<Simulation::Movement::Id> initial);
    Instance(const Instance&);
    Instance& operator=(const Instance&);
    ~Instance();

    std::vector<Simulation::Movement::Id> members;
    std::int32_t remaining_q8 = 0;
    bool has_moved = false;
    bool moved_into_zoc = false;
    std::int32_t domain = 0;
    bool embarked = false;
    bool can_embark = false;
    bool can_attack = false;
    bool ignores_zoc = false;
    bool includes_ranged = false;
    bool can_capture = false;

    GameCore::Pathfinder::ResultNodeArray cache{};
    bool evaluating = false;
    Simulation::Movement::Id id = UINT32_MAX;
    std::int32_t owner = 0;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();

    void Initialize(std::int32_t player);
    [[nodiscard]] Simulation::Movement::Id GetID() const;
    [[nodiscard]] std::int32_t GetOwner() const;
    [[nodiscard]] GameCore::Player::ComponentID GetComponentID() const;
    [[nodiscard]] FAutoArchive& GetAutoArchive();
    void PostAutoArchiveCreate(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] const std::vector<Simulation::Movement::Id>& GetUnits() const;
    [[nodiscard]] std::int32_t GetBarbarianTribeIndex(Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] bool CanEmbark() const;
    [[nodiscard]] bool IncludesUnitOfClass(Simulation::Initialization::StartingGrants&, std::int32_t) const;
    [[nodiscard]] bool IncludesRangedCombatUnits() const;
    [[nodiscard]] bool IncludesReligiousCombatUnits(Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] std::uint32_t GetUnits(const Simulation::Movement::Units&, std::vector<const Simulation::Movement::Unit*>& out) const;
    [[nodiscard]] std::int32_t GetReligionType(const Simulation::Movement::Units&) const;
    [[nodiscard]] std::int32_t GetDomain() const;
    [[nodiscard]] bool IgnoresZOC() const;
    [[nodiscard]] bool GetIgnoreCost(const Simulation::Movement::Units&) const;
    [[nodiscard]] bool GetIgnoreCliffs(const Simulation::Movement::Units&) const;
    [[nodiscard]] bool IncludesUnitOfDomain(const Simulation::Movement::Units&, std::int32_t domain) const;
    [[nodiscard]] bool HasMoved() const;
    [[nodiscard]] bool HasMovedIntoZOC() const;
    [[nodiscard]] bool IsEmbarked() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool CanCapture() const;
    [[nodiscard]] std::int32_t GetFormationsMoves(const Simulation::Movement::Units&,
        std::int32_t (Simulation::Movement::Unit::*query)(std::int32_t) const, std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetBaseMoves(const Simulation::Movement::Units&, std::int32_t requested_domain = -1) const;
    [[nodiscard]] std::int32_t GetMaxMoves(const Simulation::Movement::Units&) const;
    [[nodiscard]] std::int32_t GetMovesRemaining() const;
    [[nodiscard]] bool CanMove() const;
    [[nodiscard]] Simulation::Movement::Ignores GetIgnores(const Simulation::Movement::Units&, std::int32_t terrain,
        std::int32_t feature) const;
    [[nodiscard]] std::int32_t IsValidLocation(const Simulation::Movement::Units& owner_units, const Simulation::PlotCoord& location,
        std::uint32_t options, Simulation::PlotCoord* result, std::int32_t range, Simulation::Movement::PlacementFilter filter,
        const Simulation::Movement::UnitPlacement& validate) const;
    void SetHasMoved(Simulation::Movement::Units&, bool value);

private:
    friend class GameCore::Player::Formations;
    Simulation::Initialization::GrantPlayer* roster = nullptr;
    // Release the registered addresses before destroying the values above.
    FAutoArchiveClassContainer<Instance> m_syncArchive;
};

} // namespace GameCore::Formation
