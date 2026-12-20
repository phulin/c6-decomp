#pragma once

#include "GameCore/City/Turn.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "Simulation/FoundCity/Player.hpp"
#include "Simulation/FoundCity/Types.hpp"
#include "Simulation/Movement/Types.hpp"
#include "Simulation/PlotYield/PlotEffects.hpp"
#include "Simulation/UnitBuildingPrerequisite.hpp"

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string_view>
#include <vector>

namespace GameCore::Reporting::Notification { struct PromoteUnit; }
namespace Simulation::CityTransfer { struct World; }
namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::Rules::Appeal { struct Instance; }
namespace GameCore::Game { struct Religion; }
namespace GameCore::Definition { struct StartEra; }
namespace GameCore::Rules::Placement { struct ExpelOptions; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Unit::Operations { struct FoundCity; }
namespace GameCore::Player { struct Districts; }
namespace GameEffects { struct PlotYieldData; struct PlotYields; }
namespace Simulation { struct ArchiveSync; struct BuildingStats; struct WorkerInputs; struct DistrictWork; }
namespace Simulation::Identity { struct Context; }
namespace Simulation::FoundCity { struct Parameters; struct PlotYieldEffect; }

namespace GameCore::City {

// Per-game city stores, shared map queries, definitions and subscriber hooks.
// The initializer supplies the map, player lists, turn, configuration and RNG.
struct Placement {
    ~Placement();
    Simulation::Initialization::StartingGrants& grants;
    GameCore::Game::Religion& religions;
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Player> players{};
    std::vector<GameCore::Map::Plot::CityAttributes> plots{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Id> landmass_sizes{};
    // Zero is the reserved default. Attribute data stays on the plot.
    Simulation::FoundCity::Hash next_attribute = 1;
    std::vector<std::uint16_t> free_attributes{};
    Simulation::FoundCity::Hash yield_serial = 0;
    std::shared_ptr<GameEffects::PlotYields> plot_modifiers{};
    Simulation::ArchiveSync* city_sync = nullptr;
    GameEffects::PlotYields& PlotModifiers();
    GameCore::Map::Improvement::Yields* yield_rules = nullptr;
    Simulation::PlotYield::PlotEffects preview_effects{};
    GameCore::Map::Terrain::Builder* terrain_builder = nullptr;
    GameCore::Rules::Appeal::Instance* appeal = nullptr;
    std::function<void(const Simulation::FoundCity::PlotYieldEffect&)> yield_added{}, yield_destroyed{};
    std::function<void(Simulation::FoundCity::Id player, Simulation::FoundCity::Id plot, Simulation::FoundCity::Id delta)> visibility{};
    std::function<void(Simulation::PlotCoord, Simulation::FoundCity::Id previous)> owner_report{}; // 0xf4fe1b62
    std::function<void(Simulation::PlotCoord, std::optional<Simulation::WorkerCityID> current,
        std::optional<Simulation::WorkerCityID> prior)> owner_signal{}; // Game +0x1128
    std::function<void(Simulation::FoundCity::Hash event, Simulation::WorkerCityID, Simulation::PlotCoord)> plot_report{};
    std::function<void(Simulation::WorkerCityID, Simulation::FoundCity::Id state)> revealed_report{}; // 0x1d355e83
    std::function<void(Simulation::FoundCity::Id, Instance&, const GameCore::Map::IInstance::Plot&, std::optional<Simulation::WorkerCityID>)> annex_signal{};
    std::function<void(Simulation::PlotCoord, GameCore::Rules::Placement::ExpelOptions&)> expel{};
    std::function<void(Simulation::FoundCity::Hash, const GameCore::Unit::Instance&, Simulation::PlotCoord)> notify{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Feature> features{};
    std::set<Simulation::FoundCity::Id> founders{}, capturable_improvements{};
    std::set<Simulation::FoundCity::Hash> annex_with_gold{Simulation::Initialization::major}; // Civilization levels with permission.
    std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id> starting_tiles{};
    std::map<Simulation::FoundCity::Id, Simulation::FoundCity::Era> eras{}; // StartEra entries keyed by configured era index.
    Simulation::FoundCity::Id minimum_range = 3, center_district = -1, game_era = 0;
    std::vector<bool> capital_buildings{};
    std::vector<Simulation::UnitBuildingPrerequisite> unit_building_prerequisites{};
    Simulation::BuildingStats* stats = nullptr;
    bool unserializing = false;
    const Simulation::Identity::Context* identities = nullptr;
    Simulation::CityTransfer::World* transfers = nullptr; // Bound alongside identities by RefreshViews.
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID)> city_report{};
    std::function<Simulation::WorkerInputs(Instance&)> workers{};
    Simulation::PlotInfluenceParameters plot_influence{};
    Simulation::FoundCity::Id barbarian_camp = -1; // Resolved improvement index when no builder is bound.
    std::function<std::vector<Simulation::FoundCity::Id>(const Instance&)> buyable{};
    // Plot index in the last argument. -1 when no plot is involved.
    std::function<void(Simulation::FoundCity::Step, Instance*, GameCore::Unit::Instance*, Simulation::FoundCity::Id)> dispatch{};
    std::function<GameCore::Reporting::Notification::PromoteUnit*(Simulation::FoundCity::Id owner)> find_promotion{};
    // Report location identifies the prior city or district in the map.
    std::function<void(Simulation::FoundCity::Hash event, GameCore::Player::ComponentID, Simulation::PlotCoord)> removal_report{};

    // The host creates and initializes the owner's optional city build component.
    std::function<std::optional<Simulation::FoundCity::Hash>(Instance&, bool loading)> create_city_build_ai{};
    std::function<void(const Instance&)> check_no_city_references{};
    std::function<void(Simulation::FoundCity::Id, std::optional<Simulation::FoundCity::Hash>)> destroy_city_build_ai{};

    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalPopulation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherPopulation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalHousing() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherHousing() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingCapitalAmenities() const;
    [[nodiscard]] Simulation::FoundCity::Id GetStartingOtherAmenities() const;
    [[nodiscard]] Simulation::FoundCity::Id GetNumTiles() const;
    [[nodiscard]] const Instance* GetOriginalCapitalCity(Simulation::FoundCity::Id owner) const;
    [[nodiscard]] Instance* EditOriginalCapitalCity(Simulation::FoundCity::Id owner);
    [[nodiscard]] Simulation::FoundCity::Id GetGameAverageCitySize() const;
    [[nodiscard]] bool CanSetOriginalCapital(Simulation::FoundCity::Id owner) const;
    [[nodiscard]] std::optional<Simulation::WorkerCityID> FindCityWithinMinimumDistanceToCity(
        const GameCore::Map::IInstance::Plot&) const;
    void EnumerateCityMinimumDistancePlots(const Instance*, const GameCore::Map::IInstance::Visitor&) const;
    [[nodiscard]] bool IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] bool IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::PlotCoord) const;
    [[nodiscard]] bool IsValidLocation(const Instance&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] Simulation::FoundCity::Id GetNumStartingPlots(const Instance*) const;
    [[nodiscard]] bool IsCoastalLand(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id minimum) const;
    [[nodiscard]] bool IsValidForDomain(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id domain) const;
    void SetValidDomains(const GameCore::Map::IInstance::Plot&);
    void RestoreValidDomainData();
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetCityAttributes(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::FoundCity::Id index) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(Simulation::PlotCoord) const;
    GameCore::Map::Plot::CityAttributes& EditAttributes(const GameCore::Map::IInstance::Plot*);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::FoundCity::Id index);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y);
    GameCore::Map::Plot::CityAttributes& EditAttributes(Simulation::PlotCoord);
    [[nodiscard]] static Simulation::PlotCoord GetLocation(const Instance*);
    [[nodiscard]] static Simulation::PlotCoord GetLocation(const Simulation::DistrictWork*, const GameCore::Map::IInstance&);
    [[nodiscard]] static GameCore::Player::ComponentID GetComponentID(const Instance*);
    [[nodiscard]] static GameCore::Player::ComponentID GetComponentID(const Simulation::DistrictWork*, const GameCore::Map::Improvement::Yields&);
    [[nodiscard]] static std::string_view GetName(const Instance*);
    [[nodiscard]] std::string_view GetOwnerCivilizationAdjective(const Simulation::DistrictWork*) const;
    [[nodiscard]] Simulation::FoundCity::Id GetWorkerCount(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] bool IsBeingWorked(const GameCore::Map::IInstance::Plot&) const;
    GameCore::Map::Plot::CityAttributes& EditCityAttributes(const GameCore::Map::IInstance::Plot&);
    void ClearCityAttributes(const GameCore::Map::IInstance::Plot&);
    void SetOwner(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id player, Simulation::FoundCity::Hash city);
    void BindPlotYields(GameCore::Map::Improvement::Yields&);
    GameCore::Map::Improvement::Yields* YieldRules() const;
    [[nodiscard]] std::vector<Simulation::FoundCity::Id> BuyablePlots(const Instance&);
    [[nodiscard]] const GameEffects::PlotYieldData* GetPlotYields(Simulation::FoundCity::Hash id) const;
    void ReplacePlotYields(const GameCore::Map::IInstance::Plot&, const Instance&);
    Simulation::FoundCity::Hash AddPlotYields(const GameCore::Map::IInstance::Plot&, const Instance&, Simulation::FoundCity::Id improvement);
    void RemovePlotYields(Simulation::FoundCity::Hash id);
    void SetPurchasedByCity(Simulation::PlotCoord, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::PlotCoord, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);
    Simulation::FoundCity::Id AnnexFailure(const GameCore::Unit::Instance*, Simulation::PlotCoord) const;
    void AnnexPlot(Instance&, Simulation::PlotCoord);
    void AnnexPlot(Instance&, Simulation::FoundCity::Id index);
    [[nodiscard]] Simulation::WorkerInputs Workers(Instance&) const;
    [[nodiscard]] Simulation::BorderExpansion CultureBorders(Instance&);
    [[nodiscard]] bool HasDistrict(const Instance&) const;
    void ReportMinimumDistance(const Instance&, const GameCore::Map::IInstance::Plot&) const;
    void StartingBuildings(Instance&, Simulation::PlotCoord, Simulation::FoundCity::Id district);
    static void RecomputeAllCosts(GameCore::Player::Districts&);
    void AcquireRingPlot(Instance&, const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id& remaining);
    void AcquirePlots(Instance&, Simulation::FoundCity::Id count, bool include_ring);
    void OnPlayerGaveInfluenceToken(Instance*, Simulation::FoundCity::Id sender, Simulation::FoundCity::Id count);
    void DoFoundCity(Instance&);
    void Initialize(Instance&, const Simulation::FoundCity::Parameters&);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&);
    struct Parameters {
        Parameters();
        explicit Parameters(const Simulation::PlotCoord&);
        Simulation::PlotCoord m_kWhere;
    };
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, const Parameters* placement);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, const Parameters&, bool transfer);
    Instance* Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters&, Simulation::PlotCoord, bool transfer);
    bool Set(Instance&, Simulation::PlotCoord, bool transfer);
    bool Set(Instance&, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, bool transfer);
    void SetName(Instance&, const char*);
    void SetAsOriginalCapital(Instance&, bool);
    void SetAsCapital(Instance&, bool);
    void AddPalace(Instance&);
    void Remove(GameCore::Unit::Instance&);
    void RemoveUnit(Simulation::FoundCity::Id owner, Simulation::Movement::Id formation, Simulation::Movement::Id unit);
    void DestroyFormation(Simulation::FoundCity::Id owner, std::optional<Simulation::Movement::Id> formation);
    void DelayedDestroy(GameCore::Unit::Instance*);
    // Call only after releasing references to the unit and its formation.
    void Destroy(GameCore::Unit::Instance*);

private:
    friend struct GameCore::Unit::Operations::FoundCity;
    [[nodiscard]] const Simulation::FoundCity::Era* StartingEra() const;
    [[nodiscard]] const GameCore::Definition::StartEra* ConfiguredStartEra() const;
    [[nodiscard]] const Simulation::FoundCity::Feature* Removable(const GameCore::Map::Plot::CityAttributes&) const;
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* Near(const GameCore::Map::IInstance::Plot&, Simulation::FoundCity::Id dq, Simulation::FoundCity::Id dr) const;
    void Signal(Simulation::FoundCity::Step, Instance*, GameCore::Unit::Instance* = nullptr, Simulation::FoundCity::Id plot = -1);
    Simulation::FoundCity::Hash AddPlotYields(const GameCore::Map::IInstance::Plot&, const Instance*, Simulation::FoundCity::Id improvement);
    friend struct GameEffects::PlotYields;
    void ClearFeature(const GameCore::Map::IInstance::Plot&, Instance*, GameCore::Unit::Instance*);
    void PublishYield(const Simulation::FoundCity::PlotYieldEffect&);
};

} // namespace GameCore::City
