#pragma once

#include "Data/TypedVariant.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

class AutoVariableString;
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::City { struct Instance; struct BuildQueue; struct Placement; }
namespace GameCore::Player { struct Instance; struct ComponentID; struct Districts; }
namespace GameCore::District { struct Combat; class Instance; }

namespace Simulation {
struct City;
struct TurnDistrict;
struct DistrictYields;
struct ZoningDefinition;
namespace PlotYield { struct DistrictState; }
namespace DistrictConstruction { struct Construction; struct World; }
}

namespace Simulation {

// Shares complete and pillaged flags with plot and city yield calculation.
struct DistrictWork {
    PlotYield::DistrictState& state;
    std::int32_t plot;
    std::int32_t cost = 0;
    TurnDistrict* combat = nullptr;
    std::int32_t military_domain = -1; // Pre-resolved fallback when no name is supplied.
    bool marked_for_delete = false;
    std::uint32_t id = UINT32_MAX, city_id = UINT32_MAX;
    std::optional<PlotCoord> location{}; // Legacy plot-only rows resolve through the map.
    DistrictYields* yields = nullptr;
    GameCore::District::Combat* defenses = nullptr;
    GameCore::District::Instance* native = nullptr; // Owned by the stable placement.

    ::Data::TypedVariantMap properties{};
    [[nodiscard]] const ::Data::TypedVariantMap& GetDynamicProperties() const;
    [[nodiscard]] ::Data::TypedVariantMap& EditDynamicProperties();

    void Initialize(std::size_t yield_count, std::size_t person_classes);
    void SetLocation(const GameCore::Map::IInstance&, std::int32_t x, std::int32_t y);
    void SetType(std::int32_t type);
    void SetCity(const GameCore::City::Instance&);
    void SetCityID(std::uint32_t);
    [[nodiscard]] std::uint32_t GetID() const;
    [[nodiscard]] std::uint32_t GetCityID() const;
    [[nodiscard]] std::int32_t GetX(const GameCore::Map::IInstance&) const;
    [[nodiscard]] std::int32_t GetY(const GameCore::Map::IInstance&) const;
    [[nodiscard]] std::int32_t GetOwner(const GameCore::Map::Improvement::Yields&) const;
    [[nodiscard]] GameCore::Player::ComponentID GetComponentID(const GameCore::Map::Improvement::Yields&) const;
    [[nodiscard]] const GameCore::City::Instance* GetCity(const DistrictConstruction::World&) const;
    [[nodiscard]] GameCore::City::Instance* EditCity(DistrictConstruction::World&);
    [[nodiscard]] bool IsCityCenter(const DistrictConstruction::World&) const;
    [[nodiscard]] const ZoningDefinition* GetDefinition(std::span<const ZoningDefinition>) const;
    [[nodiscard]] std::uint32_t GetTypeHash(std::span<const ZoningDefinition>) const;
    [[nodiscard]] GameCore::District::Combat* GetCombat();
    void SetComplete(bool complete, bool notify, DistrictConstruction::World* game);
    [[nodiscard]] std::int32_t GetExtraRegionalYield(std::int32_t yield) const;
    void MarkForDelete() noexcept;
    [[nodiscard]] bool IsMarkedForDelete() const noexcept;
    [[nodiscard]] std::int32_t GetMilitaryDomain(const ZoningDefinition* definition) const;
    [[nodiscard]] std::int32_t GetCost() const noexcept;
    void SetCost(std::int32_t amount) noexcept;
    [[nodiscard]] std::int32_t GetType() const noexcept;
    [[nodiscard]] PlotCoord GetLocation(const GameCore::Map::IInstance& map) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPlot(const GameCore::Map::IInstance& map) const;
    [[nodiscard]] std::int32_t GetLastTurnDamaged() const;
    [[nodiscard]] bool IsComplete() const noexcept;
    [[nodiscard]] bool IsSpecialty(const GameCore::Player::Districts& player) const;
    [[nodiscard]] bool IsPillaged() const noexcept;
    void SetPillaged(bool value) noexcept;
};

enum class DistrictEvent : std::uint32_t {
    placed = 0xc3183902, front = 0x2842ce14, progress = 0x4d2a6519, plot_progress = 0x6d7163b0,
    repair = 0x51330671, feature_removed = 0x878cd252, finished = 0x3182bc8e, revealed = 0x28d6ebbe
};

struct DistrictPlacement {
    bool allowed = true;
    bool without_feature_removal = true;
    bool without_harvest = true;
    bool improvement_valid = true;
};

}

namespace GameCore::City {

struct Districts {
    static constexpr std::int32_t default_repair_percent = 25;
    using Hash = std::uint32_t;
    using Id = std::int32_t;

    Instance* parent = nullptr;
    std::vector<Hash> ids{};
    Placement* world = nullptr;
    void DestroyAll();
    void SetExtraDistricts(Id);
    void InitializeLists() const;
    void Initialize(GameCore::City::Instance&, GameCore::City::Placement&);
    [[nodiscard]] const GameCore::City::Instance& GetCity() const;
    [[nodiscard]] GameCore::City::Instance& EditCity();
    [[nodiscard]] const GameCore::Player::Instance* GetPlayer() const;
    [[nodiscard]] GameCore::Player::Instance* EditPlayer();
    [[nodiscard]] const GameCore::Player::Districts& GetOwnerDistricts() const;
    [[nodiscard]] GameCore::Player::Districts& EditOwnerDistricts();
    [[nodiscard]] const std::vector<Hash>& GetList() const;
    [[nodiscard]] std::vector<Hash>::const_iterator Begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator End() const;
    [[nodiscard]] std::vector<Hash>::const_iterator begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator end() const;
    [[nodiscard]] const Simulation::DistrictWork* Find(Hash id) const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrictByID(Hash id) const;
    [[nodiscard]] Simulation::DistrictWork* EditDistrictByID(Hash id);
    [[nodiscard]] Simulation::DistrictWork* EditDistrict(Id type);
    void RemoveDistrict(Id type);
    void RemoveDistrict(Simulation::DistrictWork*);

    // The archived instance follows its queue's current production binding.
    // Isolated production views borrow a player roster and map directly.
    Districts(GameCore::Player::Districts&, GameCore::Map::Improvement::Yields&,
              std::vector<Simulation::DistrictWork*>, Id center = -1, Id repair = default_repair_percent);
    Districts(Districts&&) = default;
    [[nodiscard]] GameCore::Player::Districts& Roster() const;
    [[nodiscard]] GameCore::Map::Improvement::Yields& Yields() const;
private:
    static constexpr Districts* unbound = nullptr;
    GameCore::Player::Districts* roster = nullptr;
    GameCore::Map::Improvement::Yields* rules = nullptr;
public:
    Districts* const& production = unbound;
    std::vector<Simulation::DistrictWork*> districts; // Resolved city order. The map owns the records.
    std::int32_t center = -1, repair_percent = default_repair_percent;
    std::function<bool(std::int32_t direction)> river_crossing{};
    std::function<bool(std::int32_t plot, bool)> occupied_by_enemy{};
    std::function<bool(std::int32_t index, std::int32_t plot)> can_zone{};
    std::function<Simulation::DistrictPlacement(std::int32_t index, std::int32_t plot)> placement{};
    std::function<bool(std::int32_t index, std::int32_t plot)> set_district_type{};
    std::function<bool(std::int32_t feature)> has_feature_removal{};
    std::function<std::int32_t()> builder_cost{};
    std::function<void(std::int32_t index)> started{};
    std::function<void()> reallocate_citizens{};
    std::function<void(Simulation::DistrictWork&)> completed{}, repaired{};
    std::function<void(std::int32_t plot)> enable_canal{}, remove_fallout{}, update_appeal{};
    std::function<void(std::int32_t index, std::int32_t plot)> culture_bomb{}, starting_buildings{};
    std::int32_t move_capital_district = -1, majority_religion = -1;
    std::function<void()> move_capital{};
    std::function<std::int32_t(std::int32_t unit)> religious_strength{};
    std::function<void(std::int32_t unit)> create_unit{};
    std::function<void(std::int32_t index, std::int32_t plot)> remove_one_per_river{};
    bool visibility_disabled = false;
    std::function<std::int32_t(std::int32_t plot)> revealed{};
    std::function<void(Simulation::DistrictEvent, std::int32_t index, std::int32_t plot, std::int32_t value)> report{};

    std::function<std::int32_t(std::int32_t plot)> fallout_turns{};
    std::function<bool(std::int32_t plot)> flooded{}, blocked_location{};
    std::function<bool(std::int32_t district)> district_occupied{};
    std::function<bool()> population_allows_district{}, meets_population_threshold{};
    Simulation::DistrictConstruction::Construction* sites = nullptr; // Live placement replaces supplied placement queries.
    std::int32_t extra_districts = 0;
    std::function<bool(std::int32_t index)> has_build_location{}; // Optional external search result.
    std::function<std::int32_t()> production_yield_q8{}; // District production for cost warnings.
    using Match = std::function<bool(const Simulation::DistrictWork*)>;
    [[nodiscard]] Simulation::DistrictWork* EditNext(Match, std::uint32_t ordinal);
    [[nodiscard]] Simulation::DistrictWork* EditNext(std::int32_t type, Match, std::uint32_t ordinal);
    [[nodiscard]] bool IsComplete(const Simulation::DistrictWork*) const;
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrictByIndex(std::uint32_t index) const;
    [[nodiscard]] Simulation::DistrictWork* EditDistrictByIndex(std::uint32_t index);
    [[nodiscard]] Match GetMatchContaminated() const;
    [[nodiscard]] Match GetMatchOccupiedByEnemy() const;
    [[nodiscard]] const Simulation::DistrictWork* GetNext(std::int32_t type, std::uint32_t ordinal) const;
    [[nodiscard]] const Simulation::DistrictWork* GetNext(Match match, std::uint32_t ordinal) const;
    [[nodiscard]] Simulation::DistrictWork* EditNext(std::int32_t type, std::uint32_t ordinal);
    [[nodiscard]] Match GetMatchPillaged() const;
    [[nodiscard]] const Simulation::DistrictWork* GetNext(std::int32_t type, Match, std::uint32_t ordinal) const;
    void ChangeExtraDistricts(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraDistricts() const;
    [[nodiscard]] std::int32_t GetNumAllowedDistricts(const Simulation::City&, std::int32_t population_per) const;
    [[nodiscard]] std::int32_t GetNumDistricts(bool exclude_internal, bool complete,
        bool requires_population, bool specialty, bool intact) const;
    [[nodiscard]] std::int32_t GetNumDistrictsOfType(std::int32_t type, bool complete, bool replacements) const;
    [[nodiscard]] std::int32_t GetPrereqDistrictPlotID(std::int32_t district) const;
    [[nodiscard]] bool HasPrereqDistrict(std::int32_t district) const;
    [[nodiscard]] bool HasPrereqDistrictAt(std::int32_t district, std::int32_t plot) const;
    [[nodiscard]] bool HasPrereqDistrictAt(std::int32_t district, Simulation::PlotCoord location) const;
    [[nodiscard]] bool HasDistrictOfMilitaryDomain(std::int32_t domain) const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrictAt(Simulation::PlotCoord location) const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrictAt(std::int32_t plot) const;
    [[nodiscard]] Simulation::DistrictWork* EditDistrictAt(std::int32_t plot) const;
    [[nodiscard]] bool IsComplete(std::int32_t type, Simulation::PlotCoord location) const;
    [[nodiscard]] bool IsPillaged(std::int32_t type, Simulation::PlotCoord location) const;
    [[nodiscard]] bool IsPillaged(const Simulation::DistrictWork* district) const noexcept;
    [[nodiscard]] bool AreAllPillaged(std::int32_t index) const;
    [[nodiscard]] bool IsOccupiedByEnemy(std::int32_t index) const;
    [[nodiscard]] bool IsOccupiedByEnemy(const Simulation::DistrictWork* district) const;
    [[nodiscard]] bool IsContaminated(std::int32_t index) const;
    [[nodiscard]] bool IsContaminated(const Simulation::DistrictWork* district) const;
    [[nodiscard]] Simulation::DistrictWork* GetDistrict(std::int32_t type, bool replacements = false) const;
    [[nodiscard]] Simulation::DistrictWork* EditDistrictAt(Simulation::PlotCoord location) const;
    void SetPillaged(std::int32_t type, Simulation::PlotCoord location, bool value, std::int32_t actor,
        std::int32_t transfer, BuildQueue& queue);
    void SetPillaged(Simulation::DistrictWork* district, bool value, std::int32_t actor,
        std::int32_t transfer, BuildQueue& queue);

public:
    // XP2 declaration 0x2884c70
    explicit Districts(Districts* const&);
    // XP2 declaration 0x2884cb0
    ~Districts();
    // XP2 declaration 0x2885490
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x28b0180
    Districts& operator=(Districts&&);
};

} // namespace GameCore::City
