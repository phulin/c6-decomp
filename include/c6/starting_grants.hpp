#pragma once

#include "c6/blocking.hpp"
#include "c6/initialization.hpp"
#include "c6/policies.hpp"
#include "c6/player_operations.hpp"
#include "c6/religion.hpp"
#include "c6/religious_units.hpp"
#include "c6/research_init.hpp"
#include "c6/slot_order.hpp"
#include "c6/treasury.hpp"
#include "c6/trade_unit.hpp"
#include "c6/unit_sight.hpp"
#include "c6/unit_operations.hpp"

#include <deque>
#include <string>

namespace c6 { struct UnitExperience; struct BarbarianManager; }
namespace c6::heroes { struct Manager; }
namespace c6::formation_commands { struct State; }
namespace c6::stats { struct Stats; }
namespace c6::plot_yield { struct YieldTypes; }

namespace c6::eras { struct Speed; }
namespace c6::unit_upgrade {
using initialization::Id;
using initialization::Hash;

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

} // namespace c6::unit_upgrade

namespace c6::initialization {

[[nodiscard]] Hash MakeHash(const char* name);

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
    [[nodiscard]] bool IsMakeTradeRoute() const;
};

struct UnitParameters {
    Hash id = none, formation = none;
    bool do_not_name = false, starts_levied = false;
};

struct UnitContainer;

struct LayeredPlotCoord {
    PlotCoord location;
    Hash layer;
    LayeredPlotCoord(const PlotCoord&, Hash layer);

#if 0 // XP2 scaffold
// GameCore::LayeredPlotCoord
public:
    // No separate body
    LayeredPlotCoord();
    // No separate body
    LayeredPlotCoord(int, int);
    // No separate body
    LayeredPlotCoord(const FGXInt2 &);
    // No separate body
    LayeredPlotCoord(const GameCore::PlotCoord &);
    // No separate body
    LayeredPlotCoord(int, int, uint);
    // No separate body
    LayeredPlotCoord(const FGXInt2 &, uint);
    // XP2 declaration 0x2807b20
    LayeredPlotCoord(const GameCore::LayeredPlotCoord & rhs);
    // XP2 declaration 0x2beef60  stock game-access
    uint GetLayerID() const;
    // No separate body
    bool HasValidLayerID() const;
#endif // XP2 scaffold
};

// Read-only view of the unit's three Great Person fields.
struct GreatPerson {
    const Id& individual;
    const Id& person_class;
    const Id& charges;
    [[nodiscard]] bool IsGreatPerson() const;
};

struct UnitValidation;

struct StartingUnit {
    Id owner, type;
    movement::Id id;
    Id layer = -1, military_formation = -1;
    Id sight = 0, range = 0, build_charges = 0, park_charges = 0;
    Id disaster_charges = 0, action_charges = 0, citizen_name = -1;
    Id stored_promotions = 0;
    player_operations::Archaeology archaeology{id, none, -1, -1, -1, false};
    bool levied = false;
    bool zoc = false;
    std::set<Id> promotions{};
    skip_turn::Operations operations{};
    combat::MeleeUnit health{.owner = owner, .id = id};
    bool processed_turn = false;
    religious_units::UnitReligion religion{};
    Id great_person_individual = -1, great_person_class = -1, great_person_charges = 0;

    std::optional<std::uint64_t> archive_id{};
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    void PostAutoArchiveCreate(StartingGrants&);
    trade::Unit trade{{owner, id}};
    [[nodiscard]] const trade::Unit& GetTrade() const;
    Id barbarian_tribe = -1;
    unit_sight::State vision{};
    // Optional unit properties 0xa61b2d8c and 0x22d3a66a for individual levies.
    std::optional<Id> levy_start{}, levy_duration{};

    bool attack_after_moving = false;
    Id hero_class = -1, hero_ranged_modifier = 0;
    NotificationTarget hero_origin{};
    std::optional<Id> lifespan{}; // property 0xb16c65f9
    Id barbarian_target = -1;
    bool dominant_on_conquer = false;
    plot_yield::PropertyMap properties{};
    [[nodiscard]] const plot_yield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] plot_yield::PropertyMap& EditDynamicProperties();

    // The collection index identifies the retained definition. Resolve it against
    // the same roster even if the host has moved its definition storage.
    bool InitializeInstance(const StartingGrants&, Hash key);
    bool InitializeCommon(const StartingGrants&, Hash key, movement::Unit&);
    void InitializeDomain(const StartingGrants&, movement::Unit&) const;
    void InitializeDefinition(const StartingGrants&, Hash key);
    void InitializePostLoad(const StartingGrants&);
    [[nodiscard]] const UnitType* GetDefinition(const StartingGrants&) const;
    [[nodiscard]] Id GetType() const;
    [[nodiscard]] Hash GetID() const;
    [[nodiscard]] Id GetOwner() const;
    [[nodiscard]] bool HasProcessedTurn() const;
    [[nodiscard]] const PlotCoord& GetLocation() const;
    [[nodiscard]] Id GetX() const;
    [[nodiscard]] Id GetY() const;
    [[nodiscard]] const Map::Plot* GetPlot(const Map&) const;
    [[nodiscard]] Id GetLocationLayer(const UnitContainer&) const;
    [[nodiscard]] LayeredPlotCoord GetLayeredLocation(const UnitContainer&) const;
    [[nodiscard]] const std::vector<skip_turn::Node>& GetOperationQueue() const;
    [[nodiscard]] const religious_units::UnitReligion& GetReligion() const;
    [[nodiscard]] Id GetDisasterCharges() const;
    void SetActionCharges(Id count);
    void SetExertsZOC(bool value);
    void SetCanAttackAfterMoving(bool value);
    void SetBarbarianTargetPlayer(Id player);
    void SetDominantOnConquer(bool value);
    [[nodiscard]] bool IsDominantOnConquer() const;
    void ChangeAttackRange(Id delta);
    // The mission index is stored on the unit's live operations component.
    [[nodiscard]] const skip_turn::Operations& GetEspionage() const;
    [[nodiscard]] bool IsHuman(const Initializer&) const;
    [[nodiscard]] bool IsBarbarian(const Initializer&) const;
    [[nodiscard]] Id GetBarbarianTribeIndex() const;
    [[nodiscard]] Id GetSightRange() const;
    [[nodiscard]] bool CanSeeThroughFeatures() const;
    [[nodiscard]] bool CanSeeThroughTerrain() const;
    [[nodiscard]] const std::vector<unit_sight::PlotEntry>& GetSightPlots() const;
    [[nodiscard]] bool IsGreatPerson() const;
    [[nodiscard]] GreatPerson GetGreatPerson() const;
    [[nodiscard]] const player_operations::Archaeology& GetArchaeology() const;
    [[nodiscard]] Id GetActionCharges() const;
    [[nodiscard]] Id GetGreatPersonActionCharges() const;
    mutable std::shared_ptr<modifiers::ModifierObject> modifier{};
    [[nodiscard]] std::shared_ptr<modifiers::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<modifiers::ModifierObject>) const;

    Id direction = -1, ai_type = -1;
    const void* ai_planner = nullptr; // opaque, non-owning
    void SetAiPlanner(const void*);
    [[nodiscard]] const combat::MeleeUnit& GetCombatModifiers() const;
    [[nodiscard]] const unit_sight::State& GetSightModifiers() const;
    void ResetGreatPerson();
    void InitializeGreatPerson();
    unit_upgrade::Veteran veteran{};
    std::vector<Id> points_per_kill{}, points_per_strength{};
    std::map<Hash, std::uint8_t> bypass_classes{}, wall_attack_classes{};
    std::optional<unit_operations::Disabled> disabled_operations{};

    // Saved by the unit stream separately from the planner pointer.
    Hash controller = none;
    PlotCoord goal{-9999, -9999};
    Id air_slot_modifier = 0;
    bool religious_heal_after_action = false;
    bool ignore_resource_maintenance = false, hidden_visibility_forfeited = false;
    bool hidden_before_forfeit = false;
    std::string veteran_name{};
    // A serialized formation ID can outlive its resolved link during load.
    std::optional<Hash> unresolved_formation{};
    std::vector<Hash> bypass_order{}, wall_attack_order{};

    // The header is configured at construction, before the ID is assigned.
    struct Archive {
        std::uint8_t priority = 0;
        bool full_payload_delta_union = false;
        void (*formation_changed)(StartingUnit&, StartingGrants&, Hash) = nullptr;
    } archive{};

#if 0 // XP2 scaffold
// GameCore::Unit::Instance
public:
    // XP2 declaration 0x2c26a70
    virtual ~StartingUnit();  // virtual slot 0
    // XP2 declaration 0x2c26a90
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2c26aa0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x1fe4f00
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x26d75c0
    GameCore::PlotCoord GetAiGoal() const;
    // XP2 declaration 0x26d74f0
    void SetAiGoal(const GameCore::PlotCoord & goal);
    // XP2 declaration 0x213ca00
    const GameCore::AI::Planning::Instance * GetAiPlanner() const;
    // XP2 declaration 0x2805b90
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c29880
    bool RestoreVisualState();
    // XP2 declaration 0x2c299b0
    bool RestoreVisibility();
    // XP2 declaration 0x2c27370
    void SetImmobile(bool bValue);
    // No separate body
    Data::VariantMap & EditAttributes();
    // No separate body
    void ChangeAllHealing(int);
    // No separate body
    void ChangeAllHealingReligion(int);
    // XP2 declaration 0x24228b0  stock game-access
    GameCore::Unit::Archaeology & EditArchaeology();
    // XP2 declaration 0x2421030  stock game-access
    GameCore::Unit::Espionage & EditEspionage();
    // XP2 declaration 0x2423180  stock game-access
    GameCore::Unit::Trade & EditTrade();
    // No separate body
    void SetIgnoreTerrainCost(bool);
    // XP2 declaration 0x24224d0  stock game-access
    GameCore::Unit::CombatModifiers & EditCombatModifiers();
    // XP2 declaration 0x2422630  stock game-access
    GameCore::Unit::MovementModifiers & EditMovementModifiers();
    // XP2 declaration 0x2423e60  stock game-access
    GameCore::Unit::HealthModifiers & EditHealthModifiers();
    // No separate body
    GameCore::Unit::HealthReligionModifiers & EditHealthReligionModifiers();
    // XP2 declaration 0x2c28c90
    void ChangeDisasterCharges(int iChange);
    // No separate body
    void SetDisasterCharges(int);
    // No separate body
    int GetAirSlotModifier() const;
    // XP2 declaration 0x2c28e00
    int GetNoDefensiveBonusCount() const;
    // XP2 declaration 0x21a3c00  stock game-access
    GameCore::Formation::Instance * EditFormation();
    // XP2 declaration 0x2c283a0
    int GetFormationID() const;
    // XP2 declaration 0x24227f0
    void ChangeEraStrengthModifier(int iDelta);
    // XP2 declaration 0x2c28d20
    virtual const char * GetName() const;  // virtual slot 6
    // XP2 declaration 0x2c29040
    void ChangeUpgradeDiscount(int iDiscount);
    // XP2 declaration 0x2c295b0
    int GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x24229e0  stock game-access
    GameCore::Unit::GreatPerson & EditGreatPerson();
    // XP2 declaration 0x265af30
    bool IsHero() const;
    // XP2 declaration 0x265ae50
    GameCore::Unit::Hero & EditHero();
    // XP2 declaration 0x265ae30
    const GameCore::Unit::Hero & GetHero() const;
#endif // XP2 scaffold
};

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
    Treasury treasury;
    religion::PlayerReligion religion;
    research::PlayerTechs techs;
    civics::PlayerCulture culture;
    policies::PlayerPolicies policies;
    research::ResearchEffects research_effects{};
    policies::Observer policy_observer{};
    movement::Player movement{};
    ComponentSlots unit_slots{};
    using List = std::map<movement::Id, StartingUnit, SlotOrder>;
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
    stats::Stats* statistics = nullptr;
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
    void ChangeExtraBuildCharges(Id type, Id delta);
    void ChangeEnableWallAttackWholeGamePromotionClass(Id promotion_class, Id delta);

    void SetModifiedArmyCorpsStrength(bool non_naval, bool corps, Id delta);
    void RefreshFormationStrength(StartingUnit&) const;
    [[nodiscard]] Id GetModifiedArmyCorpsStrength(bool non_naval, bool corps) const;
    [[nodiscard]] bool HasBasePromotion(Id type, Id promotion) const;
    bool ChangeBasePromotionCount(Id type, Id promotion, Id delta);
    [[nodiscard]] Id GetModifiedGoody(Id improvement) const;
    [[nodiscard]] Id GetHealingFromDispersal() const;

    [[nodiscard]] static bool MatchesType(const StartingUnit&, Id type);
    [[nodiscard]] const StartingUnit* Find(Id type) const;
    // Recycled container operations only. No placement, signals or promotion work.
    void ConstructUnitSlots();
    void DestroyUnitSlots();
    void ReleaseUnitSlots();
    [[nodiscard]] Hash UnitCapacity() const;
    [[nodiscard]] StartingUnit* FindUnitSlot(Hash id);
    [[nodiscard]] StartingUnit* AddUnitSlot();
    [[nodiscard]] StartingUnit* AddUnitSlotAt(Hash id);
    List::iterator RemoveUnitSlot(Hash id);
    List::iterator RemoveUnitSlot(List::iterator);
    [[nodiscard]] StartingUnit* FindByID(movement::Id id);
    [[nodiscard]] StartingUnit* CreateAt(movement::Id id);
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
    NotificationTarget owning_city{}, district_id{};
};

struct Occupant {
    Id owner;
    movement::Id id;
    bool operator==(const Occupant&) const = default;
};

Occupant* FindOccupant(std::vector<Occupant>&, Occupant);
const Occupant* FindOccupant(const std::vector<Occupant>&, Occupant);
bool RemoveOccupant(std::vector<Occupant>&, Occupant);

struct UnitLayer {
    Id id;
    const Map& map;
    std::map<Hash, std::vector<Occupant>> plots{};
    Hash allocations = 0;

    [[nodiscard]] Id GetID() const;
    [[nodiscard]] const UnitLayer* GetGrid() const;
    void Destroy();
    [[nodiscard]] Hash GetAllocationCount() const;
    [[nodiscard]] Hash GetWidth() const;
    [[nodiscard]] Hash GetHeight() const;
    [[nodiscard]] bool Contains(Occupant, Id x, Id y) const;
    void Clear(Id x, Id y);
    void Clear();

    [[nodiscard]] const std::vector<Occupant>* Get(Hash index) const;
    [[nodiscard]] const std::vector<Occupant>* Get(PlotCoord) const;
    bool Add(Occupant, Hash index);
    bool Add(Occupant, PlotCoord);
    bool Remove(Occupant, PlotCoord);

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGrid
public:
    // XP2 declaration 0x2a4df00
    UnitLayer();
    // XP2 declaration 0x2a4df10  stock constructor
    UnitLayer(uint uiWidth, uint uiHeight, GameCore::Map::ComponentIDFixedVectorAllocator * pkAllocator);
    // XP2 declaration 0x2a4df90
    ~UnitLayer();
    // XP2 declaration 0x2a4ef50
    uint GetGridSize() const;
    // XP2 declaration 0x2a4e0c0
    GameCore::Map::ComponentIDFixedVector * Add(int iX, int iY);
    // XP2 declaration 0x2a4de10
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2a4db70
    void Write(Serialization::OStream & stream) const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGridEntry
public:
    // No separate body
    UnitLayer();
    // XP2 declaration 0x2a4f050
    UnitLayer(uint uiID, GameCore::Map::SparseComponentIDGrid * pkGrid);
#endif // XP2 scaffold
};

struct UnitContainer {
    std::deque<UnitLayer> layers{};
    Hash width = 0, height = 0;
    void Initialize(Hash columns, Hash rows);
    void Uninitialize();
    void Clear();
    void DestroyLayers();
    [[nodiscard]] Id GetLayerIDIndex(Id layer) const;
    [[nodiscard]] Id GetLayerIndexID(Id index) const;
    UnitLayer* FindLayer(Id layer);
    [[nodiscard]] const UnitLayer* FindLayer(Id layer) const;
    [[nodiscard]] bool IsUnitAt(Occupant, Id x, Id y, Id layer) const;
    [[nodiscard]] Id GetUnitLayerID(Occupant, Id x, Id y) const;
    [[nodiscard]] std::span<const Occupant> GetUnits(Id x, Id y, const UnitLayer*) const;
    [[nodiscard]] std::span<const Occupant> GetUnits(PlotCoord, const UnitLayer*) const;
    [[nodiscard]] std::span<const Occupant> GetUnits(PlotCoord) const;
    [[nodiscard]] std::span<const Occupant> GetUnits(const LayeredPlotCoord&) const;
    [[nodiscard]] std::span<const Occupant> GetUnits(Id x, Id y, Id layer) const;
    [[nodiscard]] Id GetUnitCount(Id x, Id y, Id layer) const;
    [[nodiscard]] Id GetUnitCount(PlotCoord, Id layer) const;
    [[nodiscard]] Id GetUnitCount(Id x, Id y) const;
    [[nodiscard]] Id GetUnitCount(PlotCoord) const;
    [[nodiscard]] Id GetUnitCountByIndex(Id x, Id y, Id index) const;
    [[nodiscard]] Id GetUnitCountByIndex(PlotCoord, Id index) const;
    UnitLayer& AddLayer(Id layer, const Map& map);
    [[nodiscard]] std::span<const Occupant> GetUnits(PlotCoord, Id layer) const;
    [[nodiscard]] Id GetLayerCount() const;
    [[nodiscard]] std::span<const Occupant> GetUnitsByIndex(PlotCoord, Id index) const;
    [[nodiscard]] std::span<const Occupant> GetUnitsByIndex(Id x, Id y, Id index) const;
    void AddUnit(Occupant, PlotCoord, Id layer, const Map& map);
    Id RemoveUnit(Occupant, PlotCoord, Id layer);

#if 0 // XP2 scaffold
// GameCore::Map::UnitContainer
public:
    // XP2 declaration 0x2a4e1e0  stock constructor
    UnitContainer();
    // XP2 declaration 0x2a4e240
    ~UnitContainer();
    // XP2 declaration 0x2a4e2d0
    UnitContainer(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4e350
    GameCore::Map::UnitContainer & operator=(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x27f3fa0
    void AddUnit(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation, uint uiLayerID);
    // XP2 declaration 0x27f4010
    uint RemoveUnit(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation, uint uiLayerID);
    // No separate body
    const GameCore::Map::SparseComponentIDGridVector & GetLayers() const;
    // XP2 declaration 0x2a4ebe0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

using LocationFilter = std::function<bool(const Map::Plot*, const StartingUnit*, const UnitType*)>;

enum class UnitComponent { reset, rock_band, hero, archaeology, espionage, set_hero };

struct PlacementReport {
    Hash event;
    PlotCoord location;
    Hash transition = none;
    bool visible = false, was_visible = false;
    Id charges = 0, visibility_state = 0;
    bool first_placement = false, team_visible = false;
    std::optional<NotificationTarget> parent{};
    NotificationTarget target{};
};

struct PlacementEffects {
    std::function<void(const StartingUnit&, const PlacementReport&)> report{};
    std::function<Id(PlotCoord)> revealed_state{};
    std::function<NotificationTarget(Occupant)> parent{};
    std::function<void(NotificationTarget)> city_unit_changed{};
    // Placement rules vtable slots 0x60 and 0x68, followed by the two movement listeners.
    std::function<void(StartingUnit&, PlotCoord)> rule_60{}, rule_68{}, diplomacy{}, units{};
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
    const research::GameTechs& techs;
    const civics::GameCulture& civics;
    const policies::Rules& policies;
    world::Religion& faith;
    religion::FaithEffects& faith_effects;
    movement::Reporter& reports;
    Economic economic{100};
    std::vector<EraGrants> eras{};
    std::vector<UnitType> types{};
    std::size_t terrain_count = 17;
    std::map<Id, GrantPlayer> players{};
    UnitContainer occupants{};
    std::map<Id, std::uint8_t> layer_zero_counts{};
    improvement_entry::Rules* entry = nullptr;
    unit_sight::Manager* unit_sight = nullptr;
    std::function<PlacementPlot(const StartingUnit&, const Map::Plot&)> plot{};
    std::function<PlotCoord(PlotCoord, Id, Id)> closest_water{};
    // Resolved local visibility before removal and after insertion, respectively.
    std::function<bool(const StartingUnit&, PlotCoord, bool arriving)> locally_visible{};
    std::function<void(StartingUnit&, bool embarked, bool was_placed)> embark_changed{};
    std::function<void(PlotCoord, Id)> check_siege{};
    // Arguments are step, player, unit (when applicable), and step-specific
    // civic, promotion, previous plot, originating city ID or points delta. No invalidation of active traversals.
    std::function<void(GrantStep, Id, StartingUnit*, Id)> dispatch{};

    // Bind before creating players. Use FindBoostPlayer for BoostWorld::player.
    research::BoostManager* boost_manager = nullptr;
    // When bound, allocate on first access and retain the view for the unit's lifetime.
    std::function<UnitExperience&(StartingUnit&)> experience{};
    [[nodiscard]] UnitExperience& GetExperience(StartingUnit&) const;
    formation_commands::State* formations = nullptr;
    // Hero class unit hashes in definition order.
    std::vector<Hash> hero_types{};
    heroes::Manager* hero_manager = nullptr;
    std::size_t feature_count = 0;
    std::size_t person_class_count = 0;
    const eras::Speed* duration_speed = nullptr;
    const unit_operations::Definitions* operation_definitions = nullptr;
    std::vector<std::pair<Hash, bool>> operation_overrides{};
    std::vector<unit_upgrade::Ability> abilities{};
    std::map<Id, std::vector<Hash>> unit_tags{};
    std::function<void(StartingUnit&, Id, bool)> ability_signal{};
    [[nodiscard]] bool CanHaveAbility(const StartingUnit&, Id index) const;
    void AddInitialAbilities(StartingUnit&);
    void ResetUnit(StartingUnit&);
    [[nodiscard]] Id GetUnitBaseLifespan(Id type) const;
    [[nodiscard]] bool AreSameOrReplacement(Id first, Id second) const;
    std::function<void(UnitComponent, StartingUnit&)> component{};
    // Nullopt means no defender, otherwise the selected defender's embarkation.
    std::function<std::optional<bool>(const StartingUnit&, PlotCoord, Hash)> defender{};
    const BarbarianManager* barbarians = nullptr;
    bool clans_active = false;
    PlacementEffects placement{};
    // External espionage and rock band components attach before gameplay initialization.
    std::function<void(UnitComponent, StartingUnit&)> construct_component{};
    const UnitValidation* unit_validation = nullptr;
    [[nodiscard]] std::optional<research::BoostPlayer> FindBoostPlayer(Id owner);
    GrantPlayer& State(Id owner);
    [[nodiscard]] const UnitType* FindUnitDefinition(Hash key) const;
    [[nodiscard]] Id AdjustForGameSpeed(Id value) const;
    void GrantYield(Id owner, Id yield, Id amount_q8, const plot_yield::YieldTypes& indices);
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
    [[nodiscard]] bool AreUnitsOfSameType(const StartingUnit&, const StartingUnit&, bool) const;
    [[nodiscard]] static bool GetInvalidTerrain(const movement::Unit&, Id terrain);
    static void SetInvalidTerrain(movement::Unit&, Id terrain);
    [[nodiscard]] const Map::Plot* FindAlternateLocation(const StartingUnit&, PlotCoord, Id range,
                                                         bool skip_center, LocationFilter filter = {}) const;
    [[nodiscard]] Id IsValidLocation(const StartingUnit&, PlotCoord, Hash flags,
                                     PlotCoord* result, Id range, LocationFilter filter = {}) const;
    Id Set(StartingUnit&, PlotCoord, Hash options, Hash validation = 0);
    Id Set(StartingUnit&, Id x, Id y, Hash options, Hash validation);
    static Id GetTotalWeight(std::span<const WeightedChoice> choices);
    Id ChooseByWeight(std::span<const WeightedChoice> choices);
    Id GetNextCitizenNameIndex(Id owner, Id source);
    [[nodiscard]] std::vector<Id> GetUnitBasePromotions(Id owner, Id type);
    void AssignBasePromotionsToUnits(Id owner);
    void AssignBasePromotions(StartingUnit*);
    bool InitializeUnit(StartingUnit&, bool starts_levied = false, bool scratch = false);
    void CreateFormation(StartingUnit&);
    StartingUnit* Create(Id owner, Hash hash, Hash city = none, UnitParameters params = {});
    StartingUnit* InitUnit(Id owner, PlotCoord location, Hash hash, Hash city = none);
    StartingUnit* InitUnit(Id owner, Id type, PlotCoord location);
    StartingUnit* InitUnitByName(Id owner, const char* name, PlotCoord location);
    void InitializeStartingState(Id owner);

private:
    friend struct StartingUnit;
    [[nodiscard]] const UnitType* Definition(Id index) const;
    [[nodiscard]] Id ConfiguredEra() const;
    [[nodiscard]] bool Conflict(const StartingUnit&, PlotCoord, Id layer) const;
    void Signal(GrantStep step, Id owner, StartingUnit* unit = nullptr, Id value = -1);

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>
public:
    // XP2 declaration 0x2247660
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &&);
    // XP2 declaration 0x2247b50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5c30
    void clear();
    // XP2 declaration 0x230f6b0
    void reserve(uint32_t count);
    // XP2 declaration 0x230f6f0
    void push_back(GameCore::Definition::Unit * value);
    // XP2 declaration 0x231ec80
    c6::initialization::StartingGrants::iterator begin();
    // XP2 declaration 0x1fe2660
    c6::initialization::StartingGrants::const_iterator begin() const;
    // No separate body
    c6::initialization::StartingGrants::const_iterator cbegin() const;
    // XP2 declaration 0x231ec90
    c6::initialization::StartingGrants::iterator end();
    // XP2 declaration 0x1fe2670
    c6::initialization::StartingGrants::const_iterator end() const;
    // No separate body
    c6::initialization::StartingGrants::const_iterator cend() const;
    // XP2 declaration 0x1fcd120  stock catalog-lookup
    const GameCore::Definition::Unit * At(uint32_t index) const;
    // XP2 declaration 0x2114a20
    const GameCore::Definition::Unit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x265b2e0  stock catalog-lookup
    const GameCore::Definition::Unit * Find(const char * t) const;
    // XP2 declaration 0x290b650
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2907780
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x1fe82a0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe2280  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>
public:
    // XP2 declaration 0x2b557b0
    WeightedVector();
    // XP2 declaration 0x2b558c0
    ~WeightedVector();
    // No separate body
    const int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2b557e0
    unsigned int push_back(const int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2b55820
    int size() const;
    // No separate body
    c6::initialization::StartingGrants::iterator begin();
    // No separate body
    c6::initialization::StartingGrants::const_iterator begin() const;
    // No separate body
    c6::initialization::StartingGrants::iterator end();
    // No separate body
    c6::initialization::StartingGrants::const_iterator end() const;
    // No separate body
    c6::initialization::StartingGrants::iterator erase(c6::initialization::StartingGrants::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<int, 50>::WeightedElement {
public:
    // XP2 declaration 0x2b55cc0
    WeightedElement();
    // XP2 declaration 0x2b55e70
    WeightedElement(const GameCore::Utilities::WeightedVector<int, 50>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<int, 50>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::CInstance
namespace GameCore::Unit {
class CInstance : public GameCore::Unit::IInstance {
public:
    // XP2 declaration 0x2c12ad0
    // XP2 declaration 0x2c12b40
    virtual ~CInstance();  // virtual slot 0
    // No separate body
    virtual const char * GetName() const = 0;  // virtual slot 6
protected:
    FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance> m_eAutomation;  // offset 0x268
    FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance> m_eActivity;  // offset 0x280
    FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance> m_eDomain;  // offset 0x298
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bEmbarked;  // offset 0x2b0
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bImmobile;  // offset 0x2c8
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bDelayedDeath;  // offset 0x2e0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::IInstance
namespace GameCore::Unit {
class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2c1c590
    // XP2 declaration 0x2c1c630
    virtual ~IInstance();  // virtual slot 0
    // XP2 declaration 0x2c1c760
    bool IsAI() const;
    // No separate body
    const Data::VariantMap & GetAttributes() const;
protected:
    FAutoArchiveClassContainer<GameCore::Unit::IInstance> m_syncArchive;  // offset 0x8
    GameCore::Definition::UnitReference m_kDefinitionRef;  // offset 0xa0
    FAutoVariable<unsigned int, GameCore::Unit::IInstance> m_id;  // offset 0xa8
    FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance> m_eTypeIndex;  // offset 0xc0
    FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance> m_eAIType;  // offset 0xd8
    FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance> m_kLocation;  // offset 0xf0
    FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance> m_eFacingDirection;  // offset 0x108
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOwner;  // offset 0x120
    FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance> m_eOriginalOwner;  // offset 0x138
    FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance> m_kAttributes;  // offset 0x150
    FAutoVariable<Data::TypedVariantMap, GameCore::Unit::IInstance> m_kProperties;  // offset 0x1e8
    FAutoVariable<bool, GameCore::Unit::IInstance> m_bProcessedTurn;  // offset 0x250
};
}
#endif // XP2 scaffold
