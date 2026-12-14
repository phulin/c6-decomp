#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Combat/Results.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

#include <map>

namespace GameCore::FreeCities { struct Manager; }
namespace Simulation { struct PlayerBuildingProduction; }
namespace Simulation::CityRangeAttack { struct District; struct Manager; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::City { struct Instance; }

namespace GameCore::Game {

struct Religion;

struct DiplomaticRelations;

} // namespace GameCore::Game

namespace Simulation::UnitPillage { struct World; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::PlotYield { struct Plot; }
namespace GameCore::Game { struct GreatPeople; }
namespace GameCore::Player { class GreatPeoplePoints; }
namespace Simulation::MeleeOperations { struct War; struct Conquest; struct ReligiousCombat; }
namespace GameCore::Game { struct Stats; }

namespace Simulation::RangedOperations {

namespace ops = SkipTurn;
using Registry = UnitOperations::Registry;
using Unit = Simulation::Movement::Unit;
using Site = Simulation::Movement::PlacementDistrict;

// Loaded in collection order. The row's position is its collection index.
struct PromotionClasses {
    // Linux XP2 RVA 0x20a2f70
    [[nodiscard]] Hash size() const { return static_cast<Hash>(hashes.size()); }
    // Linux XP2 RVA 0x20a2f60
    [[nodiscard]] Hash GetCount() const { return size(); }
    // Linux XP2 RVA 0x20e9c30
    [[nodiscard]] const Hash* At(Hash i) const { return i < size() ? &hashes[i] : nullptr; }
    std::vector<Hash> hashes{};
    [[nodiscard]] const Hash* Find(Hash index_or_hash) const;
    [[nodiscard]] Id GetTypeIndex(Hash index_or_hash) const;
    [[nodiscard]] Id GetIndex(Hash index_or_hash) const;

};

[[nodiscard]] Id GetEraOfPrereqs(const Initialization::StartingGrants&, Id type);
[[nodiscard]] Id UnitEra(const Initialization::StartingGrants&, Id type, Id owner);

// Borrow the same unit from all three managers. As in movement::Placement,
// combat, ranged_combat and bombard_combat on the mover are resolved values.
struct Actor {
    GameCore::Unit::Operations::Manager& orders;
    UnitMaintenance& maintenance;
    Village::Experience xp;
    bool& attack_after_moving = xp.state.unit.attack_after_moving;
    bool target_air = false, free_cities = false;
    bool ignore_district_penalty = false, retreat_when_killed = false, force_retreat = false;

    bool cannot_attack = false;
    Id post_combat_heal = 0;
    Id anti_air_modifier = 0;
    bool bypass_walls = false, enable_wall_attack = false;
    std::map<Hash, std::uint8_t>& bypass_classes = xp.state.unit.bypass_classes;
    std::map<Hash, std::uint8_t>& wall_attack_classes = xp.state.unit.wall_attack_classes;

    void AddBypassWallsPromotionClass(Hash type, const PromotionClasses&);
    void RemoveBypassWallsPromotionClass(Hash type, const PromotionClasses&);
    [[nodiscard]] bool HasAnyBypassWallsPromotionClass() const;
    void AddEnableWallAttackPromotionClass(Hash type, const PromotionClasses&);
    void RemoveEnableWallAttackPromotionClass(Hash type, const PromotionClasses&);
    [[nodiscard]] bool HasAnyEnableWallAttackPromotionClass() const;
    [[nodiscard]] bool IsBypassWalls() const;
    [[nodiscard]] bool IsEnableWallAttack() const;
    [[nodiscard]] bool GetIgnoreRangedVsDistrictPenalty() const;
    [[nodiscard]] bool HasBypassWallsPromotionClass(Hash type, const PromotionClasses& classes) const;
    [[nodiscard]] bool HasEnableWallAttackPromotionClass(Hash type, const PromotionClasses& classes) const;

    [[nodiscard]] Id GetAntiAirCombat() const;

    [[nodiscard]] bool IsCannotAttack() const;
    [[nodiscard]] bool CanAttack() const;
    [[nodiscard]] bool IsSuicide() const;
    std::vector<Id>& points_per_kill = xp.state.unit.points_per_kill;
    std::vector<Id>& points_per_strength = xp.state.unit.points_per_strength;
    void ChangeBonusPointsPerKill(Id person_class, Id delta);
    void ChangeBonusPointsPerKillStrength(Id person_class, Id delta);
    [[nodiscard]] Id GetBonusPointsPerKill(Id person_class) const;
    [[nodiscard]] Id GetBonusPointsPerKillStrength(Id person_class) const;
    [[nodiscard]] Id GetEra(const Initialization::StartingGrants&) const;
    [[nodiscard]] Id GetPostCombatHeal() const;
    [[nodiscard]] Id GetRange() const;
    [[nodiscard]] Id GetFormationUnitCount() const;
    [[nodiscard]] bool GetCanAttackAfterMoving() const;
    [[nodiscard]] bool GetCanMoveAfterAttacking() const;
    [[nodiscard]] Id GetAttacksRemaining() const;
    bool ChangeAttacksRemaining(Id delta);
    void SyncMovesRemaining(Simulation::Movement::Player&, Simulation::Movement::Reporter&) const;
};

// DefenseModifier from each terrain and feature definition in collection order.
struct PlotDefense {
    std::vector<Id> terrains{}, features{};
    [[nodiscard]] Id GetDefenseModifier(const PlotYield::Plot&) const;
};

struct VictoryBonuses {
    GameCore::Player::GreatPeoplePoints* points = nullptr;
};

struct PlayerWalls {
    const PlayerBuildingProduction* buildings = nullptr;
    std::vector<Id> attack_by_class{}, same_religion_by_class{};
    Id same_religion = 0;

    [[nodiscard]] bool GetEnableWallAttackWholeGamePromotionClass(
        Id index, const Initialization::GrantPlayer* units = nullptr) const;
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligion() const;
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligionPromotionClass(
        Hash type, const PromotionClasses& classes) const;
};

struct CityWalls {
    const GameCore::City::Instance& city;

    [[nodiscard]] bool GetPreventBypassOuterDefenses() const;
    [[nodiscard]] bool GetPreventMeleeAttackOuterDefenses() const;
};

struct District {
    const Site& site;
    TurnDistrict& damage;
    CityEndEffects& effects;
    Id defense_modifier_q8 = 0, garrison_reduction_percent = 0; // Base modifiers and garrison effect.
    PlotCoord location{-9999, -9999};
    bool free_cities = false, barbarian = false;
    const CityWalls* walls = nullptr;
    bool capture_removes_defenses = false, capture_removes_buildings = false;
    CityRangeAttack::District* strike = nullptr;

    [[nodiscard]] bool HasMaxDamage() const;
};

struct Targets {
    std::vector<Hash> plots{}, types{};
    bool any = false;
    void Publish(UnitOperations::Results& out) &&;
};

enum class Step {
    propose, forget, propose_melee, create_relic, defeated, death_notice, forget_melee,
    multiplayer_notice, force_retreat, post_combat, weariness, stats, game_signal, player_signal,
    kill_points, attacker_defeated, attacker_death_notice,
    interceptor_defeated, interceptor_death_notice, interception, anti_air,
    interceptor_multiplayer_notice, anti_air_multiplayer_notice
};

struct RetreatRule {
    Hash unit;
    Id building = -1, improvement = -1; // Already resolved definition indices.
};

struct RetreatSites {
    const FoundCity::Player* cities = nullptr;
    std::vector<Id> improvement_plots{};
};

}

namespace GameCore::Combat {

struct Manager {
    GameCore::Unit::Sight::Manager& sight;
    GameCore::Random& gameplay;
    Simulation::Combat::HealthEffects& health;
    Simulation::Movement::Reporter& reports;
    std::function<Simulation::RangedOperations::Actor&(const Simulation::RangedOperations::Unit&)> actor;
    std::function<const GameCore::Rules::Players::Shared::Instance&(const Simulation::RangedOperations::Actor&)> placement;
    std::function<Simulation::RangedOperations::District&(const Simulation::RangedOperations::Site&)> district;
    // Resolved strength inputs, including any contributions of the active proposal.
    std::function<Simulation::Combat::MeleeContext(const Results&)> modifiers{};
    std::function<bool(Simulation::RangedOperations::Id, Simulation::RangedOperations::Id)> can_declare{};
    std::function<bool(Simulation::RangedOperations::Id, Simulation::RangedOperations::Hash)> banned{};
    std::function<Simulation::PlotCoord(Simulation::RangedOperations::Actor&, bool)> find_retreat{};
    std::function<bool(const Results&)> capture_allowed{};
    std::function<Simulation::RangedOperations::Id(const Results&)> try_capture{};
    std::function<void(Simulation::RangedOperations::Id, Simulation::RangedOperations::Id, Simulation::PlotCoord, Simulation::RangedOperations::Id)> joint_war_xp{};
    std::function<void(Simulation::RangedOperations::Step, const Results&)> effect{};

    // Layer IDs in map order. Empty for a single layer (the attacker's).
    std::vector<Simulation::RangedOperations::Id> layers{};
    const Simulation::MeleeOperations::War* war = nullptr;
    const Simulation::MeleeOperations::Conquest* conquest = nullptr;
    // Optional host override for a complete religious attack.
    std::function<bool(Simulation::RangedOperations::Actor&, Simulation::PlotCoord, Simulation::RangedOperations::Type, bool*)> other_attack{};

    const Simulation::MeleeOperations::ReligiousCombat* religious = nullptr;

    const GameCore::Game::DiplomaticRelations* relations = nullptr;
    Simulation::UnitPillage::World* air_pillage = nullptr;

    Simulation::RangedOperations::PromotionClasses promotion_classes{};
    std::map<Simulation::RangedOperations::Id, Simulation::RangedOperations::PlayerWalls> wall_effects{};
    const GameCore::FreeCities::Manager* free_cities = nullptr;
    const GameCore::Game::Religion* religions = nullptr;
    const Simulation::CityRangeAttack::Manager* strikes = nullptr;
    std::function<bool(Results&, GameCore::Random*, bool)> generate_icbm{};
    std::function<void(const Results&)> resolve_icbm{};
    std::function<bool(Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Hash type, Simulation::PlotCoord)> detonate_wmd{};
    std::function<void(Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Hash type, Simulation::RangedOperations::Id delta)> change_weapon_count{};
    std::function<void(const Results&, Simulation::RangedOperations::Id member)> report_visibility{};
    std::function<void(const Results&)> report_combat{};

    GameEffects::CombatProposals* proposals = nullptr;
    const GameCore::Game::GreatPeople* people = nullptr;
    Simulation::CityTransfer::World* territory = nullptr;
    std::map<Simulation::RangedOperations::Id, Simulation::RangedOperations::VictoryBonuses> victory{};
    const Simulation::RangedOperations::PlotDefense* plot_defense = nullptr;
    std::vector<Simulation::RangedOperations::RetreatRule> retreat_rules{};
    std::map<Simulation::RangedOperations::Id, Simulation::RangedOperations::RetreatSites> retreats{};

    GameCore::Game::Stats* game_stats = nullptr;

    // Ordered combat reports and game signal. UnitKilled can have no opposing unit.
    std::function<void(Simulation::RangedOperations::Hash event, const Simulation::RangedOperations::Actor& victim, const Simulation::RangedOperations::Actor& victor)> unit_defeated{};
    std::function<void(Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Hash type, Simulation::PlotCoord)> unit_notification{};
    std::function<void(const Simulation::RangedOperations::Actor& victim, const Simulation::RangedOperations::Actor* victor)> unit_killed{};

    static void Initialize(const std::function<void(Simulation::RangedOperations::Hash)>& register_log);
    [[nodiscard]] static bool IsEnemyOrZOC(Simulation::RangedOperations::Id player, Simulation::PlotCoord, const GameCore::Rules::Players::Shared::Instance&);
    [[nodiscard]] Simulation::PlotCoord FindRetreatWhenKilledPlot(const Simulation::RangedOperations::Actor*, bool first_valid) const;
    bool TryForcedRetreat(Simulation::RangedOperations::Actor*, Simulation::RangedOperations::Actor*, const Results&, Simulation::RangedOperations::Hash report_id) const;

    static Simulation::RangedOperations::Type GetCombatTypeFromMembers(const Results&);
    static void SetCombatTypeFromMembers(Results*);

    [[nodiscard]] Simulation::RangedOperations::Hash GetDefenseType(const Simulation::RangedOperations::District&, const Simulation::RangedOperations::Actor&) const;
    [[nodiscard]] bool BypassSupport(const Simulation::RangedOperations::Actor*, Simulation::RangedOperations::Hash promotion_class) const;
    [[nodiscard]] bool MeleeSupport(const Simulation::RangedOperations::Actor*, Simulation::RangedOperations::Hash promotion_class) const;
    [[nodiscard]] bool TestAdjacentEnemyUnits(const Simulation::RangedOperations::District&, const Simulation::RangedOperations::Actor&,
                                             const std::function<bool(const Simulation::RangedOperations::Actor*)>&) const;
    [[nodiscard]] bool CanBypassOuterDefenses(const Simulation::RangedOperations::District&, const Simulation::RangedOperations::Actor&) const;
    [[nodiscard]] bool CanMeleeAttackOuterDefenses(const Simulation::RangedOperations::District&, const Simulation::RangedOperations::Actor&) const;

    [[nodiscard]] bool AreTeamsFriendly(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id target) const;
    [[nodiscard]] bool CanAttackPlot(const Simulation::RangedOperations::Actor*, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] bool CanUseWMD(const Simulation::RangedOperations::Actor&, Results*) const;
    [[nodiscard]] bool CanDeployWMD(const Simulation::RangedOperations::Actor*, Simulation::RangedOperations::Id incoming, Results*) const;
    [[nodiscard]] bool CanAirPillage(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id incoming, Simulation::PlotCoord) const;
    [[nodiscard]] bool TestAirAttackInto(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    [[nodiscard]] bool TestAirAttackInto(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const;
    [[nodiscard]] bool TestAirAttackInto(const Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] bool IsBetterAntiAirThan(const Simulation::RangedOperations::Unit*, const Simulation::RangedOperations::Unit*, const Simulation::RangedOperations::Unit*) const;
    [[nodiscard]] const Simulation::RangedOperations::Unit* GetBestAntiAir(const GameCore::Rules::Players::Shared::Instance&, Simulation::PlotCoord, const Simulation::RangedOperations::Unit* excluded,
                                            Simulation::RangedOperations::Id defender, Simulation::RangedOperations::Id attacker, const Simulation::RangedOperations::Unit*, Simulation::RangedOperations::Hash flags) const;
    void AddSupportMembers(Results*, Simulation::RangedOperations::Hash flags) const;
    bool AirAttackInto(Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    bool AirAttackInto(Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const;
    bool AirAttackInto(Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*) const;
    bool GenerateAirCombatResults(Results*, GameCore::Random*) const;
    void GenerateAirUnitVsUnitCombatResults(Results&, GameCore::Random*) const;
    void GenerateAirUnitVsDistrictCombatResults(Results&, GameCore::Random*) const;
    bool GenerateAirUnitVsLocationCombatResults(Results&, GameCore::Random*) const;
    void SendUnitDeathNotification(const Results&, Simulation::RangedOperations::Slot victim, Simulation::RangedOperations::Slot victor) const;
    void ResolveInterceptorKilledByAttacker(const Results&) const;
    void ResolveAttackerKilledByInterceptor(const Results&) const;
    void ResolveNonFatalAttackerInterception(const Results&) const;
    void ResolveAttackerKilledByAntiAir(const Results&) const;
    void ResolveNonFatalAttackerAntiAir(const Results&) const;
    void ResolveAirCombat(const Results&) const;
    void ResolveAirUnitVsUnitCombat(const Results&) const;
    void ResolveAirUnitVsDistrictCombat(const Results&) const;
    void ResolveAirUnitVsLocationCombat(const Results&) const;

    void BindMoveTo(Simulation::SkipTurn::MoveServices&) const;
    [[nodiscard]] const Simulation::RangedOperations::Unit* GetBestReligiousDefender(const GameCore::Rules::Players::Shared::Instance&, Simulation::Movement::Occupants,
                                                      Simulation::RangedOperations::Id, Simulation::RangedOperations::Id, const Simulation::RangedOperations::Unit*, Simulation::RangedOperations::Hash) const;
    [[nodiscard]] const Simulation::RangedOperations::Unit* GetBestReligiousDefender(const GameCore::Rules::Players::Shared::Instance&, Simulation::PlotCoord,
                                                      Simulation::RangedOperations::Id, Simulation::RangedOperations::Id, const Simulation::RangedOperations::Unit*, Simulation::RangedOperations::Hash) const;
    [[nodiscard]] bool TestAttackInto(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    [[nodiscard]] bool TestAttackInto(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const;
    [[nodiscard]] bool TestAttackInto(const Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*) const;
    bool AttackInto(Simulation::RangedOperations::Actor&, Simulation::PlotCoord, bool* teleported = nullptr) const;
    bool AttackInto(Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y, bool* teleported = nullptr) const;
    bool AttackInto(Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*, bool* teleported = nullptr) const;
    void GenerateMeleeUnitVsUnitCombatResults(Results&, GameCore::Random*) const;
    void GenerateMeleeUnitVsDistrictCombatResults(Results&, GameCore::Random*) const;
    bool GenerateMeleeCombatResults(Results*, GameCore::Random*) const;
    void ResolveMeleeCombat(const Results&) const;
    void ResolveMeleeUnitVsUnitCombat(const Results&) const;
    void ResolveMeleeUnitVsDistrictCombat(const Results&) const;
    bool GenerateReligiousCombatResults(Results*, GameCore::Random*, bool execution = true) const;
    bool GenerateReligiousUnitVsUnitCombatResults(Results&, GameCore::Random*, bool execution = true) const;
    void ResolveReligiousCombat(const Results&) const;
    void ResolveReligiousUnitVsUnitCombat(const Results&) const;
    void AwardPostCombatEffects(const Results&) const;

    bool CanAttackTarget(const Simulation::RangedOperations::Actor& context, Simulation::RangedOperations::Id player, const Simulation::RangedOperations::Unit* defender, Simulation::RangedOperations::Type) const;
    bool CanAttackTarget(const Simulation::RangedOperations::Actor& context, const Simulation::CityRangeAttack::District* source, const Simulation::RangedOperations::Unit* defender, Simulation::RangedOperations::Type) const;
    [[nodiscard]] bool CanAttackPlayer(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id player, Simulation::RangedOperations::Id target) const;
    [[nodiscard]] bool CanAttackTarget(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id player, const Simulation::RangedOperations::Site*, Simulation::RangedOperations::Type) const;
    [[nodiscard]] bool CanAttackTarget(const Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::Site&, Simulation::RangedOperations::Type) const;
    [[nodiscard]] bool CanAttackTarget(const Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Type) const;
    [[nodiscard]] bool TestPriorityTargetAttackInto(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    bool PriorityTargetAttackInto(Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    bool TestRangedAttackInto(const Simulation::RangedOperations::Actor& unit, int x, int y) const;
    bool TestRangedAttackInto(const Simulation::RangedOperations::Actor& unit, const GameCore::Map::IInstance::Plot* plot) const;
    [[nodiscard]] bool TestRangedAttackInto(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    bool RangedAttackInto(Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    bool RangedAttackInto(Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const;
    bool RangedAttackInto(Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] Simulation::RangedOperations::Id CalculateDamage(const Results&, Simulation::RangedOperations::Hash defense, GameCore::Random*) const;
    void GenerateRangedUnitVsUnitCombatResults(Results&, GameCore::Random*) const;
    void GenerateBombardUnitVsUnitCombatResults(Results&, GameCore::Random*) const;
    void GenerateRangedUnitVsDistrictCombatResults(Results&, GameCore::Random*) const;
    void GenerateBombardUnitVsDistrictCombatResults(Results&, GameCore::Random*) const;
    bool GenerateRangedCombatResults(Results*, GameCore::Random*, bool execution = true) const;
    bool GenerateBombardCombatResults(Results*, GameCore::Random*) const;
    bool GenerateCombatResults(Results&, GameCore::Random*, bool execution = true) const;
    bool GenerateCombatResults(Simulation::RangedOperations::Type, Simulation::RangedOperations::Actor*, Simulation::RangedOperations::Actor*, Results&) const;
    bool GenerateCombatResults(Simulation::RangedOperations::Type, Simulation::RangedOperations::Actor*, Simulation::RangedOperations::District*, Results&) const;
    void ResolveRangedCombat(const Results&) const;
    void ResolveRangedUnitVsUnitCombat(const Results&) const;
    void ResolveRangedUnitVsDistrictCombat(const Results&) const;
    void ResolveCombat(Results&) const;

private:
    void strengths(Results&, Simulation::Combat::MeleeContext) const;
    Simulation::RangedOperations::Id support_modifier(const Simulation::RangedOperations::Unit& defender, const Simulation::RangedOperations::Unit& attacker) const;
    bool meets_air_health_threshold(const Simulation::RangedOperations::Actor&, Simulation::RangedOperations::Id incoming) const;
    Simulation::RangedOperations::Id generate_support(Results&, GameCore::Random*, bool location = false) const;
    void generate_air_strike(Results&, Simulation::RangedOperations::Type) const;
    void air_multiplayer_notice(const Results&, Simulation::RangedOperations::Slot recipient) const;
    void air_relic(const Results&, Simulation::RangedOperations::Slot victim) const;
    void air_defeat_event(const Results&, Simulation::RangedOperations::Slot victim, Simulation::RangedOperations::Slot victor) const;
    void resolve_support(const Results&, std::optional<Simulation::RangedOperations::Slot> attacker_loss, bool unit_target = false) const;
    void pillage_location(const Results&, const GameCore::Map::IInstance::Plot&) const;
    const Simulation::RangedOperations::Unit* best_defender(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord, Simulation::RangedOperations::Hash flags = 1) const;
    const Simulation::RangedOperations::Unit* melee_defender(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    Simulation::RangedOperations::Id melee_move_cost(Simulation::RangedOperations::Actor&, Simulation::PlotCoord) const;
    void advance(const Results&, Simulation::PlotCoord, bool captured) const;
    void generate_unit(Results&, Simulation::RangedOperations::Type, GameCore::Random*) const;
    void generate_district(Results&, Simulation::RangedOperations::Type, GameCore::Random*) const;
    void emit(Simulation::RangedOperations::Step, const Results&) const;

public:
    // XP2 declaration 0x28c9780
    static void Uninitialize();
    // XP2 declaration 0x28ce400
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce4f0
    static bool WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce5f0
    static GameCore::Unit::Instance * GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, unsigned int uiOptions);
    // XP2 declaration 0x28ce960
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28ce990
    static bool WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28cf370
    static bool GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4a40
    static bool GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d4d70
    static bool GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults);
    // XP2 declaration 0x28d5660
    static void ResolveICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiParentEventID);
    // XP2 declaration 0x28dc990
    static bool DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28dd7e0
    static void ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiPArentEventID);
    // XP2 declaration 0x28dd980
    static void ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, unsigned int uiPArentEventID);
};

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

[[nodiscard]] Type GetCombatType(const Unit*, const Unit*);
[[nodiscard]] Type GetCombatType(const Unit*, const Site*);
[[nodiscard]] bool CanCapture(const Actor&, const District&);
[[nodiscard]] bool CanAttackDomain(const Unit&, Id domain);
[[nodiscard]] bool CanFightWhileEmbarked(const Unit&, Type);
[[nodiscard]] Id CalculateExperienceEarned(const GameCore::Combat::Results&, bool attacking, bool kill);
void ChangeDamage(District*, Id delta, Hash defense, Id owner, Id turn);

[[nodiscard]] bool CanBypassCombatUnits(const Unit&);
void SetBypassCombatUnits(Unit&, bool);
[[nodiscard]] bool CanFightWhileEmbarked(const Unit&);
void SetFightWhileEmbarked(Unit&, bool);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432c60
struct AdjustUnitBypassCombatUnit {
    Simulation::RangedOperations::Id enabled = 0;
    bool Initialize(std::optional<bool> bypass);
    bool Apply(Simulation::RangedOperations::Unit&) const;
    bool Remove(Simulation::RangedOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b2160
    static void Construct();
};

// Linux XP2 RVA 0x2438590
struct AdjustUnitFightWhileEmbarked {
    Simulation::RangedOperations::Id enabled = 0;
    bool Initialize(std::optional<bool> can_fight);
    bool Apply(Simulation::RangedOperations::Unit&) const;
    bool Remove(Simulation::RangedOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2612de0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Unit::Operations {

struct AirAttack final : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    GameCore::Combat::Manager& world;
    explicit AirAttack(GameCore::Combat::Manager&);
    static std::unique_ptr<AirAttack> Create(GameCore::Combat::Manager&);
    static bool Register(Simulation::RangedOperations::Registry&, GameCore::Combat::Manager&);
    static Simulation::RangedOperations::Hash GetOperationHash();
    static Simulation::RangedOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::RangedOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    void VisitNeighbor(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord origin, Simulation::RangedOperations::Id range, const GameCore::Map::IInstance::Plot&, Simulation::RangedOperations::Targets&) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results*) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, bool visible_only, Simulation::RangedOperations::Targets*) const;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~AirAttack() override;
};

struct RangeAttack final : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    GameCore::Combat::Manager& world;
    explicit RangeAttack(GameCore::Combat::Manager&);
    static std::unique_ptr<RangeAttack> Create(GameCore::Combat::Manager&);
    static bool Register(Simulation::RangedOperations::Registry&, GameCore::Combat::Manager&);
    static Simulation::RangedOperations::Hash GetOperationHash();
    static Simulation::RangedOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::RangedOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    bool HasNecessaryVisionOfPlot(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord, Simulation::PlotCoord, Simulation::RangedOperations::Id range, bool indirect) const;
    void VisitRing(const Simulation::RangedOperations::Actor&, const GameCore::Map::IInstance::Plot*, Simulation::RangedOperations::Targets&) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results*) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, bool visible_only, Simulation::RangedOperations::Targets* out) const;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~RangeAttack() override;
};

} // namespace GameCore::Unit::Operations
