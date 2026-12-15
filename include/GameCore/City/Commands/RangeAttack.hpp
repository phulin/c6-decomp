#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Combat/Manager.hpp"

#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

namespace Simulation::Movement { struct PlacementDistrict; }
namespace Simulation::CityCommandRequests { struct Parameters; struct RangeAttack; }
namespace GameCore::Player { struct Diplomacy; }

namespace GameCore::City::Commands {

struct RangeAttack final : GameCore::City::Commands::BaseHandler {
    using ClassParameters = Simulation::CityCommandRequests::RangeAttack;
    static std::unique_ptr<RangeAttack> Create();
    RangeAttack();
    ~RangeAttack() override;
    bool Supported() const override;
    std::shared_ptr<Payload> NewParameters() const override;
    bool UpdatesBlocking(const Simulation::CityCommandManager&) const override;
    static const Simulation::CityCommandRequests::RangeAttack* GetParameters(const Simulation::CityCommandRequests::Parameters*);
    static Simulation::CityCommandRequests::RangeAttack* EditParameters(Simulation::CityCommandRequests::Parameters*);
    static void SetParameters(Simulation::PlotCoord, Simulation::CityCommandRequests::RangeAttack&);
    static bool MakeRequest(const Manager&, Simulation::PlotCoord, Simulation::CityCommandRequests::Request&);
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
    static bool UpdatesEndTurnBlockingState();
};

} // namespace GameCore::City::Commands

namespace Simulation {

namespace CityRangeAttack {
using Int = std::int32_t;
using Hash = std::uint32_t;
using Unit = GameCore::Unit::Instance;
inline constexpr Hash ranged = 0x2ec4ce4d, district_vs_unit = 0x068286ea;

struct DistrictStrength {
    const Initialization::StartingGrants& units;
    const GameCore::Rules::Players::Shared::Instance& placement;
    std::span<const Int> outer_strength{}, city_strength{};
    // Nullopt means the owner cannot receive influence.
    std::function<std::optional<Int>(Int)> most_tokens{};
};

// Borrow the city and the same district state restored on turn activation.
struct District {
    WorkerCityID key;
    PlotCoord location;
    GameCore::City::Instance& city;
    GameCore::District::Combat& combat;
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
    Combat::MeleeContext terrain{};
    Int proposed_attack = 0, proposed_defense = 0;
    bool attacker_barbarian = false;
    Int attacker_owner = -1;
};

struct Support {
    Unit* unit = nullptr;
    Combat::MemberDamage hit{};
    Int maximum = 0, damage_from = 0;
    bool retreat = false;
};

struct Results {
    District* district = nullptr;
    Unit* unit = nullptr;
    PlotCoord location{-9999, -9999};
    Hash type = UINT32_MAX, versus = UINT32_MAX;
    Combat::MemberDamage attacker{}, defender{};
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
    GameCore::Player::Diplomacy& diplomacy;
    Int declaration_points, overall_percent = 0, enemy_percent = 0, domestic_percent = 0;
};

struct Manager {
    const GameCore::Unit::Sight::Manager& sight;
    const GameCore::Rules::Players::Shared::Instance& placement;
    Combat::HealthEffects& health;
    std::function<District*(WorkerCityID)> district;
    std::function<GameCore::Unit::Operations::Manager&(Unit&)> operations;
    std::function<Village::Experience(Unit&)> experience;
    std::function<Modifiers(const Results&)> propose{};
    std::function<void()> forget{};
    std::function<void(Step, const Results&)> effect{};
    std::function<bool(const Unit&)> creates_relic{};
    // Absent row, present but no valid retreat plot, or a valid location.
    std::function<std::optional<PlotCoord>(const Unit&)> retreat{};
    std::function<Weariness(Int player, Int opponent)> weariness{};
    Int era_warmonger_points = 0;
    std::function<JointWar(Int)> joint_war{};
    std::function<bool(Results&, GameCore::Random*, bool)> generate_icbm{};
    std::function<void(const Results&)> resolve_icbm{};

    static Hash GetCombatType(const District*, const Unit*);
    static Hash GetCombatTypeFromMembers(const Results&);
    static void SetCombatTypeFromMembers(Results*);

    [[nodiscard]] bool IsEnemy(Int owner, Int opponent) const;
    [[nodiscard]] const Simulation::Movement::PlacementDistrict* GetEnemyDefensibleDistrict(PlotCoord, Int) const;
    static bool IsBetterDefenderThan(const Unit*, const Unit*);
    [[nodiscard]] Unit* GetBestDefender(PlotCoord, Int owner, const District*, Hash flags) const;
    bool TestRangedAttackInto(const District& district, int x, int y) const;
    bool TestRangedAttackInto(const District& district, const GameCore::Map::IInstance::Plot* plot) const;
    [[nodiscard]] bool TestRangedAttackInto(const District&, PlotCoord) const;
    static Int GetDistrictStrengthReductionForDamage(Int damage_percent, Int reduction_percent);
    static Int GetAttackStrengthModifier(const District&, const Modifiers&);
    static Int GetDefenseStrengthModifier(const Unit&, const Modifiers&);
    static Int CalculateDamage(Int attack_q8, Int defense_q8, GameCore::Random*);
    [[nodiscard]] Int CalculateExperienceEarned(Unit*) const;
    bool GenerateRangedDistrictVsUnitCombatResults(Results&, bool average) const;
    bool GenerateRangedDistrictVsUnitCombatResults(Results&, GameCore::Random*) const;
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
    bool RangedAttackInto(District& district, const GameCore::Map::IInstance::Plot* plot) const;
    bool RangedAttackInto(District&, PlotCoord) const;
private:
    void Emit(Step, const Results&) const;
};

} // namespace CityRangeAttack
} // namespace Simulation
