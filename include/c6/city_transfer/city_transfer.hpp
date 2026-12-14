#pragma once

#include "c6/diplomacy/diplomacy.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/npc.hpp"
#include "c6/relics/relics.hpp"

namespace c6::city_command_requests { struct Parameters; struct Destroy; }

namespace c6 { struct CityCommandContext; }
namespace c6::builder { struct World; }
namespace c6::unit_pillage { struct World; }
namespace c6::unit_lifetime { struct Manager; }
namespace c6::eras { struct GameEras; }

namespace c6::city_transfer {

using Int = std::int32_t;
using Hash = std::uint32_t;
using found_city::Record;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

// Ownership changes snapshot coordinates and component identities before erasing the source.
struct DistrictEntry {
    PlotCoord location;
    Int type = -1;
    bool complete = false, pillaged = false;
    Int garrison = 0, outer = 0, cost = 0;
    NotificationTarget id;
    DistrictEntry();
    DistrictEntry(DistrictEntry&&) noexcept;
};

// The temporary copy has separate, initially empty yield vectors. It outlives
// the old city and does not retain references to its live slot manager.
struct BuildingEntry {
    CityBuildings buildings;
    std::vector<relics::GreatWorkBuilding> works;
    std::vector<relics::Extra> extra;
    std::vector<BuildingAdjustment> modifiers{}, adjustments{};

    BuildingEntry(Record&, const relics::Buildings&);
};

struct ImprovementEntry {
    PlotCoord location;
    Int type = -1;
    NotificationTarget id;
    bool pillaged = false;
    ImprovementEntry();
    ImprovementEntry(ImprovementEntry&&) noexcept;
    ImprovementEntry& operator=(ImprovementEntry&&) noexcept;
    static void MoveBackward(ImprovementEntry* first, ImprovementEntry* last, ImprovementEntry* end);
    static ImprovementEntry* UninitializedMove(ImprovementEntry* first, ImprovementEntry* last,
                                               ImprovementEntry* destination);
};

struct Rules {
    Int start = 100, by_culture = 100, liberated = 100;
    Int conquered = 50, original = 50, before_occupation = 50;
    bool occupied_forever = false, raze_any_city = false;
    Int captured_damage_percent = 50, center_hit_points = 200;
    float conquest_population_loss = 0.25f;
    Hash plot_unit_limit = 1;
};

struct CityRules {
    Int population_after_conquest = 0;
    PlayerBuildingProduction* buildings = nullptr;
    governors::Governors* governors = nullptr;
    std::vector<Int> banned_projects{};
    std::uint64_t archive_id = initialization::none;
    std::function<void(Hash, Int owner, Int value)> report{};
    std::function<void(CityBuildQueue&, Int kind, Int removed)> report_order{};
    void Reset(found_city::Player&, std::span<const BuildingDefinition>, const BuildingTraits&);
    bool initialized = false;
    using LockHandler = std::function<void(bool)>;
    using Disconnect = std::function<void()>;
    Disconnect unsubscribe{};
    static void Clear(found_city::Player&);
    void Initialize(initialization::Player&, found_city::Player&, std::span<const BuildingDefinition>,
                    const BuildingTraits&, const std::function<Disconnect(LockHandler)>& subscribe);
    void Uninitialize(found_city::Player&, std::span<const BuildingDefinition>, const BuildingTraits&,
                      const std::function<void(Record&)>& before_clear = {});
    static void OnGameStateLocked(found_city::Player&, bool locked);
    void SetCityUrbanDefenses(const found_city::Player&, Int value);
    void SetProjectProductionBanned(found_city::Player&, Int project, bool ban);
    [[nodiscard]] bool IsProjectProductionBanned(Int project) const;
    void SetDistrictProductionBanned(found_city::Player&, Int district, bool ban);
    bool JustRemoveDistrict(Record&, Int district);
    bool RemoveDistrict(Record&, Int district);
    void RemoveDistrict(Record&, DistrictWork*);
    void OnDistrictRemoved(Record&, DistrictWork*);
    void SetPopulationAfterConquest(Int percent);
    [[nodiscard]] Int CityPopulationAfterConquest(Int population, const Rules&) const;
};

struct Diplomacy {
    const diplomacy::PlayerDiplomacy* relations = nullptr;
    std::array<bool, 64> permanent{}, occupying{};
    bool no_penalties = false, enforce_borders = false;
    std::array<Int, 64> liberated{}, razed{};

    [[nodiscard]] bool CanEnforceBorders() const;
    void SetOccupyingOriginalCity(Int other, bool);
    void ChangeNumCitiesLiberated(Int other, Int delta);
    void ChangeNumCitiesRazed(Int other, Int delta);
    [[nodiscard]] Int GetNumCitiesLiberated(Int other) const;
    [[nodiscard]] Int GetNumCitiesRazed(Int other) const;

    void SetNoOccupationPenalties(bool value);
    [[nodiscard]] bool IsNoOccupationPenalties() const;
    [[nodiscard]] bool IsOccupyingOriginalCity(Int other) const;
    [[nodiscard]] Int DisposeOfRebelledCity(const ActivationCity&) const;

};

struct State {
    ActivationCity activation{-1, -1};
    Int garrison_damage = 0, outer_damage = 0;
    bool destroying = false, transferring = false;
    std::optional<relics::Buildings> works{}; // Local slots when no production view is bound.

    [[nodiscard]] bool IsTransferring() const;
};

enum class Step {
    losing, transferring, remove_governor, destroying, plot_yields, valid_domains,
    building, expel, spies, city_ai, monopolies, properties, rebelled, kept, command,
    occupied, last_occupied, liberated, razed, displace_spies, remove_parks
};

struct Effects {
    // Synchronous subscribers. The integer is the player, plot or definition
    // index for this step. No callback may invalidate the city.
    std::function<void(Step, Record&, Int)> signal{};
    std::function<void(Hash type, const Record&, Int previous)> report{};
    std::function<void(Int player, Hash type, const Record&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const Record&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(initialization::Occupant)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
    std::function<bool(Int player, Int territory, Int reason, std::optional<PlotCoord>)> expel_territory{};
    std::function<void(Int player, Int reason, PlotCoord, bool)> expel_tile{};
    std::function<Hash(const initialization::StartingUnit&, std::span<const initialization::Occupant>)>
        friendly_count{};
    std::function<void(Hash event, WorkerCityID, PlotCoord)> removed{};
    std::function<void(NotificationTarget, PlotCoord)> displace{};
    std::function<void(const std::string&)> release_name{};
    std::function<void(Int player, Hash type, PlotCoord)> capital_notice{};
    std::function<void(Hash event, PlotCoord, Int palace)> palace_placed{};
    std::function<void(Hash event, WorkerCityID source, WorkerCityID destination, Int work, Int palace)>
        moved_work{};
    std::function<DistrictWork*(Record&, PlotCoord, Int type, bool complete, bool notify)> create_district{};
    std::function<void(Record&, DistrictWork&)> place_district{};
    std::function<void(Record&, Int plot)> enable_canal{};
    std::function<void(Record&, Int plot)> destroy_district{};
    std::function<void(Record&, Hash type, bool begin)> report_block{};
    // Save while the source exists, apply to the new record after conquest.
    std::function<std::function<void(Record&)>(const Record&)> save_properties{};
};

struct World {
    found_city::World& cities;
    eras::GameEras* eras = nullptr;
    FreeCitiesManager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    std::array<Diplomacy, 64> diplomacy{};
    std::array<std::map<Hash, State>, 64> states{};
    identity::Context pressure{};
    std::vector<identity::Player> loyalty{}, inactive{};
    std::vector<const identity::CulturalIdentity*> identities{};
    std::vector<religion::CityReligion*> alive{}, ever_alive{};
    std::array<CityRules, 64> city_rules{};
    unit_lifetime::Manager* lifetime = nullptr;
    bool world_builder = false;
    CityEndEffects* damage = nullptr;
    relics::Culture* culture = nullptr;
    builder::World* improvements = nullptr;
    unit_pillage::World* pillage = nullptr;
    std::set<Int> capture_removes_district{};
    std::map<Int, Int> base_district{}; // First resolved DistrictReplace row.

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    Record* Find(WorkerCityID) const;
    State& state(const Record&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, Record&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const Record&, bool raw) const;
    void SetOccupied(Record&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    relics::Buildings& GreatWorks(Record&);
    void MoveCapital(Int player, Record* destination);
    void FindandMovetoNewCapital(Int player, std::span<const relics::GreatWorkBuilding> saved = {},
                                std::vector<Int>* removed = nullptr);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(Record&, const std::vector<identity::Presence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    [[nodiscard]] bool CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const;
    [[nodiscard]] bool CanRaze(const Record&, Int player = -1) const;
    [[nodiscard]] std::span<const Int> GetAliveFreeCityIDs() const;
    bool ExpelForeignUnitsFromTerritory(Int player, Int reason) const;
    bool RemovePlotYields(found_city::Plot&);
    void Clear(WorkerCityID);
    void RemoveAllBuildings(Record&);
    void DestroyAll(Record&);
    void Remove(Record&);
    void CheckSeaDestination(const initialization::StartingUnit&, const Map::Plot&, PlotCoord&) const;
    void Destroy(Record* city, bool transferring = true);
    void DestroyCity(Record* city, bool transferring);
    void DestroyDistrict(district_placement::World&, DistrictWork*, bool transferring);
    bool DestroyCityAndMoveCapital(Record*, bool transferring);
    Record* Transfer(Record&, Int target, Hash type);
};

void TransferCityProperties(const plot_yield::PropertyMap& saved, Record& city);
[[nodiscard]] Int GetOriginalOwner(const Record&);
[[nodiscard]] bool IsOriginalCapital(const Record&);
[[nodiscard]] Int GetLiberator(const Record&);
void SetLiberator(Record&, Int player);
[[nodiscard]] Int GetOwnerBeforeOccupation(const Record&);
void SetOwnerBeforeOccupation(Record&, Int);
[[nodiscard]] Hash GetLastTransferType(const Record&);
void SetLastTransferType(Record&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const Record&);
void SetTurnCityFounded(Record&, Int turn);

// The registered XP1 Destroy handler supplies all five decisions in XP2.
struct Destroy {
    static const city_command_requests::Destroy* GetParameters(const city_command_requests::Parameters*);
    static city_command_requests::Destroy* EditParameters(city_command_requests::Parameters*);
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    [[nodiscard]] static bool BaseCanStart(const ActivationCity*, const Request&);
    void BaseStart(Record&, const Request&, const CityCommandContext* = nullptr) const;
    static void SetParameters(Int directive, Request&);
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(Record&, const Request&, const CityCommandContext* = nullptr) const;

};

struct Player {
    World& world;
    Int owner;
    [[nodiscard]] Record* EditCapitalCity();
    [[nodiscard]] Hash GetNextCapturedCityID() const;
    [[nodiscard]] Hash GetNextRebelledCityID() const;
    [[nodiscard]] Int GetNumCapturedCityStates() const;
    [[nodiscard]] Int GetNumOriginalCities() const;
    void TransferCityByCulturalIdentity(Hash id, Int target);
};

// Local binding for an initialized player's cities, units and formations.
// The game owns the objects. Activation borrows the current IDs at each visit.
struct Roster final : ActivationEffects {
    Player& player;
    initialization::GrantPlayer& grants;
    PlayerTurnManager manager;
    ai_cities::CityManager* city_manager = nullptr;
    std::function<CityTurnInputs(Record&, ActivationCity&)> city_inputs{};
    std::function<void(ActivationStep)> run{};
    std::function<void(bool)> score{}, ai{};
    std::function<void(Id)> unit_start{}, promote{}, processed{};
    std::function<void(Id, Int)> attacks{};

    explicit Roster(Player& owner);
    ~Roster() override;
    Roster(const Roster&) = delete;
    Roster& operator=(const Roster&) = delete;
    void Run(ActivationStep step) override;
    void CalculateScore(bool value) override;
    void ActivateAIControl(bool first) override;
    std::span<const Id> CityOrder() const override;
    ActivationCity* FindCity(Id key) override;
    void ActivateCity(Id key) override;
    void TransferCityByCulturalIdentity(Id key, Int target) override;
    std::span<const Id> UnitOrder() const override;
    void TurnStartCheck(Id key) override;
    void CheckPromoteNotification(Id key) override;
    bool& ProcessedTurn(Id key) override;
    void ReportAttacksRemaining(Id key, Int value) override;
    void ReportProcessedTurn(Id key) override;
    std::span<const Id> FormationOrder() const override;
    void Send(movement::Event event) override;
private:
    mutable std::vector<Id> cities, units, formations;
};

} // namespace c6::city_transfer
