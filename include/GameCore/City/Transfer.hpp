#pragma once

#include "GameCore/AI/Diplomatic.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Turn.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include <set>
#include <vector>

namespace Simulation { struct FreeCityTransfer; }
namespace Simulation::DistrictConstruction { struct World; }
namespace GameCore::FreeCities { struct Manager; }
namespace GameCore::City { struct Placement; }
namespace Simulation::FoundCity { struct Player; }
namespace Simulation { struct PlayerBuildingProduction; struct BuildingDefinition; }
namespace Simulation::CityCommandRequests { struct Parameters; struct Destroy; }
namespace Simulation { struct CityCommandContext; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::UnitPillage { struct World; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Game { struct Eras; }

namespace Simulation::CityTransfer {

using Int = std::int32_t;
using Hash = std::uint32_t;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

// Ownership changes snapshot coordinates and component identities before erasing the source.
struct DistrictEntry {
    PlotCoord location;
    Int type = -1;
    bool complete = false, pillaged = false;
    Int garrison = 0, outer = 0, cost = 0;
    GameCore::Player::ComponentID id;
    DistrictEntry();
    DistrictEntry(DistrictEntry&&) noexcept;
};

// The temporary copy has separate, initially empty yield vectors. It outlives
// the old city and does not retain references to its live slot manager.
struct BuildingEntry {
    GameCore::City::Buildings buildings;
    std::vector<GameCore::City::GreatWorkBuilding> works;
    std::vector<Relics::Extra> extra;
    std::vector<BuildingAdjustment> modifiers{}, adjustments{};

    BuildingEntry(GameCore::City::Instance&, const Relics::Buildings&);
};

struct ImprovementEntry {
    PlotCoord location;
    Int type = -1;
    GameCore::Player::ComponentID id;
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
    GameCore::Player::Governors* governors = nullptr;
    std::vector<Int> banned_projects{};
    std::uint64_t archive_id = Initialization::none;
    std::function<void(Hash, Int owner, Int value)> report{};
    std::function<void(GameCore::City::BuildQueue&, Int kind, Int removed)> report_order{};
    void Reset(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&);
    bool initialized = false;
    using LockHandler = std::function<void(bool)>;
    using Disconnect = std::function<void()>;
    Disconnect unsubscribe{};
    static void Clear(FoundCity::Player&);
    void Initialize(GameCore::Player::Instance&, FoundCity::Player&, std::span<const BuildingDefinition>,
                    const BuildingTraits&, const std::function<Disconnect(LockHandler)>& subscribe);
    void Uninitialize(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&,
                      const std::function<void(GameCore::City::Instance&)>& before_clear = {});
    static void OnGameStateLocked(FoundCity::Player&, bool locked);
    void SetCityUrbanDefenses(const FoundCity::Player&, Int value);
    void SetProjectProductionBanned(FoundCity::Player&, Int project, bool ban);
    [[nodiscard]] bool IsProjectProductionBanned(Int project) const;
    void SetDistrictProductionBanned(FoundCity::Player&, Int district, bool ban);
    bool JustRemoveDistrict(GameCore::City::Instance&, Int district);
    bool RemoveDistrict(GameCore::City::Instance&, Int district);
    void RemoveDistrict(GameCore::City::Instance&, DistrictWork*);
    void OnDistrictRemoved(GameCore::City::Instance&, DistrictWork*);
    void SetPopulationAfterConquest(Int percent);
    [[nodiscard]] Int CityPopulationAfterConquest(Int population, const Rules&) const;
};

}

namespace Simulation::CityTransfer {

struct State {
    ActivationCity activation{-1, -1};
    Int garrison_damage = 0, outer_damage = 0;
    bool destroying = false, transferring = false;
    std::optional<Relics::Buildings> works{}; // Local slots when no production view is bound.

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
    std::function<void(Step, GameCore::City::Instance&, Int)> signal{};
    std::function<void(Hash type, const GameCore::City::Instance&, Int previous)> report{};
    std::function<void(Int player, Hash type, const GameCore::City::Instance&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const GameCore::City::Instance&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(GameCore::Player::ComponentID)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
    std::function<bool(Int player, Int territory, Int reason, std::optional<PlotCoord>)> expel_territory{};
    std::function<void(Int player, Int reason, PlotCoord, bool)> expel_tile{};
    std::function<Hash(const GameCore::Unit::Instance&, std::span<const GameCore::Player::ComponentID>)>
        friendly_count{};
    std::function<void(Hash event, WorkerCityID, PlotCoord)> removed{};
    std::function<void(GameCore::Player::ComponentID, PlotCoord)> displace{};
    std::function<void(const std::string&)> release_name{};
    std::function<void(Int player, Hash type, PlotCoord)> capital_notice{};
    std::function<void(Hash event, PlotCoord, Int palace)> palace_placed{};
    std::function<void(Hash event, WorkerCityID source, WorkerCityID destination, Int work, Int palace)>
        moved_work{};
    std::function<DistrictWork*(GameCore::City::Instance&, PlotCoord, Int type, bool complete, bool notify)> create_district{};
    std::function<void(GameCore::City::Instance&, DistrictWork&)> place_district{};
    std::function<void(GameCore::City::Instance&, Int plot)> enable_canal{};
    std::function<void(GameCore::City::Instance&, Int plot)> destroy_district{};
    std::function<void(GameCore::City::Instance&, Hash type, bool begin)> report_block{};
    // Save while the source exists, apply to the new record after conquest.
    std::function<std::function<void(GameCore::City::Instance&)>(const GameCore::City::Instance&)> save_properties{};
};

struct World {
    GameCore::City::Placement& cities;
    GameCore::Game::Eras* eras = nullptr;
    GameCore::FreeCities::Manager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    // Each AI embeds 64 opponent slots. Keep the game-owned array off the stack.
    std::vector<GameCore::AI::Diplomatic> diplomacy{64};
    std::array<std::map<Hash, State>, 64> states{};
    Identity::Context pressure{};
    std::vector<GameCore::Player::CulturalIdentity> loyalty{}, inactive{};
    std::vector<const GameCore::City::CulturalIdentity*> identities{};
    std::vector<GameCore::City::Religion*> alive{}, ever_alive{};
    std::array<CityRules, 64> city_rules{};
    GameCore::Unit::Manager* lifetime = nullptr;
    bool world_builder = false;
    CityEndEffects* damage = nullptr;
    Relics::Culture* culture = nullptr;
    GameCore::Map::Improvement::Builder* improvements = nullptr;
    UnitPillage::World* pillage = nullptr;
    std::set<Int> capture_removes_district{};
    std::map<Int, Int> base_district{}; // First resolved DistrictReplace row.

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    GameCore::City::Instance* Find(WorkerCityID) const;
    State& state(const GameCore::City::Instance&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, GameCore::City::Instance&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const GameCore::City::Instance&, bool raw) const;
    void SetOccupied(GameCore::City::Instance&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    Relics::Buildings& GreatWorks(GameCore::City::Instance&);
    void MoveCapital(Int player, GameCore::City::Instance* destination);
    void FindandMovetoNewCapital(Int player, std::span<const GameCore::City::GreatWorkBuilding> saved = {},
                                std::vector<Int>* removed = nullptr);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(GameCore::City::Instance&, const std::vector<GameCore::City::PlayerIdentityPresence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    [[nodiscard]] bool CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const;
    [[nodiscard]] bool CanRaze(const GameCore::City::Instance&, Int player = -1) const;
    [[nodiscard]] std::span<const Int> GetAliveFreeCityIDs() const;
    bool ExpelForeignUnitsFromTerritory(Int player, Int reason) const;
    bool RemovePlotYields(GameCore::Map::Plot::CityAttributes&);
    void Clear(WorkerCityID);
    void RemoveAllBuildings(GameCore::City::Instance&);
    void DestroyAll(GameCore::City::Instance&);
    void Remove(GameCore::City::Instance&);
    void CheckSeaDestination(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&, PlotCoord&) const;
    void Destroy(GameCore::City::Instance* city, bool transferring = true);
    void DestroyCity(GameCore::City::Instance* city, bool transferring);
    void DestroyDistrict(DistrictConstruction::World&, DistrictWork*, bool transferring);
    bool DestroyCityAndMoveCapital(GameCore::City::Instance*, bool transferring);
    GameCore::City::Instance* Transfer(GameCore::City::Instance&, Int target, Hash type);
};

void TransferCityProperties(const PlotYield::PropertyMap& saved, GameCore::City::Instance& city);
[[nodiscard]] Int GetOriginalOwner(const GameCore::City::Instance&);
[[nodiscard]] bool IsOriginalCapital(const GameCore::City::Instance&);
[[nodiscard]] Int GetLiberator(const GameCore::City::Instance&);
void SetLiberator(GameCore::City::Instance&, Int player);
[[nodiscard]] Int GetOwnerBeforeOccupation(const GameCore::City::Instance&);
void SetOwnerBeforeOccupation(GameCore::City::Instance&, Int);
[[nodiscard]] Hash GetLastTransferType(const GameCore::City::Instance&);
void SetLastTransferType(GameCore::City::Instance&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const GameCore::City::Instance&);
void SetTurnCityFounded(GameCore::City::Instance&, Int turn);

// The registered XP1 Destroy handler supplies all five decisions in XP2.
struct Destroy {
    static const CityCommandRequests::Destroy* GetParameters(const CityCommandRequests::Parameters*);
    static CityCommandRequests::Destroy* EditParameters(CityCommandRequests::Parameters*);
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    [[nodiscard]] static bool BaseCanStart(const ActivationCity*, const Request&);
    void BaseStart(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
    static void SetParameters(Int directive, Request&);
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
};

struct Player {
    World& world;
    Int owner;
    [[nodiscard]] GameCore::City::Instance* EditCapitalCity();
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
    Initialization::GrantPlayer& grants;
    GameCore::Player::TurnManager manager;
    GameCore::AI::CityManager* city_manager = nullptr;
    std::function<CityTurnInputs(GameCore::City::Instance&, ActivationCity&)> city_inputs{};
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
    void Send(Simulation::Movement::Event event) override;
private:
    mutable std::vector<Id> cities, units, formations;
};

} // namespace Simulation::CityTransfer
