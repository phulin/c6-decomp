#pragma once

#include "GameCore/Definition/IProperties.hpp"

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Types/Vector.hpp"

#include "GameCore/Map/Improvement/Housing.hpp"
#include "XP2/Types.hpp"

#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Resources.hpp"

#include <set>
#include <variant>

namespace Simulation { struct BuildingProduction; }
namespace GameCore::City { struct Placement; struct Instance; }
namespace Simulation::Builder { struct ImprovementOperation; }
namespace Simulation::Builder { struct CultureBomb; }
namespace Simulation::UnitOperations { struct BuildParameters; }
namespace GameCore::Game::Fallout { struct Manager; }
namespace GameCore::Game::Economic { struct Manager; }
namespace Simulation::UnitPillage { struct World; }
namespace Simulation::CleanupOrders { struct World; }
namespace GameCore::Map::Player::Visibility { struct Instance; }
namespace Simulation::Requirements { struct RelationQueries; }

namespace Simulation::Builder {

using Initialization::Hash;
using Initialization::Id;

using Plot = GameCore::Map::IInstance::Plot;

struct BuildUnit {
    Id unit;
    bool consumes_charge = true;
};

struct Prerequisite {
    Id type;
    Id tech = -1, civic = -1;
};

struct Resource {
    Id type;
    bool must_remove_feature = false;
};

enum class Domain { land, sea, any };
enum class Mode { ordinary, industry, corporation };

}

namespace GameCore::Definition {

// Resolved rows in definition order. Indices are shared with plot_yield and StartingGrants.
struct Improvement_XP2 : IProperties {
    Simulation::Builder::Id tech = -1, civic = -1, trait = -1, fortification = 0;
    Simulation::Builder::Domain domain = Simulation::Builder::Domain::land;
    Simulation::Builder::Mode mode = Simulation::Builder::Mode::ordinary;
    bool buildable = true, adjacent_plot = false, same_adjacent = true;
    bool outside = false, only_open_borders = false, frontier = false, in_line = false;
    bool river = false, coast = false, no_specialty = false, adjacent_land = false;
    bool one_per_city = false, enforce_terrain = false;
    std::optional<Simulation::Builder::Id> minimum_appeal{};
    std::vector<Simulation::Builder::BuildUnit> units{};
    std::vector<Simulation::Builder::Resource> resources{};
    std::vector<Simulation::Builder::Prerequisite> terrains{}, features{};
    std::vector<Simulation::Builder::Id> adjacent_terrains{}, invalid_adjacent_features{};
    Simulation::Builder::Id terrain_amount = 0;
    std::vector<Simulation::Builder::Id> adjacent_resource_rows{}; // Row indices, not ResourceType references.
    bool sea_resource = false, bonus_or_luxury = false, luxury = false;
    // Resolved values of properties 0x7d27db83, 0x8634aa0f and 0x1f3a39fa.
    Simulation::Builder::Id damage = 0, adjacent_damage = 0, track_visibility = 0;
    bool camp = false, remove_on_entry = false;
    Simulation::Builder::Id dispersal_gold = 0;
    Simulation::Builder::Hash on_remove = 0;
    bool removable = false, allow_impassable_movement = false;
    Simulation::ImprovementHousingRule housing{};
    Simulation::Builder::Id defense_modifier = 0, air_slots = 0;
    Simulation::Builder::Hash improvement_type_hash = 0;
    bool disaster_resistant = false, prevents_drought = false;

    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] bool IsDisasterResistant() const;
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const;
    [[nodiscard]] bool IsPreventsDrought() const;

    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsBuildOnAdjacentPlot() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool IsBarbarianCamp() const;
    [[nodiscard]] bool IsRemoveOnEntry() const;
    [[nodiscard]] Simulation::Builder::Id GetDispersalGold() const;
    [[nodiscard]] Simulation::Builder::Hash GetImprovementOnRemoveHash() const;

public:
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223d5a0
    Improvement_XP2();
    Improvement_XP2(const Improvement_XP2&) = default;
    Improvement_XP2& operator=(const Improvement_XP2&) = default;
    Improvement_XP2(Improvement_XP2&&) = default;
    Improvement_XP2& operator=(Improvement_XP2&&) = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAllowImpassableMovement(bool value);
    void SetIsBuildOnAdjacentPlot(bool value);
    void SetIsDisasterResistant(bool value);
    void SetIsPreventsDrought(bool value);
    // XP2 declaration 0x227d9d0
    // XP2 declaration 0x227da00
    ~Improvement_XP2() override;
    void SetCollectionIndex(std::uint32_t value);
    std::string m_ImprovementType{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    std::int32_t database_row_id{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace GameCore {

struct ImprovementInitializationParameters {
    Simulation::Builder::Id type, owner, direction;
    bool flag;
    explicit ImprovementInitializationParameters(Simulation::Builder::Id type);
    ImprovementInitializationParameters(Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag);

public:
    // XP2 declaration 0x28bcf70
    static void Construct();
};

} // namespace GameCore

namespace Simulation::Builder {

struct Tile {
    Id area = -1;
    std::uint16_t resource_count = 0;
    [[nodiscard]] Id GetResourceCount() const;
    void SetResourceCount(Id);
    void ChangeResourceCount(Id);
    bool fallout = false, national_park = false, flooded = false;
    bool mountain = false, canyon = false, coastal_land = false;
};

struct Area {
    std::vector<Id> counts{};
    void ChangeImprovementCount(Id type, Id delta);
};

}

namespace GameCore::Player {

struct Improvements {
    using PlotList = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoArchiveClassContainer<Improvements> m_syncArchive;
    FAutoVariable<PlotList, Improvements> m_aiImprovements{"m_aiImprovements", m_syncArchive};
    FAutoVariable<unsigned int, Improvements> m_uiImprovementArraySize{"m_uiImprovementArraySize", m_syncArchive};
    ParentPtr<Instance> m_pPlayer;

    Improvements(const Instance* = nullptr, Simulation::ArchiveSync* sync = nullptr);
    ~Improvements();
    const PlotList& Plots() const;
    PlotList& EditPlots();
    unsigned int ArraySize() const;
    unsigned int& EditArraySize();

    std::set<Simulation::Builder::Id> allowed{}, open_borders_from{}, trainable{};
    std::map<Simulation::Builder::Hash, std::set<Simulation::Builder::Id>> city_allowed{};
    std::map<Simulation::Builder::Hash, std::set<std::pair<Simulation::Builder::Id, Simulation::Builder::Id>>> city_terrains{}; // Improvement, terrain
    bool economic_mode = false;
    Resources* stock = nullptr;
    Simulation::ResourceEffects effects{};

    void Initialize(Instance*);
    void Reset();
    [[nodiscard]] const Instance& GetPlayer() const;
    void Uninitialize();
    [[nodiscard]] Simulation::Builder::Hash GetImprovementPlotListSize() const;
    [[nodiscard]] bool OwnsImprovementAtPlot(Simulation::Builder::Id index) const;
    void GetImprovementPlots(Simulation::Builder::Id* plots, Simulation::Builder::Hash capacity) const;
    void AddImprovement(Simulation::Builder::Id index);
    void RemoveImprovement(Simulation::Builder::Id index);
};

} // namespace GameCore::Player

namespace Simulation::Builder {

struct Boost {
    Id kind, improvement, count;
    Id resource = -1;
    bool requires_resource = false;
    Id technology = -1, civic = -1;
};

// Values sent to the preview description and rejection entries before localization.
struct Description {
    std::vector<PlotYield::Change> yields{};
    bool last_yield_from_appeal = false;
    std::variant<std::monostate, Id, float> housing{};
    std::optional<Id> defense{}, fortification{}, air_slots{};
    Id missing_tech = -1, missing_civic = -1;
};

enum class BusinessFailure {
    none, industry_present, corporation_present, not_luxury, insufficient_resources,
    rival_corporation, missing_industry
};

struct BusinessRules {
    GameCore::Game::Economic::Manager& manager;
    Id currency, economics; // Resolved technology indices
    Id industry_required, corporation_required;
};

struct Preview : Description {
    std::vector<Id> candidates{};
    Id best = -1;
    std::optional<Id> extraction{};
    Id resource = -1;
    std::optional<std::string> resource_effect{};
    bool drought = false, used_action = false, will_retire = false;
    bool city_has_business = false, needs_industry = false;
    BusinessFailure business = BusinessFailure::none;
    Id required = 0, controlled = 0;
};

}

namespace GameCore::Map::Improvement {

struct Builder {
    GameCore::City::Placement& game;
    Yields& yields;
    std::vector<GameCore::Definition::Improvement_XP2> definitions{};
    std::vector<Simulation::Builder::Tile> tiles;
    std::map<Simulation::Builder::Id, Simulation::Builder::Area> areas{};
    std::map<Simulation::Builder::Id, GameCore::Player::Improvements> players{};
    std::set<Simulation::Builder::Id> specialty_districts{}, harvestable{};
    std::map<Simulation::Builder::Id, std::vector<Simulation::Builder::Id>> drought_improvements{};
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption{};
    std::vector<Simulation::Builder::Boost> boosts{};
    // The host resolves external manager queries and signal subscribers in the same world.
    // A bound manager takes precedence over the supplied tile snapshot.
    const GameCore::Game::Fallout::Manager* fallout = nullptr;
    [[nodiscard]] bool HasFallout(Simulation::Builder::Id plot) const;
    [[nodiscard]] bool CanWorkFallout(Simulation::Builder::Id player, Simulation::Builder::Id plot) const;
    const Simulation::CleanupOrders::World* cleanup = nullptr;
    std::map<std::pair<Simulation::Builder::Mode, Simulation::Builder::Id>, std::string> resource_effects{}; // Mode and raw resource to localization key
    std::optional<Simulation::Builder::BusinessRules> economy{};
    std::function<bool(Simulation::Builder::Id, Simulation::Builder::Id, const Simulation::Builder::Plot&, Simulation::Builder::Mode)> economic_allowed{}; // Fallback without live rules
    std::function<bool(const GameCore::Unit::Instance&)> used_great_person_charges{};
    std::function<void(Simulation::Builder::Id, Simulation::Builder::Id, Simulation::Builder::Id)> visibility{}; // Player, index, delta
    std::function<void(const Simulation::Builder::Plot&, Simulation::Builder::Id, Simulation::Builder::Id, bool)> destroyed{};
    std::function<void(const Simulation::Builder::Plot&, const GameCore::ImprovementInitializationParameters&)> constructed{};
    std::function<void(Simulation::Builder::Hash, Simulation::PlotCoord, Simulation::Builder::Id)> plot_report{};
    std::function<void(Simulation::Builder::Hash, Simulation::WorkerCityID)> city_report{};
    std::function<void()> calculate_monopolies{};
    std::function<void(Simulation::Builder::Id, const Simulation::Builder::Boost&)> trigger_boost{};
    std::function<void(Simulation::PlotCoord, bool)> culture_bomb{};

    Builder(GameCore::City::Placement&, Yields&);
    [[nodiscard]] Simulation::Builder::Id GetBarbarianCampImprovement() const;
    [[nodiscard]] Simulation::Builder::Id GetImprovementReference(Simulation::Builder::Id key) const;
    [[nodiscard]] bool IsDroughtRelatedImprovement(Simulation::Builder::Id event, Simulation::Builder::Id type) const;
    [[nodiscard]] bool CanHaveIndustry(Simulation::Builder::Id player, Simulation::Builder::Id resource, Simulation::Builder::Preview*) const;
    [[nodiscard]] bool CanHaveCorporation(Simulation::Builder::Id player, Simulation::Builder::Id resource, Simulation::Builder::Preview*) const;
    [[nodiscard]] bool CanCreateIndustryAt(Simulation::Builder::Id player, Simulation::Builder::Id type, const Simulation::Builder::Plot*, Simulation::Builder::Preview*) const;
    [[nodiscard]] bool CanFoundCorporationAt(Simulation::Builder::Id player, Simulation::Builder::Id type, const Simulation::Builder::Plot*, Simulation::Builder::Preview*) const;
    [[nodiscard]] bool CanEverHave(Simulation::Builder::Id type, Simulation::Builder::Id player) const;
    [[nodiscard]] bool CanBuildImprovement(Simulation::Builder::Id type, Simulation::Builder::Id player, Simulation::Builder::Id unit, bool check_unit) const;
    [[nodiscard]] Simulation::Builder::Id GetCountImprovementsAdjacent(const Simulation::Builder::Plot&, Simulation::Builder::Id type) const;
    [[nodiscard]] bool IsAdjacentNotOwnedByPlayer(const Simulation::Builder::Plot&, Simulation::Builder::Id player) const;
    [[nodiscard]] bool ValidAdjacentTerrain(const Simulation::Builder::Plot&, Simulation::Builder::Id type) const;
    [[nodiscard]] bool InvalidAdjacentFeature(const Simulation::Builder::Plot&, Simulation::Builder::Id type) const;
    [[nodiscard]] bool ValidAdjacentResource(const Simulation::Builder::Plot&, Simulation::Builder::Id type, Simulation::Builder::Id player) const;
    [[nodiscard]] bool ValidFeature(Simulation::Builder::Id player, Simulation::Builder::Id type, Simulation::Builder::Id feature) const;
    [[nodiscard]] bool CanHaveImprovement(const Simulation::Builder::Plot&, Simulation::Builder::Id type, Simulation::Builder::Id player, bool potential) const;

    [[nodiscard]] Simulation::Builder::Id GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot*) const;
    [[nodiscard]] Simulation::Builder::Id GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot*, Simulation::Builder::Id improvement) const;
    [[nodiscard]] Simulation::Builder::Id GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot*, Simulation::Builder::Id improvement, Simulation::Builder::Id district) const;
    [[nodiscard]] Simulation::ResourcePlot StockpilePlot(Simulation::Builder::Id player, const Simulation::Builder::Plot&) const;
    void HandleResourceChangeOnTile(Simulation::Builder::Id player, const Simulation::Builder::Plot*, Simulation::Builder::Id before, Simulation::Builder::Id after);
    void OnImprovementConstructed(Simulation::Builder::Id player, const Simulation::Builder::Plot*, const GameCore::ImprovementInitializationParameters&);
    void OnImprovementDestroyed(Simulation::Builder::Id player, const Simulation::Builder::Plot*, Simulation::Builder::Id old_owner, Simulation::Builder::Id old_type, bool pillaged);
    [[nodiscard]] Simulation::Builder::Id GetNumImprovementsOfType(Simulation::Builder::Id player, Simulation::Builder::Id type) const;
    void OnImprovementConstructed(const Simulation::Builder::Plot&, Simulation::Builder::Id type, const Simulation::Builder::Boost&);

    void SetImprovementOwner(const Simulation::Builder::Plot&, Simulation::Builder::Id owner);
    bool RestoreVisibility(const Simulation::Builder::Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Simulation::Builder::Id previous) const;
    bool RestoreVisualState(const Simulation::Builder::Plot&);
    [[nodiscard]] const GameCore::Map::Player::Visibility::Instance* GetLocalPlayerVisibility() const;
    void ReportObserver(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Instance&) const;
    void ReportBuild(GameCore::Unit::Operations::Manager&, GameCore::Unit::Instance&) const;
    void SetImprovementType(const Simulation::Builder::Plot*, const GameCore::ImprovementInitializationParameters&);
    void SetImprovementType(const Simulation::Builder::Plot*, Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag);
    void SetImprovementType(Simulation::Builder::Id x, Simulation::Builder::Id y, Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag);

private:
    friend Simulation::Builder::CultureBomb;
    friend Simulation::Builder::ImprovementOperation;
    friend struct GameCore::Unit::Operations::XP2::BuildImprovement;
    friend struct GameCore::Unit::Operations::XP2::BuildImprovementAdjacent;
    [[nodiscard]] bool EconomicMode(Simulation::Builder::Id player) const;
    void Describe(const Simulation::Builder::Plot&, Simulation::Builder::Id type, Simulation::Builder::Description&) const;
    [[nodiscard]] bool Prerequisites(Simulation::Builder::Id player, Simulation::Builder::Id tech, Simulation::Builder::Id civic) const;
    [[nodiscard]] bool MatchesUnit(const Simulation::Builder::BuildUnit&, Simulation::Builder::Id unit) const;
    [[nodiscard]] bool Compatible(Simulation::Builder::Id type, Simulation::Builder::Id resource) const;
    [[nodiscard]] GameCore::City::Instance* CityAt(const Simulation::Builder::Plot&) const;
    [[nodiscard]] const GameCore::Player::Improvements& State(Simulation::Builder::Id player) const;

public:
    void SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer);
    int GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a3d100
    bool RestoreVisualState();
};

} // namespace GameCore::Map::Improvement

namespace Simulation::Builder {

[[nodiscard]] Id GetBuildCharges(const GameCore::Unit::Instance&);
void SetBuildCharges(GameCore::Unit::Instance&, Id value);
void ChangeBuildCharges(GameCore::Unit::Instance&, Id delta, SkipTurn::Effects&);

struct CultureBombRecord {
    Id previous = -1;
    PlotCoord center;
    CultureBombRecord();
    CultureBombRecord(const CultureBombRecord&);
    CultureBombRecord(CultureBombRecord&&) noexcept;
    CultureBombRecord& operator=(CultureBombRecord&&) = default;
    [[nodiscard]] bool SamePlayer(const CultureBombRecord&) const;
    static CultureBombRecord* UninitializedMove(CultureBombRecord*, CultureBombRecord*, CultureBombRecord*);
    static CultureBombRecord* MoveBackward(CultureBombRecord*, CultureBombRecord*, CultureBombRecord*);
    static CultureBombRecord* MoveBackwardGeneric(CultureBombRecord*, CultureBombRecord*, CultureBombRecord*);
    static CultureBombRecord* MoveBackwardChooser(CultureBombRecord*, CultureBombRecord*, CultureBombRecord*);
    static CultureBombRecord* MoveBackwardImpl(CultureBombRecord*, CultureBombRecord*, CultureBombRecord*);
};

struct CultureBomb {
    GameCore::Map::Improvement::Builder& world;
    Id max_buy_range;
    UnitPillage::World* pillage = nullptr;
    Requirements::RelationQueries* relations = nullptr;
    std::function<void(GameCore::City::Instance&, Id)> remove_wonder{}, remove_district{}, dequeue_district{};
    std::function<void(Id, Id, Id)> change_tiles_bombed{}; // Acquirer, previous owner, delta
    std::function<void(Id, PlotCoord, PlotCoord, Id, Id, Id)> acquired{};
    std::function<void(Hash, Id, PlotCoord, Id)> notify{}; // Type, previous owner, center, acquirer
    // The manager and city must outlive their construction callbacks.
    void BindImprovements();
    void BindConstruction(GameCore::City::Instance&, BuildingProduction&);
    void BindConstruction(GameCore::City::Instance&, GameCore::City::Districts&);
    void DoCultureBombAt(PlotCoord center, bool capture_owned);
    bool AcquireCultureBombTile(GameCore::City::Instance&, PlotCoord target, PlotCoord center);
};

}

namespace GameCore::Unit::Operations::XP2 {

struct BuildImprovement : GameCore::Unit::Operations::BaseHandler {
    static Simulation::UnitOperations::BuildParameters* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::UnitOperations::BuildParameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    static std::unique_ptr<BuildImprovement> Create(GameCore::Map::Improvement::Builder& world);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Map::Improvement::Builder& world);
    GameCore::Map::Improvement::Builder& world;
    explicit BuildImprovement(GameCore::Map::Improvement::Builder&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] static Simulation::Builder::Hash GetOperationHash();
    [[nodiscard]] static Simulation::Builder::Id GetRequestImprovementType(const Simulation::SkipTurn::Request&);
    void SetAsRequestImprovementType(Simulation::SkipTurn::Request*, Simulation::Builder::Id type) const;
    static bool MakeRequest(const Simulation::SkipTurn::Context&, Simulation::Builder::Id type, Simulation::SkipTurn::Request&);
    [[nodiscard]] Simulation::Builder::Id GetBestValidImprovement(const Simulation::Builder::Plot&, const GameCore::Unit::Instance&, Simulation::Builder::Id player) const;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only, Simulation::Builder::Preview*) const;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

    using ClassParameters = Simulation::UnitOperations::BuildParameters;
    static Simulation::Builder::Id GetOperationType(const Simulation::SkipTurn::Context&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool, Simulation::UnitOperations::Results*) const override;
    ~BuildImprovement() override;
};

} // namespace GameCore::Unit::Operations::XP2
