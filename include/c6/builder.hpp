#pragma once

#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stockpile.hpp"

#include <variant>

namespace c6::world { struct Fallout; }
namespace c6::monopolies { struct Manager; }
namespace c6::unit_pillage { struct World; }
namespace c6::visibility { struct Instance; }
namespace c6::requirements { struct RelationQueries; }

namespace c6::builder {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;
using Plot = Map::Plot;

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

// Resolved rows in definition order. Indices are shared with plot_yield and StartingGrants.
struct Improvement {
    Id tech = -1, civic = -1, trait = -1, fortification = 0;
    Domain domain = Domain::land;
    Mode mode = Mode::ordinary;
    bool buildable = true, adjacent_plot = false, same_adjacent = true;
    bool outside = false, only_open_borders = false, frontier = false, in_line = false;
    bool river = false, coast = false, no_specialty = false, adjacent_land = false;
    bool one_per_city = false, enforce_terrain = false;
    std::optional<Id> minimum_appeal{};
    std::vector<BuildUnit> units{};
    std::vector<Resource> resources{};
    std::vector<Prerequisite> terrains{}, features{};
    std::vector<Id> adjacent_terrains{}, invalid_adjacent_features{};
    Id terrain_amount = 0;
    std::vector<Id> adjacent_resource_rows{}; // Row indices, not ResourceType references.
    bool sea_resource = false, bonus_or_luxury = false, luxury = false;
    // Resolved values of properties 0x7d27db83, 0x8634aa0f and 0x1f3a39fa.
    Id damage = 0, adjacent_damage = 0, track_visibility = 0;
    bool camp = false, remove_on_entry = false;
    Id dispersal_gold = 0;
    Hash on_remove = 0;
    bool removable = false, allow_impassable_movement = false;
    ImprovementHousingRule housing{};
    Id defense_modifier = 0, air_slots = 0;
    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsBuildOnAdjacentPlot() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool IsBarbarianCamp() const;
    [[nodiscard]] bool IsRemoveOnEntry() const;
    [[nodiscard]] Id GetDispersalGold() const;
    [[nodiscard]] Hash GetImprovementOnRemoveHash() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Improvement_XP2
public:
    // XP2 declaration 0x223d5a0
    Improvement();
    // XP2 declaration 0x227d9d0
    // XP2 declaration 0x227da00
    virtual ~Improvement();  // virtual slot 0
    // No separate body
    Improvement(const GameCore::Definition::Improvement_XP2 &);
    // No separate body
    Improvement(GameCore::Definition::Improvement_XP2 &&);
    // No separate body
    GameCore::Definition::Improvement_XP2 & operator=(const GameCore::Definition::Improvement_XP2 &);
    // No separate body
    GameCore::Definition::Improvement_XP2 & operator=(GameCore::Definition::Improvement_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d5e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e0c10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e1140  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cbe0
    const char * GetTypeName() const;
    // XP2 declaration 0x223d5f0
    void SetIsAllowImpassableMovement(bool allowImpassableMovement);
    // XP2 declaration 0x223d600
    void SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot);
    // XP2 declaration 0x2a13850  stock definition
    bool IsDisasterResistant() const;
    // XP2 declaration 0x223d610
    void SetIsDisasterResistant(bool disasterResistant);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x288c650  stock definition
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200f00
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x288c640  stock definition
    bool IsPreventsDrought() const;
    // XP2 declaration 0x223d620
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x231cbb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct Parameters {
    Id type, owner, direction;
    bool flag;
    Parameters(Id type, Id owner, Id direction, bool flag);

#if 0 // XP2 scaffold
// GameCore::ImprovementInitializationParameters
public:
    // XP2 declaration 0x28bcf70
    Parameters();
    // XP2 declaration 0x2525e80
    Parameters(GameCore::ImprovementTypes eType);
    // No separate body
    Parameters(GameCore::ImprovementTypes, GameCore::PlayerTypes);
    // No separate body
    Parameters(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes);
#endif // XP2 scaffold
};

struct Tile {
    Id area = -1;
    std::uint16_t resource_count = 0;
    [[nodiscard]] Id GetResourceCount() const;
    void SetResourceCount(Id);
    void ChangeResourceCount(Id);
    std::optional<Hash> directions{};
    bool fallout = false, national_park = false, flooded = false;
    bool mountain = false, canyon = false, coastal_land = false;
    std::optional<Id> visibility_count{}; // Improvement property 0xd4c291d2
    void SetDirection(Id direction, bool replace);
};

struct Area {
    std::vector<Id> counts{};
    void ChangeImprovementCount(Id type, Id delta);
};

struct Player {
    std::vector<Id> improved{};
    std::set<Id> allowed{}, open_borders_from{}, trainable{};
    std::map<Hash, std::set<Id>> city_allowed{};
    std::map<Hash, std::set<std::pair<Id, Id>>> city_terrains{}; // Improvement, terrain
    bool economic_mode = false;
    PlayerResources* stock = nullptr;
    ResourceEffects effects{};

    const initialization::Player* parent = nullptr;
    std::uint64_t archive_id = initialization::none;
    Hash improvement_array_size = 0;

    void Initialize(const initialization::Player&);
    void Reset();
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    void Uninitialize();
    [[nodiscard]] Hash GetImprovementPlotListSize() const;
    [[nodiscard]] bool OwnsImprovementAtPlot(Id index) const;
    void GetImprovementPlots(Id* plots, Hash capacity) const;
    void AddImprovement(Id index);
    void RemoveImprovement(Id index);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Improvements
public:
    // XP2 declaration 0x2b1ce00  stock constructor
    Player(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b1cf00
    ~Player();
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
};

struct Boost {
    Id kind, improvement, count;
    Id resource = -1;
    bool requires_resource = false;
    Id technology = -1, civic = -1;
};

// Values sent to the preview description and rejection entries before localization.
struct Description {
    std::vector<plot_yield::Change> yields{};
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
    monopolies::Manager& manager;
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

struct World {
    found_city::World& game;
    plot_yield::Rules& yields;
    std::vector<Improvement> definitions{};
    std::vector<Tile> tiles;
    std::map<Id, Area> areas{};
    std::map<Id, Player> players{};
    std::set<Id> specialty_districts{}, harvestable{};
    std::map<Id, std::vector<Id>> drought_improvements{};
    std::vector<std::optional<ResourceConsumption>> consumption{};
    std::vector<Boost> boosts{};
    // The host resolves external manager queries and signal subscribers in the same world.
    // A bound manager takes precedence over the supplied tile snapshot.
    const world::Fallout* fallout = nullptr;
    [[nodiscard]] bool HasFallout(Id plot) const;
    std::function<bool(Id, Id)> can_work_fallout{};
    std::map<std::pair<Mode, Id>, std::string> resource_effects{}; // Mode and raw resource to localization key
    std::optional<BusinessRules> economy{};
    std::function<bool(Id, Id, const Plot&, Mode)> economic_allowed{}; // Fallback without live rules
    std::function<Id(const Plot&, const StartingUnit&, bool)> city_build_ai{};
    std::function<bool(const StartingUnit&)> used_great_person_charges{};
    std::function<void(Id, Id, Id)> visibility{}; // Player, index, delta
    std::function<void(const Plot&, Id, Id, bool)> destroyed{};
    std::function<void(const Plot&, const Parameters&)> constructed{};
    std::function<void(Hash, PlotCoord, Id)> plot_report{};
    std::function<void(Hash, WorkerCityID)> city_report{};
    std::function<void()> calculate_monopolies{};
    std::function<void(Id, const Boost&)> trigger_boost{};
    std::function<void(PlotCoord, bool)> culture_bomb{};

    World(found_city::World&, plot_yield::Rules&);
    [[nodiscard]] Id GetBarbarianCampImprovement() const;
    [[nodiscard]] Id GetImprovementReference(Id key) const;
    [[nodiscard]] bool IsDroughtRelatedImprovement(Id event, Id type) const;
    [[nodiscard]] bool CanHaveIndustry(Id player, Id resource, Preview*) const;
    [[nodiscard]] bool CanHaveCorporation(Id player, Id resource, Preview*) const;
    [[nodiscard]] bool CanCreateIndustryAt(Id player, Id type, const Plot*, Preview*) const;
    [[nodiscard]] bool CanFoundCorporationAt(Id player, Id type, const Plot*, Preview*) const;
    [[nodiscard]] bool CanEverHave(Id type, Id player) const;
    [[nodiscard]] bool CanBuildImprovement(Id type, Id player, Id unit, bool check_unit) const;
    [[nodiscard]] Id GetCountImprovementsAdjacent(const Plot&, Id type) const;
    [[nodiscard]] bool IsAdjacentNotOwnedByPlayer(const Plot&, Id player) const;
    [[nodiscard]] bool ValidAdjacentTerrain(const Plot&, Id type) const;
    [[nodiscard]] bool InvalidAdjacentFeature(const Plot&, Id type) const;
    [[nodiscard]] bool ValidAdjacentResource(const Plot&, Id type, Id player) const;
    [[nodiscard]] bool ValidFeature(Id player, Id type, Id feature) const;
    [[nodiscard]] bool CanHaveImprovement(const Plot&, Id type, Id player, bool potential) const;

    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*) const;
    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*, Id improvement) const;
    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*, Id improvement, Id district) const;
    [[nodiscard]] ResourcePlot StockpilePlot(Id player, const Plot&) const;
    void HandleResourceChangeOnTile(Id player, const Plot*, Id before, Id after);
    void OnImprovementConstructed(Id player, const Plot*, const Parameters&);
    void OnImprovementDestroyed(Id player, const Plot*, Id old_owner, Id old_type, bool pillaged);
    [[nodiscard]] Id GetNumImprovementsOfType(Id player, Id type) const;
    void OnImprovementConstructed(const Plot&, Id type, const Boost&);

    void SetImprovementOwner(const Plot&, Id owner);
    bool RestoreVisibility(const Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Id previous) const;
    bool RestoreVisualState(const Plot&);
    [[nodiscard]] const visibility::Instance* GetLocalPlayerVisibility() const;
    void ReportObserver(skip_turn::Manager&, const StartingUnit&) const;
    void ReportBuild(skip_turn::Manager&, StartingUnit&) const;
    void SetImprovementType(const Plot*, const Parameters&);
    void SetImprovementType(const Plot*, Id type, Id owner, Id direction, bool flag);
    void SetImprovementType(Id x, Id y, Id type, Id owner, Id direction, bool flag);

private:
    friend struct CultureBomb;
    friend struct BuildImprovement;
    friend struct BuildImprovementAdjacent;
    [[nodiscard]] bool EconomicMode(Id player) const;
    void Describe(const Plot&, Id type, Description&) const;
    [[nodiscard]] bool Prerequisites(Id player, Id tech, Id civic) const;
    [[nodiscard]] bool MatchesUnit(const BuildUnit&, Id unit) const;
    [[nodiscard]] bool Compatible(Id type, Id resource) const;
    [[nodiscard]] found_city::Record* CityAt(const Plot&) const;
    [[nodiscard]] const Player& State(Id player) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Improvement::Builder
public:
    // No separate body
    void SetDistrictComplete(int, int, bool);
    // No separate body
    void SetDistrictComplete(GameCore::Map::Plot::Instance *, bool);
    // XP2 declaration 0x2a39530
    void SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer);
    // XP2 declaration 0x2a3d000
    int GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a3d100
    bool RestoreVisualState();
#endif // XP2 scaffold
};

[[nodiscard]] Id GetBuildCharges(const StartingUnit&);
void SetBuildCharges(StartingUnit&, Id value);
void ChangeBuildCharges(StartingUnit&, Id delta, skip_turn::Effects&);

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
    World& world;
    Id max_buy_range;
    unit_pillage::World* pillage = nullptr;
    requirements::RelationQueries* relations = nullptr;
    std::function<void(found_city::Record&, Id)> remove_wonder{}, remove_district{}, dequeue_district{};
    std::function<void(Id, Id, Id)> change_tiles_bombed{}; // Acquirer, previous owner, delta
    std::function<void(Id, PlotCoord, PlotCoord, Id, Id, Id)> acquired{};
    std::function<void(Hash, Id, PlotCoord, Id)> notify{}; // Type, previous owner, center, acquirer
    // The manager and city must outlive their construction callbacks.
    void BindImprovements();
    void BindConstruction(found_city::Record&, BuildingProduction&);
    void BindConstruction(found_city::Record&, DistrictProduction&);
    void DoCultureBombAt(PlotCoord center, bool capture_owned);
    bool AcquireCultureBombTile(found_city::Record&, PlotCoord target, PlotCoord center);
};

struct BuildImprovement : skip_turn::BaseHandler {
    static std::unique_ptr<BuildImprovement> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit BuildImprovement(World&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetRequestImprovementType(const skip_turn::Request&);
    void SetAsRequestImprovementType(skip_turn::Request*, Id type) const;
    static bool MakeRequest(const skip_turn::Context&, Id type, skip_turn::Request&);
    [[nodiscard]] Id GetBestValidImprovement(const Plot&, const StartingUnit&, Id player) const;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only, Preview*) const;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::XP2::BuildImprovement
public:
    // XP2 declaration 0x2dc3a10
    virtual ~BuildImprovement();  // virtual slot 0
    // XP2 declaration 0x2dc2090
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc3a30
    virtual c6::builder::BuildImprovement::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2dc3a40
    virtual const c6::builder::BuildImprovement::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

} // namespace c6::builder

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Context::Globals
namespace GameCore::Context {
class Globals {
public:
    // XP2 declaration 0x206d4f0
    static GameCore::Context::Instance * GetContext();
    // XP2 declaration 0x263d880
    static GameCore::Context::Instance * EditContext();
    // XP2 declaration 0x1fcc320
    static GameCore::Game::Instance * GetGame();
    // XP2 declaration 0x21e3ef0
    static GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x290b8a0
    static const GameCore::Map::Instance * GetMap();
    // XP2 declaration 0x290b8b0
    static GameCore::Map::Instance * EditMap();
    // XP2 declaration 0x1fe4cb0
    static const GameCore::Game::GlobalParameters * GetParameters();
    // XP2 declaration 0x2103fb0
    static GameCore::Interfaces::IEngineUtility1 * GetEngineUtility();
    // XP2 declaration 0x2171660
    static GameCore::Interfaces::IScriptSystem1 * GetScriptSystem();
    // XP2 declaration 0x1fe31d0
    static GameCore::Interfaces::ILoggingManager1 * GetLogging();
    // XP2 declaration 0x290b8c0
    static GameCore::Interfaces::ILogFile1 * GetLogFile();
    // XP2 declaration 0x290b8e0
    static Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290b8f0
    static Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290b900
    static const GameCore::Definition::Repository * GetDefinitions();
    // XP2 declaration 0x290b910
    static const GameCore::Tag::Repository * GetTags();
    // XP2 declaration 0x290b950
    static GameCore::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b970
    static bool IsPlayerHuman(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b920
    static GameCore::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x290b9b0
    static const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b9d0
    static const GameCore::Map::Player::Visibility::Manager & GetPlayerVisibility();
    // XP2 declaration 0x290b9e0
    static GameCore::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x290ba20
    static GameCore::PlayerTypes GetLocalPlayer();
    // XP2 declaration 0x290ba30
    static GameCore::PlayerTypes GetLocalObserver();
    // XP2 declaration 0x290ba40
    static const GameCore::Map::Player::Visibility::Instance & GetLocalObserverVisibility();
    // XP2 declaration 0x2003e60
    static const GameCore::Configuration::Game::Instance * GetConfiguration();
    // XP2 declaration 0x263d820
    static GameCore::Configuration::Game::Instance * EditConfiguration();
    // XP2 declaration 0x290ba80
    static void SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x290bb30
    static bool IsUnserializing();
    // XP2 declaration 0x290bb60
    static bool IsGenerating();
    // XP2 declaration 0x290bb80
    static bool IsShuttingDown();
    static GameCore::Context::Instance * ms_pkCurrentContext;
    static GameCore::Game::Instance * ms_pkCurrentGame;
    static GameCore::Map::Instance * ms_pkCurrentMap;
    static const GameCore::Game::GlobalParameters * ms_pkParameters;
protected:
    static GameCore::Configuration::Game::Instance * ms_pkConfiguration;
    static GameCore::Interfaces::IEngineUtility1 * ms_pkEngineUtility;
    static GameCore::Interfaces::IScriptSystem1 * ms_pkScriptSystem;
    static GameCore::Interfaces::ILoggingManager1 * ms_pkLoggingManager;
};
}
#endif // XP2 scaffold
