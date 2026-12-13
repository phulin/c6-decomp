#pragma once

#include "c6/builder.hpp"
#include "c6/espionage.hpp"
#include "c6/game_components.hpp"
#include "c6/requirements.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/unit_operations.hpp"
#include "c6/visibility.hpp"

namespace c6::culture_operations {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;
using unit_operations::Registry;
namespace ops = skip_turn;
using Plot = Map::Plot;

[[nodiscard]] const visibility::Instance& GetLocalPlayerVisibility(
    const initialization::Initializer&, const visibility::Manager&);

// Shared observer and unit reports for the two culture operations.
bool ReportStart(ops::Manager&, StartingUnit&, const initialization::Initializer&,
                 const visibility::Manager*, Hash operation, Hash subtype);

struct Park {
    Id founder, turn;
    std::vector<Id> plots; // Base, NW, NE, then the tile two rows north.
    Id feature = -1; // Last natural wonder, if any, for naming.
    std::string name{};
    Park();
    [[nodiscard]] NotificationTarget GetID() const;

#if 0 // XP2 scaffold
// GameCore::Game::ParkData
public:
    // XP2 declaration 0x2a091d0
    ~Park();
    // XP2 declaration 0x2a0a450  stock constructor
    Park(GameCore::Game::ParkData &&);
    // XP2 declaration 0x2a0a5e0
    GameCore::Game::ParkData & operator=(GameCore::Game::ParkData &&);
    // XP2 declaration 0x2a0aac0  stock constructor
    Park(const GameCore::Game::ParkData &);
    // XP2 declaration 0x2a0ac30
    GameCore::Game::ParkData & operator=(const GameCore::Game::ParkData &);
    // XP2 declaration 0x2a04a80
    Park(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile);
    // XP2 declaration 0x2a816a0
    String::Basic GetName() const;
    // XP2 declaration 0x2a04ae0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

enum class ParkEvent : Hash {
    created = 0xbe698d56, visibility = 0xd5243371, removing = 0x83aca6da, removed = 0x6359a82c
};

struct ParkReport {
    ParkEvent event;
    PlotCoord location;
    NotificationTarget park;
    Id player = -1;
    visibility::State state = visibility::State::unknown;
    bool operator==(const ParkReport&) const = default;
};

struct PotentialPark {
    Id base, appeal;
};

struct NationalParks final : components::Component {
    builder::World& world;
    std::vector<Park> parks{};
    std::map<Id, Id> modifier_q8{};
    Id owning_amenities = 2, nearby_cities = 4;
    std::function<void(Id, PlotCoord)> constructed{};
    std::function<void(Id, PlotCoord)> removed{};
    std::function<void(ParkReport)> report{};
    // Localization is external. Exactly one argument identifies the name source.
    std::function<std::string(Id feature, const found_city::Record* city)> park_name{};

    requirements::Signal<Id, PlotCoord> park_constructed{}, park_removed{};
    initialization::Initializer* game = nullptr;

    explicit NationalParks(builder::World&);
    [[nodiscard]] static std::unique_ptr<NationalParks> CreateComponent(builder::World&);
    [[nodiscard]] static const NationalParks* Get(const components::Game&);
    [[nodiscard]] static NationalParks* Edit(components::Game&);
    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void DoTurn();
    static bool HigherAppeal(const PotentialPark&, const PotentialPark&);
    bool CloserCity(const Plot& base, WorkerCityID first, WorkerCityID second) const;

    [[nodiscard]] const Park* FindParkID(NotificationTarget) const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] const Park* GetAtIndex(Hash) const;
    [[nodiscard]] const Park* GetAtLocation(PlotCoord) const;
    [[nodiscard]] std::string GetNationalParkName(PlotCoord) const;
    bool RestoreVisibility(const Park*) const;
    bool RestoreVisualState(const Park*) const;
    void RemovePark(Id plot);
    void RemoveParks(const found_city::Record&);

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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::NationalParks
public:
    // XP2 declaration 0x2a04bf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a04de0
    // XP2 declaration 0x2a04e10
    virtual ~NationalParks();  // virtual slot 0
    // No separate body
    NationalParks(const GameCore::Game::NationalParks &);
    // No separate body
    GameCore::Game::NationalParks & operator=(const GameCore::Game::NationalParks &);
    // XP2 declaration 0x2a07090
    int GetTourismFromParkAt(int plotIndex) const;
    // XP2 declaration 0x2a07260
    void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> > & cities) const;
    // XP2 declaration 0x2a06ff0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x2a07040
    bool RestoreVisibility();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::DesignatePark
public:
    // XP2 declaration 0x2d9c9d0
    virtual ~DesignatePark();  // virtual slot 0
    // XP2 declaration 0x2d9c9f0
    virtual c6::culture_operations::DesignatePark::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d9ca00
    virtual const c6::culture_operations::DesignatePark::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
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

    RockBand();
    void Reset();
    void Initialize(UnitExperience&);
    [[nodiscard]] Id GetLevel() const;
    [[nodiscard]] bool IsMaxLevel() const;
    [[nodiscard]] bool IsMaxPromotions() const;
    [[nodiscard]] Id GetAlbumSales(Id owner, const initialization::StartingGrants&) const;
    void ChangeAlbumSales(Id delta);
    void ChangeLevel(Id delta);
    void ChangeMaxLevel(bool);
    void ChangeMaxPromotions(bool);
    [[nodiscard]] Id GetPostTourismBombForeignLoyalty() const;
    [[nodiscard]] Id GetModifiedTourismBombPlayerRange() const;
    [[nodiscard]] Id GetModifiedTourismBombValueAtRange() const;
    [[nodiscard]] Id GetModifiedTourismBombValueTargetPeace() const;
    [[nodiscard]] Id GetModifiedYieldPerTourismBomb(Id yield) const;
    [[nodiscard]] bool IsTourismBombConvertCity() const;
    [[nodiscard]] Id GetModifiedRockbandLevelDistrict(Id district) const;
    [[nodiscard]] Id GetModifiedRockbandLevelImprovement(Id improvement) const;
    [[nodiscard]] Id GetModifiedRockbandLevelNationaPark() const;
    [[nodiscard]] Id GetModifiedRockbandLevelNaturalWonder() const;
    [[nodiscard]] Id GetModifiedTourismBombValueDistrict(Id district) const;
    [[nodiscard]] Id GetModifiedTourismBombValueImprovement(Id improvement) const;
    [[nodiscard]] Id GetModifiedTourismBombValueNationalPark() const;
    [[nodiscard]] Id GetModifiedTourismBombValueNaturalWonder() const;
    void ChangeModifiedRockbandLevelDistrict(Id district, Id delta);
    void ChangeModifiedRockbandLevelImprovement(Id improvement, Id delta);
    void ChangeModifiedRockbandLevelNationalPark(Id delta);
    void ChangeModifiedRockbandLevelNaturalWonder(Id delta);
    void ChangeModifiedTourismBombValueDistrict(Id district, Id delta);
    void ChangeModifiedTourismBombValueImprovement(Id improvement, Id delta);
    void ChangeModifiedTourismBombValueNationalPark(Id delta);
    void ChangeModifiedTourismBombValueNaturalWonder(Id delta);
    void ChangeModifiedTourismBombValueTargetPeace(Id delta);
    void ChangeModifiedTourismBombPlayerRange(Id delta);
    void ChangeModifiedTourismBombValueAtRange(Id delta);
    void ChangePostTourismBombForeignLoyalty(Id delta);
    void ChangeModifiedYieldPerTourismBomb(Id yield, Id delta);
    void AddTourismBombCityConvertCity();
    void RemoveTourismBombCityConvertCity();
    void AddConcertPlot(Id plot);
    [[nodiscard]] bool GetRockBandPlayedAtPlot(Id plot) const;

#if 0 // XP2 scaffold
// GameCore::Unit::RockBand
public:
    // XP2 declaration 0x2c2d2e0
    GameCore::Unit::RockBand & operator=(const GameCore::Unit::RockBand &);
    // XP2 declaration 0x2c3d4b0
    ~RockBand();
    // XP2 declaration 0x2c3d510
    GameCore::Unit::RockBand & operator=(GameCore::Unit::RockBand &&);
    // No separate body
    void SetAlbumSales(int);
    // XP2 declaration 0x2c454e0
    AutoVariableString toString() const;
#endif // XP2 scaffold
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

struct ActivationPlot {
    Id index;
    explicit ActivationPlot(Id plot);
    bool operator==(const ActivationPlot&) const = default;

#if 0 // XP2 scaffold
// GameCore::Unit::Movement::PlotEntry
public:
    // No separate body
    ActivationPlot();
#endif // XP2 scaffold
};

struct Tourism {
    NationalParks& parks;
    unit_lifetime::Manager& lifetime;
    // Borrow the active player's major roster including its live culture components.
    std::function<const civics::TourismWorld&(Id)> players;
    std::map<std::pair<Id, Hash>, RockBand> bands{};
    std::map<Hash, UnitDefinition> units{};
    std::map<Hash, Id> buildings{};
    std::vector<ConcertResult> results{}; // Collection order, highest threshold first.
    Id wonder_value = 0, max_level = 0, max_promotions = 0;
    std::function<bool(Id)> at_war_with_major{};
    std::function<bool(const StartingUnit&)> has_name{};
    std::function<void(StartingUnit&, PlotCoord, Id tourism, Id result)> performed{};

    NationalParks& SharedParks() const;
    [[nodiscard]] const RockBand& GetRockBand(const StartingUnit&) const;
    RockBand& EditRockBand(const StartingUnit&);
    void VisitActivationPlot(const StartingUnit&, const visibility::Instance&, const Plot*,
                             std::vector<ActivationPlot>&) const;
    void GetActivationPlots(const StartingUnit&, std::vector<ActivationPlot>&, Id radius = -1) const;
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
    void ResolveAdditionalTourismBombEffects(Id result, StartingUnit&, PlotCoord, Id tourism,
                                             ops::Effects* reports = nullptr);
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

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::TourismBomb
public:
    // XP2 declaration 0x2dca9a0
    virtual ~TourismBomb();  // virtual slot 0
    // XP2 declaration 0x2dca9c0
    virtual c6::culture_operations::TourismBomb::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2dca9d0  stock game-access
    virtual const c6::culture_operations::TourismBomb::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

// Register before binding manager contexts. Missing operation definitions are skipped.
void RegisterAvailable(Registry&, Tourism&);

} // namespace c6::culture_operations
