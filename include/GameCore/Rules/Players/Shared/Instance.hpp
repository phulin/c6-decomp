#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/Movement/Placement.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "Simulation/Movement/UnitDefinition.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::Formation { struct Instance; }
namespace GameCore::Player { struct Diplomacy; }
namespace GameCore::Player { struct ComponentID; }
namespace Simulation::Movement { struct PathQueries; struct PathSearch; struct PlacementDistrict; }

namespace Simulation::Movement {

struct ImprovementControl {
    std::optional<std::int32_t> center{}, adjacent{}; // 0x7d27db83, 0x8634aa0f
};

struct EmbarkGrant {
    std::int32_t index;
    bool all;
    std::optional<std::string> unit_type;
};

struct PlacementPlayer {
    const Player* player = nullptr; // null GetValidPlayer result
    bool valid = false;             // Manager::IsValid
    bool alive = false;
    std::int32_t team = -1;
    bool visibility = false;
    bool enforces_borders = false;
    std::vector<bool> blocked_entry{};
    std::array<std::int32_t, 64> open_borders_from{};
    std::function<bool(std::int32_t)> has_tech{}, has_civic{};

    const GameCore::Player::Diplomacy* diplomacy = nullptr;
    [[nodiscard]] bool enforces() const;
    [[nodiscard]] bool IsBlockedEntry(std::int32_t type) const;
};

using UnitIDs = std::span<const GameCore::Player::ComponentID>;

[[nodiscard]] bool AreSameFormationClass(const UnitDefinition*, const UnitDefinition*);
[[nodiscard]] std::int32_t TurnAround(std::int32_t direction);
[[nodiscard]] bool IsBetterDefenderThan(const Unit* candidate, const Unit* incumbent);

} // namespace Simulation::Movement

namespace GameCore::Rules::Players::Shared {

// Bound to one formation. Supply live locations, ordered occupancy by layer
// (including nulls), definition indices and current player state.
struct Instance {
    // XP2 declaration 0x26ae6b0
    Instance();
    Instance(const GameCore::Map::IInstance& map,
             const GameCore::Formation::Instance& formation,
             const Simulation::Movement::Units& units,
             int owner, int layer);

    // Only gameplay queries require the borrowed simulator inputs.
private:
    struct Bindings {
        const GameCore::Map::IInstance& map;
        const GameCore::Formation::Instance& formation;
        const Simulation::Movement::Units& units;
    };
    std::optional<Bindings> bindings;

public:
    const GameCore::Map::IInstance& map() const;
    const GameCore::Formation::Instance& formation() const;
    const Simulation::Movement::Units& units() const;
    std::int32_t owner = 0, layer = 0;
    std::map<std::int32_t, Simulation::Movement::UnitDefinition> definitions{};
    std::map<std::int32_t, Simulation::Movement::PlacementPlayer> players{};
    Simulation::Movement::Relations relations{};
    bool unlock_embarkation = false;
    std::vector<Simulation::Movement::EmbarkGrant> technologies{}, civics{};
    std::function<const Simulation::Movement::Plot&(Simulation::PlotCoord)> plot{};
    std::function<Simulation::PlotCoord(const Simulation::Movement::Unit&)> location{};
    std::function<bool(const Simulation::Movement::Unit&)> delayed_death{};
    std::function<Simulation::Movement::Occupants(Simulation::PlotCoord, std::int32_t)> occupants{};
    std::function<bool(std::int32_t, Simulation::PlotCoord)> visible{}, hidden_visible{};
    bool clans_active = false;
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t)> bribe_turns{};
    std::function<bool(std::int32_t)> clan_excludes{};
    std::function<const Simulation::Movement::Plot*(const Simulation::Movement::Unit&, Simulation::PlotCoord, std::int32_t, bool, Simulation::Movement::PlacementFilter)>
        find_alternate{};
    std::map<std::int32_t, Simulation::Movement::ImprovementControl> improvements{};
    std::function<bool(const Simulation::Movement::Unit&)> dead{}, zoc{};
    // Optional live lookup for the first member. Otherwise use the resolved layer.
    std::function<std::int32_t(std::int32_t, Simulation::Movement::Id, Simulation::PlotCoord)> unit_layer{};
    std::uint32_t plot_unit_limit = 1;

    [[nodiscard]] std::int32_t GetLocationLayer(Simulation::PlotCoord formation_location) const;
    [[nodiscard]] bool ExertsZOC(const Simulation::Movement::Unit&) const;
    void CheckImprovementZOC(bool& found, std::int32_t player, Simulation::PlotCoord center, Simulation::PlotCoord pos) const;
    [[nodiscard]] bool IsInEnemyZOC(std::int32_t player, std::int32_t domain, std::int32_t religion,
        GameCore::LayeredPlotCoord location, Simulation::PlotCoord final_destination, bool full) const;
    [[nodiscard]] bool IsInEnemyZOC(std::int32_t player, std::int32_t domain, std::int32_t religion,
        GameCore::LayeredPlotCoord location, const GameCore::Map::IInstance::Plot* final_destination, bool full) const;
    [[nodiscard]] bool IsSlowedByZOC(Simulation::PlotCoord formation_location, Simulation::PlotCoord to,
        std::optional<Simulation::PlotCoord> exception) const;
    [[nodiscard]] bool IsSlowedByZOC(Simulation::PlotCoord to, std::optional<Simulation::PlotCoord> exception,
        const Simulation::Movement::PathSearch&) const;
    [[nodiscard]] bool IsAtWarWith(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool HasOpenBordersFrom(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreOnSameTeam(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool CanEmbark(std::int32_t player, std::int32_t type) const;
    [[nodiscard]] bool CanEmbark(const Simulation::Movement::Unit&) const;
    [[nodiscard]] bool AreTheSameType(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool AreUnitsOfSameType(const Simulation::Movement::Unit&, const Simulation::Movement::Unit&, bool) const;
    [[nodiscard]] static bool CanShareLocation(const Simulation::Movement::Unit*, const Simulation::Movement::Unit*) noexcept;
    [[nodiscard]] static std::int32_t Validate(const Simulation::Movement::Unit*, bool) noexcept;
    [[nodiscard]] static std::int32_t ValidateRange(const Simulation::Movement::Unit*, std::int32_t, bool) noexcept;
    [[nodiscard]] bool AreRivalUnits(const Simulation::Movement::Unit&, const Simulation::Movement::Unit&) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(const Simulation::Movement::Unit&, Simulation::Movement::Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetFriendlyUnitsOfTypeCount(Simulation::Movement::Occupants, bool) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, Simulation::Movement::Occupants,
        std::vector<const Simulation::Movement::Unit*>& result) const;
    [[nodiscard]] std::uint32_t GetVisibleOpposingUnits(std::int32_t player, std::span<Simulation::Movement::Unit* const>,
        std::vector<Simulation::Movement::Unit*>& result) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(std::int32_t player, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasRivalUnit(const GameCore::Formation::Instance&, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const GameCore::Formation::Instance*, Simulation::Movement::Occupants) const;
    [[nodiscard]] bool HasEnemyUnit(std::int32_t player, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasRivalUnit(const GameCore::Formation::Instance&, Simulation::Movement::Occupants, bool* obstructs) const;
    [[nodiscard]] bool HasVisibleEnemyUnit(const GameCore::Formation::Instance*, Simulation::Movement::Occupants, bool* obstructs) const;

    [[nodiscard]] bool IsUnitVisible(std::int32_t player, const Simulation::Movement::Unit*, std::uint32_t flags) const;
    [[nodiscard]] const Simulation::Movement::Unit* GetBestDefender(Simulation::PlotCoord, std::int32_t defender_owner,
        std::int32_t attacker_owner, const Simulation::Movement::Unit* attacker, std::uint32_t flags) const;
    [[nodiscard]] const Simulation::Movement::PlacementDistrict* GetEnemyDistrict(Simulation::PlotCoord, std::int32_t player) const;
    bool IsEnemyAt(const Simulation::Movement::Unit& unit, int x, int y) const;
    bool IsEnemyAt(const Simulation::Movement::Unit& unit, const GameCore::Map::IInstance::Plot* plot) const;
    bool HasReligiousDefender(Simulation::Movement::UnitIDs list, int defender, int attacker, uint32_t options) const;
    bool HasRivalUnit(const GameCore::Formation::Instance& group, Simulation::Movement::UnitIDs list) const;
    bool HasRivalUnit(Simulation::Movement::UnitIDs first, Simulation::Movement::UnitIDs second) const;
    [[nodiscard]] bool IsEnemyAt(const Simulation::Movement::Unit&, Simulation::PlotCoord) const;
    [[nodiscard]] bool IsEnemyCity(Simulation::PlotCoord, std::int32_t player) const;

    [[nodiscard]] std::int32_t IsValidLocation(const Simulation::Movement::Unit&, Simulation::PlotCoord, std::uint32_t options,
        Simulation::PlotCoord* result = nullptr, std::int32_t range = INT32_MAX, Simulation::Movement::PlacementFilter = {}) const;
    [[nodiscard]] bool IsAdjacentToLand(Simulation::PlotCoord) const;
    [[nodiscard]] bool IsAdjacentToShallowWater(Simulation::PlotCoord) const;
    [[nodiscard]] bool CanEmbarkTo(Simulation::PlotCoord from, Simulation::PlotCoord to, bool allow_embarked) const;
    [[nodiscard]] bool CanDisembarkTo(Simulation::PlotCoord from, Simulation::PlotCoord to, bool allow_unembarked,
        bool allow_naval) const;

    [[nodiscard]] Simulation::Movement::UnitPlacement Validator() const;
    void BindPath(Simulation::Movement::PathQueries&) const;
    void BindPath(Simulation::Movement::PathSearch&) const;

private:
    [[nodiscard]] const Simulation::Movement::UnitDefinition* Definition(std::int32_t type) const;
    [[nodiscard]] bool ShoreAllowed(const Simulation::Movement::Plot& from, const Simulation::Movement::Plot& to, std::uint32_t options) const;

public:
    const char * GetAgendaName(const char * szAgendaModifierID);
};

} // namespace GameCore::Rules::Players::Shared
