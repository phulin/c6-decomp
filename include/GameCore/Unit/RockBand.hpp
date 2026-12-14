#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include <vector>

namespace Simulation::CultureOperations {

using Initialization::Hash;
using Initialization::Id;

using UnitOperations::Registry;
namespace ops = SkipTurn;
using Plot = GameCore::Map::IInstance::Plot;

[[nodiscard]] const GameCore::Map::Player::Visibility::Instance& GetLocalPlayerVisibility(
    const Initialization::Initializer&, const GameCore::Map::Player::Visibility::Manager&);

// Shared observer and unit reports for the two culture operations.
bool ReportStart(GameCore::Unit::Operations::Manager&, GameCore::Unit::Instance&, const Initialization::Initializer&,
                 const GameCore::Map::Player::Visibility::Manager*, Hash operation, Hash subtype);

}

namespace GameCore::Game {

struct ParkData {
    Simulation::CultureOperations::Id founder, turn;
    std::vector<Simulation::CultureOperations::Id> plots; // Base, NW, NE, then the tile two rows north.
    Simulation::CultureOperations::Id feature = -1; // Last natural wonder, if any, for naming.
    std::string name{};
    ParkData();
    // Linux XP2 RVA 0x2a0a450
    ParkData(ParkData&&) noexcept = default;
    // Linux XP2 RVA 0x2a0aac0
    ParkData(const ParkData&) = default;
    ParkData& operator=(const ParkData&) = default;
    ParkData& operator=(ParkData&&) noexcept = default;
    [[nodiscard]] GameCore::Player::ComponentID GetID() const;

public:
    // XP2 declaration 0x2a04a80
    static void Construct(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile);
    // XP2 declaration 0x2a04ae0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2a091d0
    void Destruct();
    // XP2 declaration 0x2a0a5e0
    GameCore::Game::ParkData & Assign(GameCore::Game::ParkData &&);
    // XP2 declaration 0x2a0ac30
    GameCore::Game::ParkData & Assign(const GameCore::Game::ParkData &);
    // XP2 declaration 0x2a816a0
    String::Basic GetName() const;
};

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

enum class ParkEvent : Hash {
    created = 0xbe698d56, visibility = 0xd5243371, removing = 0x83aca6da, removed = 0x6359a82c
};

struct ParkReport {
    ParkEvent event;
    PlotCoord location;
    GameCore::Player::ComponentID park;
    Id player = -1;
    Visibility::State state = Visibility::State::unknown;
    bool operator==(const ParkReport&) const = default;
};

struct PotentialPark {
    Id base, appeal;
};

}

namespace GameCore::Game {

struct NationalParks final : Simulation::Components::Component {
    GameCore::Map::Improvement::Builder& world;
    std::vector<ParkData> parks{};
    Simulation::CultureOperations::Id owning_amenities = 2, nearby_cities = 4;
    std::function<void(Simulation::CultureOperations::Id, Simulation::PlotCoord)> constructed{};
    std::function<void(Simulation::CultureOperations::Id, Simulation::PlotCoord)> removed{};
    std::function<void(Simulation::CultureOperations::ParkReport)> report{};
    // Localization is external. Exactly one argument identifies the name source.
    std::function<std::string(Simulation::CultureOperations::Id feature, const GameCore::City::Instance* city)> park_name{};

    Simulation::Requirements::Signal<Simulation::CultureOperations::Id, Simulation::PlotCoord> park_constructed{}, park_removed{};
    Simulation::Initialization::Initializer* game = nullptr;

    explicit NationalParks(GameCore::Map::Improvement::Builder&);
    [[nodiscard]] static std::unique_ptr<NationalParks> CreateComponent(GameCore::Map::Improvement::Builder&);
    [[nodiscard]] static const NationalParks* Get(const Simulation::Components::Game&);
    [[nodiscard]] static NationalParks* Edit(Simulation::Components::Game&);
    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void DoTurn() override;
    static bool HigherAppeal(const Simulation::CultureOperations::PotentialPark&, const Simulation::CultureOperations::PotentialPark&);
    bool CloserCity(const Simulation::CultureOperations::Plot& base, Simulation::WorkerCityID first, Simulation::WorkerCityID second) const;

    [[nodiscard]] const ParkData* FindParkID(GameCore::Player::ComponentID) const;
    [[nodiscard]] Simulation::CultureOperations::Hash GetCount() const;
    [[nodiscard]] const ParkData* GetAtIndex(Simulation::CultureOperations::Hash) const;
    [[nodiscard]] const ParkData* GetAtLocation(Simulation::PlotCoord) const;
    [[nodiscard]] std::string GetNationalParkName(Simulation::PlotCoord) const;
    bool RestoreVisibility(const ParkData*) const;
    bool RestoreVisualState(const ParkData*) const;
    void RemovePark(Simulation::CultureOperations::Id plot);
    void RemoveParks(const GameCore::City::Instance&);

    [[nodiscard]] const ParkData* FindPark(Simulation::PlotCoord) const;
    [[nodiscard]] bool IsNationalPark(Simulation::PlotCoord) const;
    [[nodiscard]] bool IsValidParkTile(const Simulation::CultureOperations::Plot*, Simulation::CultureOperations::Id player) const;
    [[nodiscard]] bool HasPassableTile(Simulation::CultureOperations::Id base) const;
    [[nodiscard]] std::vector<Simulation::CultureOperations::Id> GetPossibleParks(Simulation::CultureOperations::Id player) const;
    [[nodiscard]] std::vector<Simulation::CultureOperations::Id> GetPossibleParkTiles(Simulation::CultureOperations::Id player) const;
    [[nodiscard]] const Simulation::CultureOperations::Plot* GetAssociatedBaseTile(const Simulation::CultureOperations::Plot&, Simulation::CultureOperations::Id player) const;
    void DesignatePark(Simulation::CultureOperations::Id player, Simulation::PlotCoord base);
    void ChangeTourismNationalParksModifier(Simulation::CultureOperations::Id player, Simulation::CultureOperations::Id change);
    [[nodiscard]] Simulation::CultureOperations::Id GetTourismNationalParksModifier(Simulation::CultureOperations::Id player) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetTourismFromPark(const ParkData&) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetTourismFromParkAt(Simulation::CultureOperations::Id plot) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetParkTourismForCity(const GameCore::City::Instance&) const;
    void RecordTourismFromParks(Simulation::CultureOperations::Id player);
    void ApplyNationalParkAmenityToNearbyCities(Simulation::CultureOperations::Id player, const Simulation::CultureOperations::Plot&, const GameCore::City::Instance&);
    void ComputeParkAmenitiesForPlayer(Simulation::CultureOperations::Id player);

public:
    // XP2 declaration 0x2a04bf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a04de0
    // XP2 declaration 0x2a04e10
    void Destruct();
    // XP2 declaration 0x2a06ff0
    bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a07040
    bool RestoreVisibility();
    // XP2 declaration 0x2a07260
    // DWARF: void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> > & cities) const;
    void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, std::vector<GameCore::City::Instance *> & cities) const;
};

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

void ChangeParkCharges(GameCore::Unit::Instance&, Id change, ops::Effects&);

}

namespace GameCore::Unit::Operations {

struct DesignatePark final : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    GameCore::Game::NationalParks& parks;
    explicit DesignatePark(GameCore::Game::NationalParks&);
    static std::unique_ptr<DesignatePark> Create(GameCore::Game::NationalParks&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Game::NationalParks&);
    static Simulation::CultureOperations::Hash GetOperationHash();
    static Simulation::CultureOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::CultureOperations::Id x, Simulation::CultureOperations::Id y);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~DesignatePark() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::CultureOperations {

struct VenueModifiers {
    std::map<Id, Id> districts{}, improvements{};
    Id national_park = 0, natural_wonder = 0;
};

}

namespace GameCore::Unit {

// Unit-specific state, keyed by owner and full recycled unit ID in Tourism.
struct RockBand {
    Simulation::CultureOperations::Id level = 1, sales = 0;
    bool max_level = false, max_promotions = false;
    Simulation::CultureOperations::VenueModifiers levels{}, tourism{};
    Simulation::CultureOperations::Id peace = 0, loyalty = 0, range = 0, range_percent = 0, convert = 0;
    std::map<Simulation::CultureOperations::Id, Simulation::CultureOperations::Id> yields{};
    std::vector<Simulation::CultureOperations::Id> concerts{};
    Experience* experience = nullptr;

    RockBand();
    void Reset();
    void Initialize(Experience&);
    [[nodiscard]] Simulation::CultureOperations::Id GetLevel() const;
    [[nodiscard]] bool IsMaxLevel() const;
    [[nodiscard]] bool IsMaxPromotions() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetAlbumSales(Simulation::CultureOperations::Id owner, const Simulation::Initialization::StartingGrants&) const;
    void ChangeAlbumSales(Simulation::CultureOperations::Id delta);
    void ChangeLevel(Simulation::CultureOperations::Id delta);
    void ChangeMaxLevel(bool);
    void ChangeMaxPromotions(bool);
    [[nodiscard]] Simulation::CultureOperations::Id GetPostTourismBombForeignLoyalty() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombPlayerRange() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueAtRange() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueTargetPeace() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedYieldPerTourismBomb(Simulation::CultureOperations::Id yield) const;
    [[nodiscard]] bool IsTourismBombConvertCity() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedRockbandLevelDistrict(Simulation::CultureOperations::Id district) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedRockbandLevelImprovement(Simulation::CultureOperations::Id improvement) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedRockbandLevelNationaPark() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedRockbandLevelNaturalWonder() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueDistrict(Simulation::CultureOperations::Id district) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueImprovement(Simulation::CultureOperations::Id improvement) const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueNationalPark() const;
    [[nodiscard]] Simulation::CultureOperations::Id GetModifiedTourismBombValueNaturalWonder() const;
    void ChangeModifiedRockbandLevelDistrict(Simulation::CultureOperations::Id district, Simulation::CultureOperations::Id delta);
    void ChangeModifiedRockbandLevelImprovement(Simulation::CultureOperations::Id improvement, Simulation::CultureOperations::Id delta);
    void ChangeModifiedRockbandLevelNationalPark(Simulation::CultureOperations::Id delta);
    void ChangeModifiedRockbandLevelNaturalWonder(Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueDistrict(Simulation::CultureOperations::Id district, Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueImprovement(Simulation::CultureOperations::Id improvement, Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueNationalPark(Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueNaturalWonder(Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueTargetPeace(Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombPlayerRange(Simulation::CultureOperations::Id delta);
    void ChangeModifiedTourismBombValueAtRange(Simulation::CultureOperations::Id delta);
    void ChangePostTourismBombForeignLoyalty(Simulation::CultureOperations::Id delta);
    void ChangeModifiedYieldPerTourismBomb(Simulation::CultureOperations::Id yield, Simulation::CultureOperations::Id delta);
    void AddTourismBombCityConvertCity();
    void RemoveTourismBombCityConvertCity();
    void AddConcertPlot(Simulation::CultureOperations::Id plot);
    [[nodiscard]] bool GetRockBandPlayedAtPlot(Simulation::CultureOperations::Id plot) const;

public:
    // XP2 declaration 0x2c2d2e0
    GameCore::Unit::RockBand & Assign(const GameCore::Unit::RockBand &);
    // XP2 declaration 0x2c3d4b0
    void Destruct();
    // XP2 declaration 0x2c3d510
    GameCore::Unit::RockBand & Assign(GameCore::Unit::RockBand &&);
    // XP2 declaration 0x2c454e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::CultureOperations {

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

};

struct Tourism {
    GameCore::Game::NationalParks& parks;
    GameCore::Unit::Manager& lifetime;
    // Borrow the active player's major roster including its live culture components.
    std::function<const Simulation::Civics::TourismWorld&(Id)> players;
    std::map<std::pair<Id, Hash>, GameCore::Unit::RockBand> bands{};
    std::map<Hash, UnitDefinition> units{};
    std::map<Hash, Id> buildings{};
    std::vector<ConcertResult> results{}; // Collection order, highest threshold first.
    Id wonder_value = 0, max_level = 0, max_promotions = 0;
    std::function<bool(Id)> at_war_with_major{};
    std::function<bool(const GameCore::Unit::Instance&)> has_name{};
    std::function<void(GameCore::Unit::Instance&, PlotCoord, Id tourism, Id result)> performed{};

    GameCore::Game::NationalParks& SharedParks() const;
    [[nodiscard]] const GameCore::Unit::RockBand& GetRockBand(const GameCore::Unit::Instance&) const;
    GameCore::Unit::RockBand& EditRockBand(const GameCore::Unit::Instance&);
    void VisitActivationPlot(const GameCore::Unit::Instance&, const GameCore::Map::Player::Visibility::Instance&, const Plot*,
                             std::vector<ActivationPlot>&) const;
    void GetActivationPlots(const GameCore::Unit::Instance&, std::vector<ActivationPlot>&, Id radius = -1) const;
    [[nodiscard]] bool CanEverTourismBomb(const GameCore::Unit::Instance*) const;
    [[nodiscard]] bool CanTourismBomb(const Plot*, const GameCore::Unit::Instance*, Requirement&) const;
    [[nodiscard]] Id GetTourismBombValueBuilding(Id building) const;
    [[nodiscard]] Id GetTourismBombValueWonders() const;
    [[nodiscard]] Id GetTourismBombValue(const Plot*, const GameCore::Unit::Instance*) const;
    [[nodiscard]] Id CalculateLevel(const GameCore::Unit::Instance&, PlotCoord) const;
    [[nodiscard]] Id ComputeDieRollModifier(const GameCore::Unit::Instance&, PlotCoord) const;
    [[nodiscard]] static Id GetNumRollsForResult(Id low, Id high);
    [[nodiscard]] std::vector<Id> GetResultsArray(const GameCore::Unit::Instance&, PlotCoord) const;
    [[nodiscard]] Id GetProbabilityUnitDies(const GameCore::Unit::Instance&, PlotCoord) const;
    [[nodiscard]] Id GetConcertResult(const GameCore::Unit::Instance&) const;
    [[nodiscard]] static Id CalculateTourismBonusYield(Id tourism, Id percent);
    void LevelUpRockBand(GameCore::Unit::Instance&);
    void ResolveAdditionalTourismBombEffects(Id result, GameCore::Unit::Instance&, PlotCoord, Id tourism,
                                             ops::Effects* reports = nullptr);
};

struct Preview {
    Id death_percent, tourism;
    Requirement result;
};

}

namespace GameCore::Unit::Operations::XP2 {

struct TourismBomb final : GameCore::Unit::Operations::BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    Simulation::CultureOperations::Tourism& rules;
    // Optional numeric preview for direct admission queries.
    Simulation::CultureOperations::Preview* preview = nullptr;
    explicit TourismBomb(Simulation::CultureOperations::Tourism&);
    static std::unique_ptr<TourismBomb> Create(Simulation::CultureOperations::Tourism&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::CultureOperations::Tourism&);
    static Simulation::CultureOperations::Hash GetOperationHash();
    static Simulation::CultureOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~TourismBomb() override;
};

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::CultureOperations {

// Register before binding manager contexts. Missing operation definitions are skipped.
void RegisterAvailable(Registry&, Tourism&);

} // namespace Simulation::CultureOperations
