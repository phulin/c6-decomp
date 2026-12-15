#pragma once

#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Reporting/Event/Units.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Simulation/Initialization/UnitType.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace GameCore::Barbarian { struct Manager; }
namespace GameCore::Game { struct HeroesManager; }
namespace Simulation::Religion { struct FaithEffects; }
namespace Simulation::FormationCommands { struct State; }
namespace Simulation::PlotYield { struct YieldTypes; }
namespace Simulation::Eras { struct Speed; }
namespace GameEffects { struct Validation; }

namespace Simulation::Initialization {

struct UnitGrant {
    Id unit = -1, quantity = 1;
    bool not_start_tile = false, ai_only = false;
    std::optional<Hash> on_district{};
    std::optional<Id> min_difficulty{};
    float difficulty_delta = 0;
};

struct GovernmentGrant {
    Id id;
    bool change = false;
};

struct EraGrants {
    Id gold = 0, faith = 0;
    Id major_melee = 0, major_ranged = 0, minor_melee = 0, minor_ranged = 0;
    std::optional<Id> diplo_vp{};
    std::vector<Id> boosted_civics{}, boosted_techs{}, starting_civics{};
    std::vector<GovernmentGrant> governments{};
    std::vector<UnitGrant> major_units{}, minor_bonus{};
};

// Results of map, visibility, diplomacy and defender queries for a particular unit.
struct PlacementPlot {
    Id area = 0, terrain = -1, owner = -1;
    bool impassable = false, revealed = false, water = false;
    bool city_domain_valid = false, district = false, defensible = false;
    Id district_defense_q8 = 0;
    bool blocked_entry = false, borders_closed = false, war = false;
    bool defender = false, defender_embarked = false;
    Id fortification = 0;
    bool improvement = false, improvement_pillaged = false;
    std::vector<Id> building_fortification{};
    bool city = false;
    GameCore::Player::ComponentID owning_city{}, district_id{};
};

using LocationFilter = std::function<bool(const GameCore::Map::IInstance::Plot*, const GameCore::Unit::Instance*, const UnitType*)>;

enum class UnitComponent { reset, rock_band, hero, archaeology, espionage, set_hero };

struct PlacementReport {
    Hash event;
    PlotCoord location;
    Hash transition = none;
    bool visible = false, was_visible = false;
    Id charges = 0, visibility_state = 0;
    bool first_placement = false, team_visible = false;
    std::optional<GameCore::Player::ComponentID> parent{};
    GameCore::Player::ComponentID target{};
    std::optional<GameCore::Reporting::Event::UnitMoved> moved{};
    Id damage = 0, previous = 0, max_damage = 0;
    Hash activity = none;
};

struct PlacementEffects {
    std::function<void(const GameCore::Unit::Instance&, const PlacementReport&)> report{};
    std::function<Id(PlotCoord)> revealed_state{};
    std::function<GameCore::Player::ComponentID(GameCore::Player::ComponentID)> parent{};
    std::function<void(GameCore::Player::ComponentID)> city_unit_changed{};
    // Placement rules vtable slots 0x60 and 0x68, followed by the two movement listeners.
    std::function<void(GameCore::Unit::Instance&, PlotCoord)> rule_60{}, rule_68{}, diplomacy{}, units{};
};

enum class GrantStep {
    game_civic, player_civic, initial_abilities, promotion, initial_experience,
    game_unit, player_unit, sight, improvement_moved, entry_effects, starting_unit, diplo_vp,
    remove_sight, movement_completed
};

// Entries in the two rule tables use collection indices. Supply the player
// replacement map and build both graphs before running the starting-state pass.
struct StartingGrants {
    Initializer& game;
    const GameCore::Game::Techs& techs;
    const GameCore::Game::Culture& civics;
    const Policies::Rules& policies;
    World::Religion& faith;
    Simulation::Religion::FaithEffects& faith_effects;
    Simulation::Movement::Reporter& reports;
    Economic economic{100};
    std::vector<EraGrants> eras{};
    std::vector<UnitType> types{};
    std::size_t terrain_count = 17;
    std::map<Id, GrantPlayer> players{};
    GameCore::Map::UnitContainer occupants{};
    std::map<Id, std::uint8_t> layer_zero_counts{};
    ImprovementEntry::Rules* entry = nullptr;
    GameCore::Unit::Sight::Manager* unit_sight = nullptr;
    std::function<PlacementPlot(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&)> plot{};
    std::function<PlotCoord(PlotCoord, Id, Id)> closest_water{};
    // Resolved local visibility before removal and after insertion, respectively.
    std::function<bool(const GameCore::Unit::Instance&, PlotCoord, bool arriving)> locally_visible{};
    std::function<void(GameCore::Unit::Instance&, bool embarked, bool was_placed)> embark_changed{};
    std::function<void(PlotCoord, Id)> check_siege{};
    // Arguments are step, player, unit (when applicable), and step-specific
    // civic, promotion, previous plot, originating city ID or points delta. No invalidation of active traversals.
    std::function<void(GrantStep, Id, GameCore::Unit::Instance*, Id)> dispatch{};

    // Bind before creating players. Use FindBoostPlayer for BoostWorld::player.
    GameCore::Boost::Manager* boost_manager = nullptr;
    // When bound, allocate on first access and retain the view for the unit's lifetime.
    std::function<GameCore::Unit::Experience&(GameCore::Unit::Instance&)> experience{};
    [[nodiscard]] GameCore::Unit::Experience& GetExperience(GameCore::Unit::Instance&) const;
    std::function<void(const GameCore::Unit::Instance&)> report_great_person{}; // 0x9c3482f5
    FormationCommands::State* formations = nullptr;
    // Hero class unit hashes in definition order.
    std::vector<Hash> hero_types{};
    GameCore::Game::HeroesManager* hero_manager = nullptr;
    std::size_t feature_count = 0;
    std::size_t person_class_count = 0;
    const Eras::Speed* duration_speed = nullptr;
    const UnitOperations::Definitions* operation_definitions = nullptr;
    std::vector<std::pair<Hash, bool>> operation_overrides{};
    std::vector<UnitUpgrade::Ability> abilities{};
    std::map<Id, std::vector<Hash>> unit_tags{};
    [[nodiscard]] Id AbilityIndex(Hash key) const;
    [[nodiscard]] bool CanHaveAbility(const GameCore::Unit::Instance&, Id index) const;
    void AddInitialAbilities(GameCore::Unit::Instance&);
    void ResetUnit(GameCore::Unit::Instance&);
    [[nodiscard]] Id GetUnitBaseLifespan(Id type) const;
    [[nodiscard]] bool AreSameOrReplacement(Id first, Id second) const;
    std::function<void(UnitComponent, GameCore::Unit::Instance&)> component{};
    // Nullopt means no defender, otherwise the selected defender's embarkation.
    std::function<std::optional<bool>(const GameCore::Unit::Instance&, PlotCoord, Hash)> defender{};
    const GameCore::Barbarian::Manager* barbarians = nullptr;
    bool clans_active = false;
    PlacementEffects placement{};
    // Observe component construction before gameplay initialization.
    std::function<void(UnitComponent, GameCore::Unit::Instance&)> construct_component{};
    const GameEffects::Validation* unit_validation = nullptr;
    std::weak_ptr<Simulation::Modifiers::UnitServices> unit_services{};
    [[nodiscard]] std::optional<Research::BoostPlayer> FindBoostPlayer(Id owner);
    GrantPlayer& State(Id owner);
    [[nodiscard]] const UnitType* At(Hash index) const;
    [[nodiscard]] const UnitType* Find(const char* name) const;
    [[nodiscard]] Hash size() const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] Id FindIndex(Hash key) const;
    [[nodiscard]] Id FindIndex(const char* name) const;
    [[nodiscard]] const UnitType* FindUnitDefinition(Hash key) const;
    [[nodiscard]] Id AdjustForGameSpeed(Id value) const;
    void GrantYield(Id owner, Id yield, Id amount_q8, const PlotYield::YieldTypes& indices);
    void BoostCivics(Id owner);
    void BoostTechs(Id owner);
    void SetAllTechsByPreviousEra(Id owner, Id era);
    void SetAllCivicsByPreviousEra(Id owner, Id era);
    [[nodiscard]] bool HasPrerequisites(Id owner, const UnitType& type);
    [[nodiscard]] Id GetNextUpgrade(Id owner, const UnitType& type);
    [[nodiscard]] Id GetNextUpgrade(Id owner, Id type);
    [[nodiscard]] bool CheckForUnitUpgradeCycle(Id owner, const UnitType& type);
    [[nodiscard]] Id GetAvailableUpgrade(Id owner, const UnitType& type);
    [[nodiscard]] static bool AreSameFormationClass(const UnitType* a, const UnitType* b);
    [[nodiscard]] bool AreTheSameType(Id a, Id b) const;
    [[nodiscard]] bool AreUnitsOfSameType(const GameCore::Unit::Instance&, const GameCore::Unit::Instance&, bool) const;
    [[nodiscard]] static bool GetInvalidTerrain(const Simulation::Movement::Unit&, Id terrain);
    static void SetInvalidTerrain(Simulation::Movement::Unit&, Id terrain);
    [[nodiscard]] const GameCore::Map::IInstance::Plot* FindAlternateLocation(const GameCore::Unit::Instance&, PlotCoord, Id range,
                                                         bool skip_center, LocationFilter filter = {}) const;
    [[nodiscard]] Id IsValidLocation(const GameCore::Unit::Instance&, PlotCoord, Hash flags,
                                     PlotCoord* result, Id range, LocationFilter filter = {}) const;
    Id Set(GameCore::Unit::Instance&, PlotCoord, Hash options, Hash validation = 0);
    Id Set(GameCore::Unit::Instance&, Id x, Id y, Hash options, Hash validation);
    static Id GetTotalWeight(std::span<const WeightedChoice> choices);
    Id ChooseByWeight(std::span<const WeightedChoice> choices);
    Id GetNextCitizenNameIndex(Id owner, Id source);
    [[nodiscard]] std::vector<Id> GetUnitBasePromotions(Id owner, Id type);
    void AssignBasePromotionsToUnits(Id owner);
    void AssignBasePromotions(GameCore::Unit::Instance*);
    bool InitializeUnit(GameCore::Unit::Instance&, bool starts_levied = false, bool scratch = false);
    void CreateFormation(GameCore::Unit::Instance&);
    GameCore::Unit::Instance* Create(Id owner, Hash hash, Hash city = none, UnitParameters params = {});
    GameCore::Unit::Instance* InitUnit(Id owner, PlotCoord location, Hash hash, Hash city = none);
    GameCore::Unit::Instance* InitUnit(Id owner, Id type, PlotCoord location);
    GameCore::Unit::Instance* InitUnitByName(Id owner, const char* name, PlotCoord location);
    void InitializeStartingState(Id owner);
    [[nodiscard]] Id ConfiguredEra() const;

private:
    friend struct GameCore::Unit::Instance;
    [[nodiscard]] const UnitType* Definition(Id index) const;
    [[nodiscard]] bool Conflict(const GameCore::Unit::Instance&, PlotCoord, Id layer) const;
    void Signal(GrantStep step, Id owner, GameCore::Unit::Instance* unit = nullptr, Id value = -1);

};

} // namespace Simulation::Initialization
