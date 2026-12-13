#pragma once

#include "c6/builder.hpp"
#include "c6/espionage.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/unit_operations.hpp"

namespace c6::culture_operations {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;
using unit_operations::Registry;
namespace ops = skip_turn;
using Plot = Map::Plot;

struct Park {
    Id founder, turn;
    std::array<Id, 4> plots; // Base, NW, NE, then the tile two rows north.
    Id feature = -1; // Last natural wonder, if any, for naming.
};

struct NationalParks {
    builder::World& world;
    std::vector<Park> parks{};
    std::map<Id, Id> modifier_q8{};
    Id owning_amenities = 2, nearby_cities = 4;
    std::function<void(Id, PlotCoord)> constructed{};

    [[nodiscard]] const Park* FindPark(PlotCoord) const;
    [[nodiscard]] bool IsNationalPark(PlotCoord) const;
    [[nodiscard]] bool IsValidParkTile(const Plot*, Id player) const;
    [[nodiscard]] bool HasPassableTile(Id base) const;
    [[nodiscard]] std::vector<Id> GetPossibleParks(Id player) const;
    [[nodiscard]] std::vector<Id> GetPossibleParkTiles(Id player) const;
    [[nodiscard]] const Plot* GetAssociatedBaseTile(const Plot&, Id player) const;
    void DesignatePark(Id player, PlotCoord base);
    void ChangeTourismNationalParksModifier(Id player, Id change);
    [[nodiscard]] Id GetTourismNationalParksModifier(Id player) const;
    [[nodiscard]] Id GetTourismFromPark(const Park&) const;
    [[nodiscard]] Id GetParkTourismForCity(const found_city::Record&) const;
    void RecordTourismFromParks(Id player);
    void ApplyNationalParkAmenityToNearbyCities(Id player, const Plot&, const found_city::Record&);
    void ComputeParkAmenitiesForPlayer(Id player);
};

void ChangeParkCharges(StartingUnit&, Id change, ops::Effects&);

struct DesignatePark final : ops::BaseHandler {
    NationalParks& parks;
    explicit DesignatePark(NationalParks&);
    static std::unique_ptr<DesignatePark> Create(NationalParks&);
    static bool Register(Registry&, NationalParks&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static ops::Request MakeRequest(const Registry&, Id x, Id y);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
};

struct VenueModifiers {
    std::map<Id, Id> districts{}, improvements{};
    Id national_park = 0, natural_wonder = 0;
};

// Unit-specific state, keyed by owner and full recycled unit ID in Tourism.
struct RockBand {
    Id level = 1, sales = 0;
    bool max_level = false, max_promotions = false;
    VenueModifiers levels{}, tourism{};
    Id peace = 0, loyalty = 0, range = 0, range_percent = 0, convert = 0;
    std::map<Id, Id> yields{};
    std::vector<Id> concerts{};
    UnitExperience* experience = nullptr;

    void Reset();
    void Initialize(UnitExperience&);
    [[nodiscard]] Id GetLevel() const;
    [[nodiscard]] bool IsMaxLevel() const;
    [[nodiscard]] bool IsMaxPromotions() const;
    [[nodiscard]] Id GetAlbumSales(Id owner, Id player_modifier) const;
    void ChangeAlbumSales(Id delta);
    void ChangeLevel(Id delta);
    void ChangeMaxLevel(bool);
    void ChangeMaxPromotions(bool);
    [[nodiscard]] bool IsTourismBombConvertCity() const;
    void AddConcertPlot(Id plot);
    [[nodiscard]] bool GetRockBandPlayedAtPlot(Id plot) const;
};

struct UnitDefinition {
    bool possible;
    Id tourism;
};

struct ConcertResult {
    Id base_probability, tourism_percent = 0, sales = 0;
    bool dies = false, extra_promotion = false, gains_level = false;
};

enum class Requirement { eligible, hidden, unnamed, territory, played, venue };

struct Tourism {
    NationalParks& parks;
    unit_lifetime::Manager& lifetime;
    // Borrow the active player's major roster including its live culture components.
    std::function<const civics::TourismWorld&(Id)> players;
    std::map<std::pair<Id, Hash>, RockBand> bands{};
    std::map<Hash, UnitDefinition> units{};
    std::map<Hash, Id> buildings{};
    std::map<Id, Id> sales_modifier{};
    std::vector<ConcertResult> results{}; // Collection order, highest threshold first.
    Id wonder_value = 0, max_level = 0, max_promotions = 0;
    std::function<bool(Id)> at_war_with_major{};
    std::function<bool(const StartingUnit&)> has_name{};
    std::function<void(StartingUnit&, PlotCoord, Id tourism, Id result)> performed{};

    NationalParks& SharedParks() const;
    [[nodiscard]] bool CanEverTourismBomb(const StartingUnit*) const;
    [[nodiscard]] bool CanTourismBomb(const Plot*, const StartingUnit*, Requirement&) const;
    [[nodiscard]] Id GetTourismBombValueBuilding(Id building) const;
    [[nodiscard]] Id GetTourismBombValueWonders() const;
    [[nodiscard]] Id GetTourismBombValue(const Plot*, const StartingUnit*) const;
    [[nodiscard]] Id CalculateLevel(const StartingUnit&, PlotCoord) const;
    [[nodiscard]] Id ComputeDieRollModifier(const StartingUnit&, PlotCoord) const;
    [[nodiscard]] static Id GetNumRollsForResult(Id low, Id high);
    [[nodiscard]] std::vector<Id> GetResultsArray(const StartingUnit&, PlotCoord) const;
    [[nodiscard]] Id GetProbabilityUnitDies(const StartingUnit&, PlotCoord) const;
    [[nodiscard]] Id GetConcertResult(const StartingUnit&) const;
    [[nodiscard]] static Id CalculateTourismBonusYield(Id tourism, Id percent);
    void LevelUpRockBand(StartingUnit&);
    void ResolveAdditionalTourismBombEffects(Id result, StartingUnit&, PlotCoord, Id tourism);
};

struct Preview {
    Id death_percent, tourism;
    Requirement result;
};

struct TourismBomb final : ops::BaseHandler {
    Tourism& rules;
    // Optional numeric preview for direct admission queries.
    Preview* preview = nullptr;
    explicit TourismBomb(Tourism&);
    static std::unique_ptr<TourismBomb> Create(Tourism&);
    static bool Register(Registry&, Tourism&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static ops::Request MakeRequest(const Registry&, PlotCoord);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
};

// Register before binding manager contexts. Missing operation definitions are skipped.
void RegisterAvailable(Registry&, Tourism&);

} // namespace c6::culture_operations
