#pragma once

#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "Simulation/Combat/MeleeUnit.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "Simulation/UnitUpgrade/Veteran.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace GameEffects::Objects { struct ModifierObject; }
namespace Simulation::Initialization { struct Initializer; struct StartingGrants; struct UnitType; }
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Unit { struct Experience; }
namespace Simulation::Modifiers { struct UnitServices; }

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
    RockBand rock_band{};
    // The roster owns this unit. Resolve its other components by full slot ID.
    Simulation::Initialization::StartingGrants* roster = nullptr;
    GreatPerson great_person{};

    std::optional<std::uint64_t> archive_id{};
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    void PostAutoArchiveCreate(Simulation::Initialization::StartingGrants&);
    Trade trade{{owner, id}};
    [[nodiscard]] const Trade& GetTrade() const;
    [[nodiscard]] Archaeology& EditArchaeology();
    [[nodiscard]] Espionage& EditEspionage();
    [[nodiscard]] Trade& EditTrade();
    [[nodiscard]] Simulation::Combat::MeleeUnit& EditCombatModifiers();
    [[nodiscard]] HealthModifiers& EditHealthModifiers();
    void ChangeTerritoryHealing(TerritoryTypes territory, int delta);
    [[nodiscard]] MovementModifiers& EditMovementModifiers();
    [[nodiscard]] Religion& EditReligion();
    [[nodiscard]] const Experience& GetExperience() const;
    [[nodiscard]] Experience& EditExperience();
    [[nodiscard]] RockBand& EditRockBand();
    [[nodiscard]] const RockBand& GetRockBand() const;
    [[nodiscard]] GameCore::Formation::Instance* EditFormation(Simulation::Initialization::StartingGrants&);
    [[nodiscard]] GreatPerson& EditGreatPerson();
    Simulation::Initialization::Id barbarian_tribe = -1;
    Simulation::UnitSight::State vision{};
    // Optional unit properties 0xa61b2d8c and 0x22d3a66a for individual levies.
    std::optional<Simulation::Initialization::Id> levy_start{}, levy_duration{};

    bool attack_after_moving = false;
    Simulation::Initialization::Id hero_class = -1;
    GameCore::Player::ComponentID hero_origin{};
    std::optional<Simulation::Initialization::Id> lifespan{}; // property 0xb16c65f9
    Simulation::Initialization::Id barbarian_target = -1;
    bool dominant_on_conquer = false;
    // The two untyped attribute tables have independent key spaces.
    Simulation::PlotYield::PropertyMap attributes{}, attribute_arrays{};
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
    [[nodiscard]] bool IsAI(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsBarbarian(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] Simulation::Initialization::Id GetBarbarianTribeIndex() const;
    [[nodiscard]] Simulation::Initialization::Id GetSightRange() const;
    [[nodiscard]] bool CanSeeThroughFeatures() const;
    [[nodiscard]] bool CanSeeThroughTerrain() const;
    [[nodiscard]] const std::vector<GameCore::Unit::Sight::PlotEntry>& GetSightPlots() const;
    [[nodiscard]] bool IsCombat() const;
    [[nodiscard]] bool IsGreatPerson() const;
    [[nodiscard]] const GreatPerson& GetGreatPerson() const;
    [[nodiscard]] const Archaeology& GetArchaeology() const;
    [[nodiscard]] Simulation::Initialization::Id GetActionCharges() const;
    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    std::weak_ptr<Simulation::Modifiers::UnitServices> unit_services{};
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;

    Simulation::Initialization::Id direction = -1, ai_type = -1;
    GameCore::AI::Planning::Instance* ai_planner = nullptr; // non-owning
    void SetAiPlanner(GameCore::AI::Planning::Instance*);
    [[nodiscard]] const Simulation::Combat::MeleeUnit& GetCombatModifiers() const;
    [[nodiscard]] const Simulation::UnitSight::State& GetSightModifiers() const;
    Simulation::UnitUpgrade::Veteran veteran{};
    void ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes, int delta);
    void ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes, int delta);
    std::vector<Simulation::Initialization::Id> points_per_kill{}, points_per_strength{};
    void AddBypassWallsPromotionClass(UnitPromotionClassTypes);
    void AddEnableWallAttackPromotionClass(UnitPromotionClassTypes);
    void RemoveBypassWallsPromotionClass(UnitPromotionClassTypes);
    void RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes);
    bool AddAbilityCount(UnitAbilityTypes);
    bool RemoveAbilityCount(UnitAbilityTypes);
    bool ChangeAbilityCount(UnitAbilityTypes, int delta);
    std::map<Simulation::Initialization::Hash, std::uint8_t> bypass_classes{}, wall_attack_classes{};
    std::optional<Simulation::UnitOperations::Disabled> disabled_operations{};

    // Saved by the unit stream separately from the planner pointer.
    Simulation::Initialization::Hash controller = Simulation::Initialization::none;
    Simulation::PlotCoord goal{-9999, -9999};
    Simulation::Initialization::Id air_slot_modifier = 0;
    void ChangeAirSlotModifier(int delta);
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
        // Unit slots can be copied during construction. Archive registrations
        // borrow addresses in the final slot and must never follow a copy.
        struct Fields {
            std::unique_ptr<FAutoArchive> bound;
            mutable std::unique_ptr<Hero> hero;
            Fields();
            ~Fields();
            Fields(const Fields&);
            Fields& operator=(const Fields&);
        } fields;
    } archive{};

    FAutoArchive& BindArchiveFields();
    void MarkEdited(const void* field);
    GameCore::UnitAITypes GetAIType() const;
    void SetAIType(GameCore::UnitAITypes aiType);
    void SetBarbarianTribeIndex(int index);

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
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c26a70
    static void Delete(Instance* unit);
    // XP2 declaration 0x2c26a90
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2c26aa0
    bool IsFinalKindOf(unsigned int uiType) const;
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

namespace Simulation::UnitState {

// These are the unit's own readiness predicates. Manager::IsReadyToSelect
// implements the separate operation-handler check against the local player.
[[nodiscard]] bool IsReadyToSelect(const GameCore::Unit::Operations::Manager&);
[[nodiscard]] bool IsReadyToAutomate(const GameCore::Unit::Operations::Manager&);

}

namespace GameCore::Unit {

// Borrow the range read by the ranged actor.
struct AttackRangeModifiers {
    Instance& unit;
    void Reset();
    void ChangeAttackRange(std::int32_t delta);

public:
    // XP2 declaration 0x2c2cbc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
