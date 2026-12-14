#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Reporting/Event/Units.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Configuration/Player/SlotOrder.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <deque>
#include <string>

namespace GameCore::Unit { struct Experience; }
namespace GameCore::Barbarian { struct Manager; }
namespace GameCore::Game { struct HeroesManager; }
namespace Simulation::FormationCommands { struct State; }
namespace GameCore::Player { struct Stats; }
namespace Simulation::PlotYield { struct YieldTypes; }
namespace Simulation::Eras { struct Speed; }
namespace Simulation::UnitUpgrade {
using Initialization::Id;
using Initialization::Hash;

struct Ability {
    bool permanent = false, all_units = false, all_combat_units = false;
    std::set<Hash> tags{};
    bool inactive = false;
    Hash hash = UINT32_MAX;
};

struct Veteran {
    Id discount = 0;
    std::vector<Id> abilities{};
    [[nodiscard]] Id GetUpgradeDiscount() const;
    [[nodiscard]] std::vector<Id> GetAbilities() const;
    [[nodiscard]] bool HasAbility(Id index) const;
};

} // namespace Simulation::UnitUpgrade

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

struct UnitType {
    Hash hash = none, formation_class = none;
    Id domain = 2, layer = 0;
    Id base_moves = 0, combat = 0, ranged = 0, bombard = 0;
    Id sight = 0, range = 0, build_charges = 0, park_charges = 0;
    Id disaster_charges = 0, action_charges = 0, initial_level = 1;
    bool trader = false, spy = false, archaeologist = false;
    bool zoc = false, capture = false, attack = false;
    Id tech = -1, civic = -1;
    std::vector<Id> upgrades{};
    Id religious_strength = 0, spread_charges = 0, religious_heal_charges = 0, religion_evict_percent = 0;
    bool class_all_eras = false;
    std::string promotion_class{};
    bool religious_all = false; // CLASS_RELIGIOUS_ALL tag
    bool team_visibility = false;
    std::optional<Id> base_lifespan{}; // unscaled property 0xb16c65f9
    std::vector<Id> replaced_by{}; // resolved direct replacement references
    bool wmd_capable = false;
    [[nodiscard]] bool IsMakeTradeRoute() const;
};

struct UnitParameters {
    Hash id = none, formation = none;
    bool do_not_name = false, starts_levied = false;
};

}

namespace GameCore::Map { struct UnitContainer; }

namespace GameCore {

struct LayeredPlotCoord {
    Simulation::PlotCoord location;
    Simulation::Initialization::Hash layer;
    // Linux XP2 RVA 0x2807b20
    LayeredPlotCoord(const LayeredPlotCoord&) = default;
    LayeredPlotCoord(const Simulation::PlotCoord&, Simulation::Initialization::Hash layer);
    [[nodiscard]] Simulation::Initialization::Hash GetLayerID() const;
};

} // namespace GameCore

namespace Simulation::Initialization {

// Read-only view of the unit's three Great Person fields.
struct GreatPerson {
    const Id& individual;
    const Id& person_class;
    const Id& charges;
    [[nodiscard]] bool IsGreatPerson() const;
};

struct EditableGreatPerson {
    Id& individual;
    Id& person_class;
    Id& charges;
};

}

namespace GameEffects { struct Validation; }

namespace GameCore::Unit {

struct Instance {
    Simulation::Initialization::Id owner, type;
    Simulation::Movement::Id id;
    Simulation::Initialization::Id layer = -1, military_formation = -1;
    Simulation::Initialization::Id sight = 0, range = 0, build_charges = 0, park_charges = 0;
    Simulation::Initialization::Id disaster_charges = 0, action_charges = 0, citizen_name = -1;
    Simulation::Initialization::Id stored_promotions = 0;
    Archaeology archaeology{id, Simulation::Initialization::none, -1, -1, -1, false};
    bool levied = false;
    bool zoc = false;
    std::set<Simulation::Initialization::Id> promotions{};
    Simulation::SkipTurn::Operations operations{};
    Simulation::Combat::MeleeUnit health{.owner = owner, .id = id};
    bool processed_turn = false;
    Religion religion{};
    Simulation::Initialization::Id great_person_individual = -1, great_person_class = -1, great_person_charges = 0;

    std::optional<std::uint64_t> archive_id{};
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    void PostAutoArchiveCreate(Simulation::Initialization::StartingGrants&);
    Trade trade{{owner, id}};
    [[nodiscard]] const Trade& GetTrade() const;
    [[nodiscard]] Archaeology& EditArchaeology();
    [[nodiscard]] Simulation::SkipTurn::Operations& EditEspionage();
    [[nodiscard]] Trade& EditTrade();
    [[nodiscard]] Simulation::Combat::MeleeUnit& EditCombatModifiers();
    [[nodiscard]] HealthModifiers& EditHealthModifiers();
    [[nodiscard]] MovementModifiers& EditMovementModifiers(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] GameCore::Formation::Instance* EditFormation(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] Simulation::Initialization::EditableGreatPerson EditGreatPerson();
    Simulation::Initialization::Id barbarian_tribe = -1;
    Simulation::UnitSight::State vision{};
    // Optional unit properties 0xa61b2d8c and 0x22d3a66a for individual levies.
    std::optional<Simulation::Initialization::Id> levy_start{}, levy_duration{};

    bool attack_after_moving = false;
    Simulation::Initialization::Id hero_class = -1, hero_ranged_modifier = 0;
    GameCore::Player::ComponentID hero_origin{};
    std::optional<Simulation::Initialization::Id> lifespan{}; // property 0xb16c65f9
    Simulation::Initialization::Id barbarian_target = -1;
    bool dominant_on_conquer = false;
    Simulation::PlotYield::PropertyMap properties{};
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties();

    // The collection index identifies the retained definition. Resolve it against
    // the same roster even if the host has moved its definition storage.
    bool InitializeInstance(const Simulation::Initialization::StartingGrants&, Simulation::Initialization::Hash key);
    bool InitializeCommon(const Simulation::Initialization::StartingGrants&, Simulation::Initialization::Hash key, Simulation::Movement::Unit&);
    void InitializeDomain(const Simulation::Initialization::StartingGrants&, Simulation::Movement::Unit&) const;
    void InitializeDefinition(const Simulation::Initialization::StartingGrants&, Simulation::Initialization::Hash key);
    void InitializePostLoad(const Simulation::Initialization::StartingGrants&);
    bool RestoreVisibility(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] const Simulation::Initialization::UnitType* GetDefinition(const Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] Simulation::Initialization::Id GetType() const;
    int GetFormationID(const Simulation::Initialization::StartingGrants& grants) const;
    [[nodiscard]] Simulation::Initialization::Hash GetID() const;
    [[nodiscard]] Simulation::Initialization::Id GetOwner() const;
    [[nodiscard]] bool HasProcessedTurn() const;
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] Simulation::Initialization::Id GetX() const;
    [[nodiscard]] Simulation::Initialization::Id GetY() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPlot(const GameCore::Map::IInstance&) const;
    [[nodiscard]] Simulation::Initialization::Id GetLocationLayer(const GameCore::Map::UnitContainer&) const;
    [[nodiscard]] GameCore::LayeredPlotCoord GetLayeredLocation(const GameCore::Map::UnitContainer&) const;
    [[nodiscard]] const std::vector<GameCore::Unit::Operations::Node>& GetOperationQueue() const;
    [[nodiscard]] const Religion& GetReligion() const;
    [[nodiscard]] Simulation::Initialization::Id GetDisasterCharges() const;
    void SetActionCharges(Simulation::Initialization::Id count);
    void SetExertsZOC(bool value);
    void SetCanAttackAfterMoving(bool value);
    void SetBarbarianTargetPlayer(Simulation::Initialization::Id player);
    void SetDominantOnConquer(bool value);
    [[nodiscard]] bool IsDominantOnConquer() const;
    void ChangeAttackRange(Simulation::Initialization::Id delta);
    void ChangeEraStrengthModifier(int delta);
    // The mission index is stored on the unit's live operations component.
    [[nodiscard]] const Simulation::SkipTurn::Operations& GetEspionage() const;
    [[nodiscard]] bool IsHuman(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsBarbarian(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] Simulation::Initialization::Id GetBarbarianTribeIndex() const;
    [[nodiscard]] Simulation::Initialization::Id GetSightRange() const;
    [[nodiscard]] bool CanSeeThroughFeatures() const;
    [[nodiscard]] bool CanSeeThroughTerrain() const;
    [[nodiscard]] const std::vector<GameCore::Unit::Sight::PlotEntry>& GetSightPlots() const;
    [[nodiscard]] bool IsGreatPerson() const;
    [[nodiscard]] Simulation::Initialization::GreatPerson GetGreatPerson() const;
    [[nodiscard]] const Archaeology& GetArchaeology() const;
    [[nodiscard]] Simulation::Initialization::Id GetActionCharges() const;
    [[nodiscard]] Simulation::Initialization::Id GetGreatPersonActionCharges() const;
    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;

    Simulation::Initialization::Id direction = -1, ai_type = -1;
    GameCore::AI::Planning::Instance* ai_planner = nullptr; // non-owning
    void SetAiPlanner(GameCore::AI::Planning::Instance*);
    [[nodiscard]] const Simulation::Combat::MeleeUnit& GetCombatModifiers() const;
    [[nodiscard]] const Simulation::UnitSight::State& GetSightModifiers() const;
    void ResetGreatPerson();
    void InitializeGreatPerson();
    Simulation::UnitUpgrade::Veteran veteran{};
    std::vector<Simulation::Initialization::Id> points_per_kill{}, points_per_strength{};
    std::map<Simulation::Initialization::Hash, std::uint8_t> bypass_classes{}, wall_attack_classes{};
    std::optional<Simulation::UnitOperations::Disabled> disabled_operations{};

    // Saved by the unit stream separately from the planner pointer.
    Simulation::Initialization::Hash controller = Simulation::Initialization::none;
    Simulation::PlotCoord goal{-9999, -9999};
    Simulation::Initialization::Id air_slot_modifier = 0;
    bool religious_heal_after_action = false;
    bool ignore_resource_maintenance = false, hidden_visibility_forfeited = false;
    bool hidden_before_forfeit = false;
    std::string veteran_name{};
    // A serialized formation ID can outlive its resolved link during load.
    std::optional<Simulation::Initialization::Hash> unresolved_formation{};
    std::vector<Simulation::Initialization::Hash> bypass_order{}, wall_attack_order{};

    // The header is configured at construction, before the ID is assigned.
    struct Archive {
        std::uint8_t priority = 0;
        bool full_payload_delta_union = false;
        void (*formation_changed)(Instance&, Simulation::Initialization::StartingGrants&, Simulation::Initialization::Hash) = nullptr;
    } archive{};

public:
    unsigned GetAiController() const;
    void SetAiController(unsigned value);
    const GameCore::AI::Planning::Instance * GetAiPlanner() const;
    // XP2 declaration 0x265ae30
    const GameCore::Unit::Hero & GetHero() const;
    // XP2 declaration 0x265ae50
    GameCore::Unit::Hero & EditHero();
    bool IsHero() const;
    void SetAiGoal(const GameCore::PlotCoord & goal);
    GameCore::PlotCoord GetAiGoal() const;
    // XP2 declaration 0x2805b90
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c26a70
    void Destruct();
    // XP2 declaration 0x2c26a90
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2c26aa0
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2c27370
    void SetImmobile(bool bValue);
    void ChangeDisasterCharges(int change, Simulation::SkipTurn::Effects* reports = nullptr);
    const char * GetName() const;
    int GetNoDefensiveBonusCount() const;
    void ChangeUpgradeDiscount(int iDiscount);
    [[nodiscard]] Simulation::Initialization::Id GetAbilityCount(const Simulation::Initialization::StartingGrants&, Simulation::Initialization::Id ability) const;
    // XP2 declaration 0x2c29880
    bool RestoreVisualState();
};

} // namespace GameCore::Unit

namespace Simulation::Initialization {

struct BasePromotion {
    Id type, promotion, count;
};

struct CitizenName {
    bool female, modern;
};

struct WeightedChoice {
    Id index, weight;
};

struct UnitManager;

struct GrantPlayer {
    GameCore::Player::Treasury treasury;
    GameCore::Player::Religion religion;
    GameCore::Player::Techs techs;
    GameCore::Player::Culture culture;
    Policies::PlayerPolicies policies;
    Research::ResearchEffects research_effects{};
    Policies::Observer policy_observer{};
    Simulation::Movement::Player movement{};
    ComponentSlots unit_slots{};
    using List = std::map<Simulation::Movement::Id, GameCore::Unit::Instance, SlotOrder>;
    List units{};
    std::vector<Id> build_units{};
    std::vector<BasePromotion> base_promotions{};
    std::vector<CitizenName> names{};
    std::vector<std::int16_t> name_counts{};
    std::map<Hash, std::map<Hash, Hash>> on_district{};
    Id max_melee = 0, max_ranged = 0, other_diplo_vp_q8 = 0;
    std::uint32_t peak_units = 0;
    std::map<Id, Id> modified_goody{};
    Id dispersal_healing = 0;
    // Indexed by non-naval domain and corps rank respectively.
    Id formation_strength[2][2]{};
    GameCore::Player::Stats* statistics = nullptr;
    bool no_settling = false;
    Id embarked_modifier = 0, upgrade_cost_q8 = 0, album_sales_modifier = 0;
    std::vector<Id> extra_build_by_type{}, wall_attack_by_class{};
    // Borrowed for slot construction and teardown, including stream loads.
    StartingGrants* grants = nullptr;
    UnitManager* unit_manager = nullptr; // Optional borrowed manager for the player lifetime.

    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] Hash GetPeakUnits() const;
    [[nodiscard]] Id GetNumUnitsOfType(Id type) const;
    Hash GetUnitIDs(std::vector<Hash>& out) const;
    void SetSettlingDisabled(bool value);
    [[nodiscard]] bool IsSettlingDisabled() const;
    void ChangeEmbarkedMovementModifier(Id delta);
    [[nodiscard]] Id GetEmbarkedMovementModifier() const;
    void ChangeRockBandAlbumSalesModifier(Id delta);
    [[nodiscard]] Id GetRockBandAlbumSalesModifier() const;
    void ChangeUpgradeCostModifier(Id percent);
    [[nodiscard]] Id GetUpgradeCostModifier() const;
    [[nodiscard]] int GetExtraBuildCharges(GameCore::UnitTypes type) const;
    void ChangeExtraBuildCharges(Id type, Id delta);
    void ChangeEnableWallAttackWholeGamePromotionClass(Id promotion_class, Id delta);

    void SetModifiedArmyCorpsStrength(bool non_naval, bool corps, Id delta);
    void RefreshFormationStrength(GameCore::Unit::Instance&) const;
    [[nodiscard]] Id GetModifiedArmyCorpsStrength(bool non_naval, bool corps) const;
    [[nodiscard]] bool HasBasePromotion(Id type, Id promotion) const;
    // Address order of the XP2 stack temporary relative to vector storage.
    // Keep the simulator independent of the allocator and ASLR of the current host.
    enum class PromotionCopyLocation { above_storage, below_storage };
    bool ChangeBasePromotionCount(Id type, Id promotion, Id delta,
        PromotionCopyLocation location = PromotionCopyLocation::above_storage);
    [[nodiscard]] Id GetModifiedGoody(Id improvement) const;
    [[nodiscard]] Id GetHealingFromDispersal() const;

    [[nodiscard]] static bool MatchesType(const GameCore::Unit::Instance&, Id type);
    [[nodiscard]] const GameCore::Unit::Instance* Find(Id type) const;
    // Recycled container operations only. No placement, signals or promotion work.
    void ConstructUnitSlots();
    void DestroyUnitSlots();
    void ReleaseUnitSlots();
    [[nodiscard]] Hash UnitCapacity() const;
    [[nodiscard]] GameCore::Unit::Instance* FindUnitSlot(Hash id);
    [[nodiscard]] GameCore::Unit::Instance* AddUnitSlot();
    [[nodiscard]] GameCore::Unit::Instance* AddUnitSlotAt(Hash id);
    List::iterator RemoveUnitSlot(Hash id);
    List::iterator RemoveUnitSlot(List::iterator);
    [[nodiscard]] GameCore::Unit::Instance* FindByID(Simulation::Movement::Id id);
    [[nodiscard]] GameCore::Unit::Instance* CreateAt(Simulation::Movement::Id id);
    [[nodiscard]] Id GetBuildUnit(Id type) const;
    void ChangeAddOnDistrictFounding(Hash district, Hash unit, Id delta);
    [[nodiscard]] const std::map<Hash, Hash>* GetAddOnDistrictFounding(Hash district, Hash* matched,
        std::optional<Hash> replaces = {}) const;
    void UpdateMaxMeleeStrengthTrained(Id value);
    void UpdateMaxRangedStrengthTrained(Id value);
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

struct Occupant {
    Id owner;
    Simulation::Movement::Id id;
    bool operator==(const Occupant&) const = default;
};

Occupant* FindOccupant(std::vector<Occupant>&, Occupant);
const Occupant* FindOccupant(const std::vector<Occupant>&, Occupant);
bool RemoveOccupant(std::vector<Occupant>&, Occupant);

}

namespace GameCore::Map {

struct SparseComponentIDGridEntry {
    Simulation::Initialization::Id id;
    Simulation::Initialization::Hash width, height, grid_size;
    SparseComponentIDGridEntry(Simulation::Initialization::Id layer, Simulation::Initialization::Hash columns, Simulation::Initialization::Hash rows);
    [[nodiscard]] Simulation::Initialization::Hash GetGridSize() const;
    std::map<Simulation::Initialization::Hash, std::vector<Simulation::Initialization::Occupant>> plots{};
    Simulation::Initialization::Hash allocations = 0;

    [[nodiscard]] Simulation::Initialization::Id GetID() const;
    [[nodiscard]] const SparseComponentIDGridEntry* GetGrid() const;
    void Destroy();
    [[nodiscard]] Simulation::Initialization::Hash GetAllocationCount() const;
    [[nodiscard]] Simulation::Initialization::Hash GetWidth() const;
    [[nodiscard]] Simulation::Initialization::Hash GetHeight() const;
    [[nodiscard]] bool Contains(Simulation::Initialization::Occupant, Simulation::Initialization::Id x, Simulation::Initialization::Id y) const;
    void Clear(Simulation::Initialization::Id x, Simulation::Initialization::Id y);
    void Clear();

    [[nodiscard]] const std::vector<Simulation::Initialization::Occupant>* Get(Simulation::Initialization::Hash index) const;
    [[nodiscard]] const std::vector<Simulation::Initialization::Occupant>* Get(Simulation::PlotCoord) const;
    bool Add(Simulation::Initialization::Occupant, Simulation::Initialization::Hash index);
    bool Add(Simulation::Initialization::Occupant, Simulation::PlotCoord);
    bool Remove(Simulation::Initialization::Occupant, Simulation::PlotCoord);

public:
    // XP2 declaration 0x2a4f050
    static void Construct(unsigned int uiID, GameCore::Map::SparseComponentIDGrid * pkGrid);
};

struct UnitContainer {
    UnitContainer();
    std::deque<SparseComponentIDGridEntry> layers{};
    Simulation::Initialization::Hash width = 0, height = 0;
    void Initialize(Simulation::Initialization::Hash columns, Simulation::Initialization::Hash rows);
    void Uninitialize();
    void Clear();
    void DestroyLayers();
    [[nodiscard]] Simulation::Initialization::Id GetLayerIDIndex(Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetLayerIndexID(Simulation::Initialization::Id index) const;
    SparseComponentIDGridEntry* FindLayer(Simulation::Initialization::Id layer);
    [[nodiscard]] const SparseComponentIDGridEntry* FindLayer(Simulation::Initialization::Id layer) const;
    [[nodiscard]] bool IsUnitAt(Simulation::Initialization::Occupant, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitLayerID(Simulation::Initialization::Occupant, Simulation::Initialization::Id x, Simulation::Initialization::Id y) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(Simulation::Initialization::Id x, Simulation::Initialization::Id y, const SparseComponentIDGridEntry*) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(Simulation::PlotCoord, const SparseComponentIDGridEntry*) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(Simulation::PlotCoord) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(const GameCore::LayeredPlotCoord&) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCount(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCount(Simulation::PlotCoord, Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCount(Simulation::Initialization::Id x, Simulation::Initialization::Id y) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCount(Simulation::PlotCoord) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCountByIndex(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id index) const;
    [[nodiscard]] Simulation::Initialization::Id GetUnitCountByIndex(Simulation::PlotCoord, Simulation::Initialization::Id index) const;
    SparseComponentIDGridEntry& AddLayer(Simulation::Initialization::Id layer, const IInstance& map);
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnits(Simulation::PlotCoord, Simulation::Initialization::Id layer) const;
    [[nodiscard]] Simulation::Initialization::Id GetLayerCount() const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnitsByIndex(Simulation::PlotCoord, Simulation::Initialization::Id index) const;
    [[nodiscard]] std::span<const Simulation::Initialization::Occupant> GetUnitsByIndex(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id index) const;
    void AddUnit(Simulation::Initialization::Occupant, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer, const IInstance& map);
    Simulation::Initialization::Id RemoveUnit(Simulation::Initialization::Occupant, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer);
    void AddUnit(Simulation::Initialization::Occupant, Simulation::PlotCoord, Simulation::Initialization::Id layer, const IInstance& map);
    Simulation::Initialization::Id RemoveUnit(Simulation::Initialization::Occupant, Simulation::PlotCoord, Simulation::Initialization::Id layer);

public:
    // XP2 declaration 0x2a4e240
    void Destruct();
    // XP2 declaration 0x2a4e2d0
    static void Construct(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4e350
    GameCore::Map::UnitContainer & Assign(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4ebe0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map

namespace Simulation::Initialization {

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
    std::function<GameCore::Player::ComponentID(Occupant)> parent{};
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
    std::function<void(GameCore::Unit::Instance&, Id, bool)> ability_signal{};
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
    // External espionage and rock band components attach before gameplay initialization.
    std::function<void(UnitComponent, GameCore::Unit::Instance&)> construct_component{};
    const GameEffects::Validation* unit_validation = nullptr;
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

private:
    friend struct GameCore::Unit::Instance;
    [[nodiscard]] const UnitType* Definition(Id index) const;
    [[nodiscard]] Id ConfiguredEra() const;
    [[nodiscard]] bool Conflict(const GameCore::Unit::Instance&, PlotCoord, Id layer) const;
    void Signal(GrantStep step, Id owner, GameCore::Unit::Instance* unit = nullptr, Id value = -1);

};

} // namespace Simulation::Initialization
