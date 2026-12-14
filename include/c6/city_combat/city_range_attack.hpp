#pragma once

#include "xp2/types.hpp"

#include "c6/city_command_requests/city_command_requests.hpp"
#include "c6/city_turn.hpp"
#include "c6/unit_sight/unit_sight.hpp"
#include "c6/village/village.hpp"

namespace c6::city_command_requests { struct Parameters; struct RangeAttack; }

namespace c6 {
namespace diplomacy { struct PlayerDiplomacy; }

struct RangeAttack {
    static const city_command_requests::RangeAttack* GetParameters(const city_command_requests::Parameters*);
    static city_command_requests::RangeAttack* EditParameters(city_command_requests::Parameters*);
    static void SetParameters(PlotCoord, city_command_requests::RangeAttack&);
    static bool MakeRequest(const CityCommandRegistry&, PlotCoord, city_command_requests::Request&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

public:
    class ClassParameters;
    // XP2 declaration 0x281ddd0
    static GameCore::City::Commands::RangeAttack * Create();
    // XP2 declaration 0x281de10
    static void Construct();
    // XP2 declaration 0x281e7e0
    void Destruct();
};

namespace city_range_attack {
using Int = std::int32_t;
using Hash = std::uint32_t;
using Unit = initialization::StartingUnit;
inline constexpr Hash ranged = 0x2ec4ce4d, district_vs_unit = 0x068286ea;

struct DistrictStrength {
    const initialization::StartingGrants& units;
    const movement::Placement& placement;
    std::span<const Int> outer_strength{}, city_strength{};
    // Nullopt means the owner cannot receive influence.
    std::function<std::optional<Int>(Int)> most_tokens{};
};

// Borrow the city and the same district state restored on turn activation.
struct District {
    WorkerCityID key;
    PlotCoord location;
    found_city::Record& city;
    DistrictCombat& combat;
    const CityDefenses& defenses;
    std::optional<Int> definition_range{};
    bool complete = false, pillaged = false;
    const Unit* garrison = nullptr; // Resolved fallback for standalone city strikes.
    const DistrictStrength* strength = nullptr;
    bool internal_only = false, barbarian = false;

    [[nodiscard]] const Unit* GetGarrisonedUnit() const;
    [[nodiscard]] bool HasGarrisonedUnit() const;
    [[nodiscard]] Int GetBaseDefenseStrength() const;
    [[nodiscard]] Int GetBaseDefenseStrengthModifiers(bool ignore_garrison) const;
    [[nodiscard]] Int GetDefenseStrength(bool ignore_garrison) const;

    [[nodiscard]] Int OuterHP() const;
    [[nodiscard]] Int Strength() const;
    [[nodiscard]] Int GetAttackRange() const;
    [[nodiscard]] bool HasRemainingAttacks() const;
    void ChangeRemainingAttackCount(Int);
};

struct Modifiers {
    combat::MeleeContext terrain{};
    Int proposed_attack = 0, proposed_defense = 0;
    bool attacker_barbarian = false;
    Int attacker_owner = -1;
};

struct Support {
    Unit* unit = nullptr;
    combat::MemberDamage hit{};
    Int maximum = 0, damage_from = 0;
    bool retreat = false;
};

struct Results {
    District* district = nullptr;
    Unit* unit = nullptr;
    PlotCoord location{-9999, -9999};
    Hash type = UINT32_MAX, versus = UINT32_MAX;
    combat::MemberDamage attacker{}, defender{};
    Int garrison_hp = 0, outer_hp = 0, unit_hp = 0;
    Int attacker_era = -1, defender_era = -1, experience = 0;
    bool advances = false, retaliates = false, retreat_when_killed = false;
    Support interceptor{}, anti_air{};
    Int attacker_damage_from = 0, defender_damage_from = 0;
    Hash wmd = UINT32_MAX;
    bool individual_placement = false, execution = true;
    void ClearSupportMembers();
};

enum class Step {
    defender_visibility, combat_report, relic, killed, death_notification,
    multiplayer_notification, district_event, statistics, combat_signal, interceptor_visibility
};

struct JointWar {
    Int plunder = 0, range = 0;
};

struct Weariness {
    diplomacy::PlayerDiplomacy& diplomacy;
    Int declaration_points, overall_percent = 0, enemy_percent = 0, domestic_percent = 0;
};

struct Manager {
    const unit_sight::Manager& sight;
    const movement::Placement& placement;
    combat::HealthEffects& health;
    std::function<District*(WorkerCityID)> district;
    std::function<skip_turn::Manager&(Unit&)> operations;
    std::function<village::Experience(Unit&)> experience;
    std::function<Modifiers(const Results&)> propose{};
    std::function<void()> forget{};
    std::function<void(Step, const Results&)> effect{};
    std::function<bool(const Unit&)> creates_relic{};
    // Absent row, present but no valid retreat plot, or a valid location.
    std::function<std::optional<PlotCoord>(const Unit&)> retreat{};
    std::function<Weariness(Int player, Int opponent)> weariness{};
    Int era_warmonger_points = 0;
    std::function<JointWar(Int)> joint_war{};
    std::function<bool(Results&, Random*, bool)> generate_icbm{};
    std::function<void(const Results&)> resolve_icbm{};

    static Hash GetCombatType(const District*, const Unit*);
    static Hash GetCombatTypeFromMembers(const Results&);
    static void SetCombatTypeFromMembers(Results*);

    [[nodiscard]] bool IsEnemy(Int owner, Int opponent) const;
    [[nodiscard]] const movement::PlacementDistrict* GetEnemyDefensibleDistrict(PlotCoord, Int) const;
    static bool IsBetterDefenderThan(const Unit*, const Unit*);
    [[nodiscard]] Unit* GetBestDefender(PlotCoord, Int owner, const District*, Hash flags) const;
    bool TestRangedAttackInto(const District& district, int x, int y) const;
    bool TestRangedAttackInto(const District& district, const Map::Plot* plot) const;
    [[nodiscard]] bool TestRangedAttackInto(const District&, PlotCoord) const;
    static Int GetDistrictStrengthReductionForDamage(Int damage_percent, Int reduction_percent);
    static Int GetAttackStrengthModifier(const District&, const Modifiers&);
    static Int GetDefenseStrengthModifier(const Unit&, const Modifiers&);
    static Int CalculateDamage(Int attack_q8, Int defense_q8, Random*);
    [[nodiscard]] Int CalculateExperienceEarned(Unit*) const;
    bool GenerateRangedDistrictVsUnitCombatResults(Results&, bool average) const;
    bool GenerateRangedDistrictVsUnitCombatResults(Results&, Random*) const;
    bool GenerateRangedCombatResults(Results*, bool average, bool execution = true) const;
    bool GenerateCombatResults(Results*, bool average, bool execution = true) const;
    bool GenerateCombatResults(Hash type, District*, Unit*, Results&, Hash flags = 0) const;
    [[nodiscard]] std::vector<Int> GetJointWarPartners(Int enemy, Int& plunder, Int& range) const;
    [[nodiscard]] std::vector<Int> GetJointWarExperiencePartners(Int enemy, Int& range) const;
    void AwardJointWarExperience(Int player, Int enemy, PlotCoord, Int amount) const;
    void ResolveRangedDistrictVsUnitCombat(const Results&) const;
    void ResolveRangedCombat(const Results&) const;
    [[nodiscard]] bool IsInAlliedLand(PlotCoord, const Unit*) const;
    void ApplyWarWeariness(const Results&) const;
    void ResolveCombat(Results&) const;
    bool RangedAttackInto(District& district, int x, int y) const;
    bool RangedAttackInto(District& district, const Map::Plot* plot) const;
    bool RangedAttackInto(District&, PlotCoord) const;
private:
    void Emit(Step, const Results&) const;
};

} // namespace city_range_attack
} // namespace c6
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "GameCore/SharedParameters/Location0.hpp"

namespace c6 {

class RangeAttack::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281ded0
    // DWARF: virtual AutoVariableString toString() const;
    virtual std::string toString() const;
    // XP2 declaration 0x281e7c0
    virtual ~ClassParameters();
};

} // namespace c6
