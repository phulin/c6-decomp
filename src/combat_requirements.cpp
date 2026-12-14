#include "c6/combat_requirements.hpp"

#include "c6/combat_strength.hpp"
#include "c6/emergency_requirements.hpp"
#include "c6/espionage.hpp"
#include "c6/player_effects.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/requirement_system.hpp"
#include "c6/terrain.hpp"

namespace c6::requirements {
namespace {
using Int = std::int32_t;
using Proposal = combat::StrengthProposal;
using ranged_operations::Slot;
using Alliance = CombatConditions::Alliance;

State constant(bool value) { return value ? AlwaysMet : NeverMet; }

bool valid(const initialization::Initializer& game, Int id) {
    return std::uint32_t(id) <= initialization::Initializer::scratch_id && game.GetPlayer(id);
}

struct Side {
    const combat::MeleeUnit* unit;
    std::optional<Int> district;

    Int Owner() const { return unit ? unit->owner : district.value_or(-1); }
    Int DistrictFirst() const { return district ? *district : Owner(); }

    template<class F>
    bool Matches(F test) const {
        return (district && test(*district)) || (unit && test(unit->owner));
    }
};

Side side(const Proposal& proposal, bool attacking) {
    return attacking ? Side{proposal.attacker, proposal.attacking_district_owner}
                     : Side{proposal.defender, proposal.defending_district_owner};
}

Side opponent(const Proposal& proposal, Int player) {
    return side(proposal, !proposal.PlayerIsAttacking(player));
}

bool outside(Alliance pair, Int owner) {
    return owner != pair.first && owner != pair.second;
}

const PlotUnit* result_unit(const ranged_operations::Actor* actor) {
    return actor ? &actor->xp.state.unit : nullptr;
}
} // namespace

CombatArguments CombatConditions::Arguments(const Parameters& p) const {
    return arguments ? arguments(p) : CombatArguments{};
}

Int CombatConditions::Player(const Object& object) const {
    return units.plots.player ? units.plots.player(object) : -1;
}

const PlotUnit* CombatConditions::Unit(const combat::MeleeUnit* member) const {
    if (!member) return nullptr;
    auto& players = units.Grants().players;
    auto found = players.find(member->owner);
    return found == players.end() ? nullptr : found->second.FindByID(member->id);
}

const PlotUnit* CombatConstant::OpponentUnit(const Parameters& p) const {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    return player != -1 && proposal ? data_.Unit(opponent(*proposal, player).unit) : nullptr;
}

const initialization::UnitType* CombatConstant::OpponentDefinition(const Parameters& p) const {
    const auto* unit = OpponentUnit(p);
    return unit ? unit->GetDefinition(data_.units.Grants()) : nullptr;
}

// Linux XP2 RVA 0x2374930
bool AttackerPlotRequirement::IsFixedPlot() {
    const auto* proposal = data_.proposal(GetSubject());
    return proposal && proposal->attacking_district_owner.has_value();
}

// Linux XP2 RVA 0x2374960
const Map::Plot* AttackerPlotRequirement::GetPlot() const {
    const auto* proposal = data_.proposal(GetSubject());
    if (!proposal) return nullptr;
    const auto& map = data_.units.plots.terrain.world.build.yields.map;
    if (proposal->attacker) {
        const auto* unit = data_.Unit(proposal->attacker);
        return unit ? unit->GetPlot(map) : nullptr;
    }
    if (!proposal->attacking_district_owner || !data_.attacking_district) return nullptr;
    const auto* district = data_.attacking_district(GetSubject());
    return district ? district->GetPlot(map) : nullptr;
}

// Linux XP2 RVA 0x23749a0
bool AttackerPlotRequirement::OnInitialize(const Parameters& p) {
    movement_.Clear();
    const auto* proposal = data_.proposal(GetSubject());
    if (proposal && proposal->attacker) {
        movement_.handles.push_back(data_.units.plots.unit_moved.Subscribe(
            [this](const PlotUnit& unit, PlotCoord, PlotCoord) { OnUnitMoved(&unit); }));
    }
    return AttackerPlotRequirement_OnInitialize(p);
}

// Linux XP2 RVA 0x2374a70
void AttackerPlotRequirement::OnUnitMoved(const PlotUnit* moved) {
    if (!moved) return;
    const auto* proposal = data_.proposal(GetSubject());
    const auto* unit = proposal ? proposal->attacker : nullptr;
    if (unit && unit->owner == moved->GetOwner() && unit->id == moved->GetID()) SetState(true);
}

// Linux XP2 RVA 0x2374b00
bool AttackerPlotRequirement::AttackerPlotRequirement_OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x2374b10
State AttackerPlotRequirement::Test() {
    const auto* plot = GetPlot();
    return plot ? TestPlot(plot) : NotMet;
}

// Events filter on the subject's IPlot, even though Test reads the attacker's plot.
void AttackerPlotRequirement::Refresh(const Plot* changed) {
    const auto& plots = data_.units.plots;
    if (!changed || (plots.has_plot && !plots.has_plot(GetSubject()))) return;
    const auto* current = plots.subject.plot(GetSubject());
    if (current && current->index == changed->index) SetState(true);
}

// Linux XP2 RVA 0x2374140
std::string_view AttackerPlotImprovementDefenseStrength::GetTypeName() {
    return "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH";
}

// Linux XP2 RVA 0x2374160
bool AttackerPlotImprovementDefenseStrength::AttackerPlotRequirement_OnInitialize(const Parameters& p) {
    amount_ = player_effects::AsInt(data_.Arguments(p).amount_q8);
    improvements_.Clear();
    improvements_.Improvements(data_.units.plots,
        // Linux XP2 RVA 0x23fd3e0
        [this](const Plot* plot, Int type) { OnImprovementConstructedOrDestroyed(plot, type); },
        // Linux XP2 RVA 0x23fd4c0
        [this](const Plot* plot, Int, Int type) { OnImprovementConstructedOrDestroyed(plot, type); },
        // Linux XP2 RVA 0x23fd5a0
        [this](const Plot* plot, Int type) { OnImprovementConstructedOrDestroyed(plot, type); });
    return true;
}

// Linux XP2 RVA 0x2374570
State AttackerPlotImprovementDefenseStrength::TestPlot(const Plot* plot) {
    if (!plot) return NeverMet;
    const auto& world = data_.units.plots.terrain.world.build;
    const auto& tile = world.yields.plots.at(plot->index);
    if (tile.IsImprovementPillaged() || tile.GetImprovementType() == -1) return NotMet;
    return amount_ <= world.definitions.at(tile.GetImprovementType()).defense_modifier ? Met : NotMet;
}

// Linux XP2 RVA 0x23745e0
void AttackerPlotImprovementDefenseStrength::OnImprovementConstructedOrDestroyed(const Plot* plot, Int) {
    Refresh(plot);
}

// Linux XP2 RVA 0x2374640
std::string_view AttackerPlotImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2374660
bool AttackerPlotImprovementTypeMatches::AttackerPlotRequirement_OnInitialize(const Parameters& p) {
    auto& plots = data_.units.plots;
    improvement_ = plots.arguments ? plots.arguments(p).improvement : -1;
    improvements_.Clear();
    improvements_.handles.push_back(plots.constructed.Subscribe(
        // Linux XP2 RVA 0x23fd680
        [this](const Plot* plot, Int type) { OnImprovementConstructedOrDestroyed(plot, type); }));
    improvements_.handles.push_back(plots.destroyed.Subscribe(
        // Linux XP2 RVA 0x23fd760
        [this](const Plot* plot, Int, Int type) { OnImprovementConstructedOrDestroyed(plot, type); }));
    return true;
}

// Linux XP2 RVA 0x2374890
State AttackerPlotImprovementTypeMatches::TestPlot(const Plot* plot) {
    const auto& tiles = data_.units.plots.terrain.world.build.yields.plots;
    return plot && tiles.at(plot->index).GetImprovementType() == improvement_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23748c0
void AttackerPlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(const Plot* plot, Int) {
    Refresh(plot);
}

// Linux XP2 RVA 0x2378070
std::string_view CombatTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2378090
bool CombatTypeMatches::OnInitialize(const Parameters& p) {
    const auto type = initialization::MakeHash(data_.Arguments(p).combat_type.c_str());
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(proposal && std::uint32_t(proposal->type) == type));
    return true;
}

// Linux XP2 RVA 0x23795f0
std::string_view DistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2379610
bool DistrictTypeMatches::OnInitialize(const Parameters& p) {
    const auto& plots = data_.units.plots;
    const auto type = plots.arguments ? plots.arguments(p).district : -1;
    const auto* district = data_.district ? data_.district(p.subject) : nullptr;
    SetState(constant(district && plots.terrain.world.build.yields.defs.AreSameOrReplacement(
        district->GetType(), type)));
    return true;
}

// Linux XP2 RVA 0x237b370
std::string_view OpponentIsDistrict::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_DISTRICT";
}

// Linux XP2 RVA 0x237b390
bool OpponentIsDistrict::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(player != -1 && proposal && opponent(*proposal, player).district));
    return true;
}

// Linux XP2 RVA 0x237b420
std::string_view OpponentIsFortified::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FORTIFIED";
}

// Linux XP2 RVA 0x237b440
bool OpponentIsFortified::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    const auto* unit = player != -1 && proposal && proposal->PlayerIsAttacking(player)
        ? data_.Unit(proposal->defender) : nullptr;
    SetState(constant(unit && fortify::GetFortifyTurns(unit->operations) > 0));
    return true;
}

// Linux XP2 RVA 0x237b520
std::string_view OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b540
bool OpponentIsOtherReligion::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    const bool different = player != -1 && proposal && opponent(*proposal, player).Matches(
        [&](Int other) { return ArePlayersFollowingDifferentReligions(player, other); });
    SetState(different ? Met : NotMet);
    return true;
}

// Linux XP2 RVA 0x237b6a0
bool OpponentIsOtherReligion::ArePlayersFollowingDifferentReligions(Int first, Int second) const {
    const auto& world = data_.units.plots.terrain.world.build.game;
    const auto following = [&](Int player) {
        const auto& religion = world.grants.players.at(player).religion;
        const auto created = religion.GetReligionTypeCreated(world.religions);
        return created == -1 ? religion.GetReligionInMajorityOfCities(world.religions) : created;
    };
    const auto a = following(first);
    const auto b = following(second);
    return a != -1 && b != -1 && a != b;
}

// Linux XP2 RVA 0x237b730
std::string_view OpponentIsStronger::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_STRONGER";
}

// Linux XP2 RVA 0x237b750
bool OpponentIsStronger::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    bool stronger = false;
    if (player != -1 && proposal && proposal->attacker && proposal->defender) {
        const auto& grants = data_.units.Grants();
        const auto* a = data_.Unit(proposal->attacker);
        const auto* d = data_.Unit(proposal->defender);
        const auto* attack = a ? a->GetDefinition(grants) : nullptr;
        const auto* defense = d ? d->GetDefinition(grants) : nullptr;
        if (attack && defense)
            stronger = proposal->PlayerIsAttacking(player) ? attack->combat < defense->combat
                                                          : attack->combat > defense->combat;
    }
    SetState(constant(stronger));
    return true;
}

// Linux XP2 RVA 0x237b9b0
std::string_view OpponentUnitDomainMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES";
}

// Linux XP2 RVA 0x237b9d0
bool OpponentUnitDomainMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const auto names = data_.units.domain_names;
    SetState(constant(def && std::uint32_t(def->domain) < names.size() && names[def->domain] == args.domain));
    return true;
}

// Linux XP2 RVA 0x237bb80
std::string_view OpponentUnitPromotionClassMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x237bba0
bool OpponentUnitPromotionClassMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const bool present = def && (data_.has_promotion_class ? data_.has_promotion_class(*def)
                                                           : !def->promotion_class.empty());
    SetState(constant(present && def->promotion_class == args.promotion_class));
    return true;
}

// Linux XP2 RVA 0x237bd50
std::string_view OpponentUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x237bd70
bool OpponentUnitTagMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const auto* tags = data_.units.plots.tags;
    SetState(constant(def && tags && tags->HasTag(def->hash, args.tag)));
    return true;
}

// Linux XP2 RVA 0x237bee0
std::string_view OpponentUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x237bf00
bool OpponentUnitTypeMatches::OnInitialize(const Parameters& p) {
    const auto type = data_.units.Arguments(p).type;
    const auto* unit = OpponentUnit(p);
    SetState(constant(unit && unit->GetType() ==
        data_.units.Grants().players.at(unit->GetOwner()).GetBuildUnit(type)));
    return true;
}

// Linux XP2 RVA 0x23af830
std::string_view AllianceAtWarWithCombatTarget::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET";
}

// Linux XP2 RVA 0x23af850
bool AllianceAtWarWithCombatTarget::OnInitialize(const Parameters& p) {
    const auto pair = data_.alliance ? data_.alliance(p.context) : std::nullopt;
    const auto* proposal = pair ? data_.proposal(p.subject) : nullptr;
    bool at_war = false;
    if (proposal) {
        const auto& game = data_.units.Grants().game;
        const auto target = [&](Side participant) {
            const auto owner = participant.DistrictFirst();
            return outside(*pair, owner) && valid(game, owner) ? owner : -1;
        };
        auto player = target(side(*proposal, true));
        // The defending-unit path also checks for an attacking unit at 0x23af985.
        if (player == -1 && (proposal->defending_district_owner || proposal->attacker))
            player = target(side(*proposal, false));
        const auto* relations = data_.units.plots.relations;
        at_war = player != -1 && (game.IsMinor(player) || game.IsMajor(player)) && relations &&
                 relations->IsAtWarWith(player, pair->first) && relations->IsAtWarWith(player, pair->second);
    }
    SetState(constant(at_war));
    return true;
}

// Linux XP2 RVA 0x23b4660
std::string_view CombatAttackerIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4680
bool CombatAttackerIsPlayer::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(valid(data_.units.Grants().game, player) && proposal &&
                      side(*proposal, true).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b4820
std::string_view CombatDefenderIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4840
bool CombatDefenderIsPlayer::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(valid(data_.units.Grants().game, player) && proposal &&
                      side(*proposal, false).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b48f0
std::string_view AllianceNotCombatTargetReligion::GetTypeName() {
    return "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION";
}

// Linux XP2 RVA 0x23b4910
bool AllianceNotCombatTargetReligion::OnInitialize(const Parameters& p) {
    const auto pair = data_.alliance ? data_.alliance(p.context) : std::nullopt;
    const auto* proposal = pair ? data_.proposal(p.subject) : nullptr;
    const combat::MeleeUnit* enemy = nullptr;
    if (proposal && proposal->type == combat::CombatType::religious && proposal->attacker) {
        if (outside(*pair, proposal->attacker->owner)) enemy = proposal->attacker;
        else if (proposal->defender && outside(*pair, proposal->defender->owner)) enemy = proposal->defender;
    }
    State result = NeverMet;
    if (enemy) {
        const auto& world = data_.units.plots.terrain.world.build.game;
        const auto& grants = world.grants;
        const auto& mover = grants.players.at(enemy->owner).movement.units.at(enemy->id);
        const auto type = religious_units::UnitReligion::GetReligionType(mover);
        if (valid(grants.game, pair->first) && valid(grants.game, pair->second)) {
            const auto first = grants.players.at(pair->first).religion.GetReligionTypeCreated(world.religions);
            const auto second = grants.players.at(pair->second).religion.GetReligionTypeCreated(world.religions);
            if (type != first && type != second) result = Met;
        }
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x23b4a70
std::string_view CombatResultsUnitDied::GetTypeName() {
    return "REQUIREMENT_COMBAT_RESULTS_UNIT_DIED";
}

// Linux XP2 RVA 0x23b4a90
bool CombatResultsUnitDied::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const ranged_operations::Member* dead = nullptr;
    if (results) {
        const auto* defense = results->GetCombatMember(Slot::defender);
        const auto* attack = results->GetCombatMember(Slot::attacker);
        if (defense->IsUnit() && defense->GetMaxHitPoints() <= defense->GetFinalDamageTo())
            dead = defense;
        else if (attack->IsUnit() && attack->GetMaxHitPoints() <= attack->GetFinalDamageTo())
            dead = attack;
    }
    bool match = false;
    if (dead) {
        const auto& game = data_.units.Grants().game;
        const bool barbarian = game.IsBarbarian(dead->GetPlayer()) || game.IsFreeCities(dead->GetPlayer());
        match = barbarian ? !args.exclude_barbs : !args.only_barbs;
    }
    SetState(constant(match));
    return true;
}

// Linux XP2 RVA 0x23b4c70
std::string_view CombatVersusTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23b4c90
bool CombatVersusTypeMatches::OnInitialize(const Parameters& p) {
    const auto type = initialization::MakeHash(data_.Arguments(p).versus_type.c_str());
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(proposal && proposal->GetVersusType() == type));
    return true;
}

// Linux XP2 RVA 0x23b6220
std::string_view OpponentEraAgeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AGE_MATCHES";
}

// Linux XP2 RVA 0x23b62b0
bool OpponentEraAgeMatches::OnInitialize(const Parameters& p) {
    const auto age = data_.Arguments(p).age;
    if (age != "NONE" && age != "DARK" && age != "GOLDEN") return false;
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    bool matches = false;
    if (player != -1 && proposal) {
        const auto other = opponent(*proposal, player);
        const auto id = other.DistrictFirst();
        if (const auto* eras = data_.eras ? data_.eras(p.subject) : nullptr) {
            if (age == "DARK") matches = eras->HasDarkAge(id);
            else if (age == "GOLDEN") matches = eras->HasGoldenAge(id);
            else matches = !eras->HasGoldenAge(id) && !eras->HasDarkAge(id);
        }
    }
    SetState(constant(matches));
    return true;
}

// Linux XP2 RVA 0x23b65c0
std::string_view OpponentEraAtLeast::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x23b6640
bool OpponentEraAtLeast::OnInitialize(const Parameters& p) {
    const auto minimum = data_.Arguments(p).minimum_era_type;
    const auto* unit = OpponentUnit(p);
    const auto type = unit ? unit->GetType() : -1;
    const auto era = type != -1 ? ranged_operations::GetEraOfPrereqs(data_.units.Grants(), type) : -1;
    SetState(constant(era != -1 && era >= minimum));
    return true;
}

// Linux XP2 RVA 0x23b6790
std::string_view OpponentIsBarbarian::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_BARBARIAN";
}

// Linux XP2 RVA 0x23b67b0
bool OpponentIsBarbarian::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    if (player == -1) return false;
    const auto* proposal = data_.proposal(p.subject);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const auto& game = data_.units.Grants().game;
    if (proposal) {
        SetState(constant(opponent(*proposal, player).Matches([&](Int id) { return game.IsBarbarian(id); })));
    } else if (results) {
        const auto attacker = results->GetCombatMember(Slot::attacker)->GetPlayer();
        const auto defender = results->GetCombatMember(Slot::defender)->GetPlayer();
        SetState(constant((player == attacker && game.IsBarbarian(defender)) ||
                          (player == defender && game.IsBarbarian(attacker))));
    } else return false;
    return true;
}

// Linux XP2 RVA 0x23b6a10
std::string_view OpponentIsFreeCity::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FREE_CITY";
}

// Linux XP2 RVA 0x23b6a30
bool OpponentIsFreeCity::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    if (player == -1) return false;
    const auto* proposal = data_.proposal(p.subject);
    if (!proposal) return false;
    const auto& game = data_.units.Grants().game;
    SetState(constant(opponent(*proposal, player).Matches([&](Int id) { return game.IsFreeCities(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ba0
std::string_view OpponentIsMinorCiv::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_MINOR_CIV";
}

// Linux XP2 RVA 0x23b6bc0
bool OpponentIsMinorCiv::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(constant(player != -1 && proposal && opponent(*proposal, player).Matches(
        [&](Int id) { return data_.units.Grants().game.IsMinor(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ce0
std::string_view OpponentWasKilled::GetTypeName() {
    return "REQUIREMENT_OPPONENT_WAS_KILLED";
}

// Linux XP2 RVA 0x23b6d20
bool OpponentWasKilled::OnInitialize(const Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const auto* a = results ? result_unit(results->GetUnit(Slot::attacker)) : nullptr;
    const auto* d = results ? result_unit(results->GetUnit(Slot::defender)) : nullptr;
    SetState(constant(player != -1 && a && d &&
        ((a->GetOwner() == player && d->health.IsDead()) || (d->GetOwner() == player && a->health.IsDead()))));
    return true;
}

namespace {
template<class... Leaves, class Data>
bool register_leaf(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name, Data& data) {
    const auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [&data] { return std::make_shared<T>(data); };
        return true;
    };
    return (bind.template operator()<Leaves>() || ...);
}
} // namespace

bool CombatConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    if (register_leaf<AttackerPlotImprovementDefenseStrength, AttackerPlotImprovementTypeMatches,
        CombatTypeMatches, DistrictTypeMatches, OpponentIsDistrict, OpponentIsFortified,
        OpponentIsOtherReligion, OpponentIsStronger, OpponentUnitDomainMatches,
        OpponentUnitPromotionClassMatches, OpponentUnitTagMatches, OpponentUnitTypeMatches,
        AllianceAtWarWithCombatTarget, CombatAttackerIsPlayer, CombatDefenderIsPlayer,
        AllianceNotCombatTargetReligion, CombatResultsUnitDied, CombatVersusTypeMatches,
        OpponentEraAgeMatches, OpponentEraAtLeast, OpponentIsBarbarian, OpponentIsFreeCity,
        OpponentIsMinorCiv, OpponentWasKilled>(system, type, name, *this)) return true;
    return emergencies && register_leaf<CombatAttackerIsEmergencyMember, CombatDefenderIsEmergencyMember,
        CombatAttackerIsEmergencyMemberWithScore, CombatDefenderIsEmergencyMemberWithScore>(
            system, type, name, *emergencies);
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceAtWarWithCombatTarget
// XP2 pending 0x2436f90
c6::requirements::AllianceAtWarWithCombatTarget::~AllianceAtWarWithCombatTarget() {
    /* XP2 assembly
    0x2436f90: push   rbx
    0x2436f91: mov    rbx,rdi
    0x2436f94: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436f99: mov    rdi,rbx
    0x2436f9c: pop    rbx
    0x2436f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436f90";
}
// XP2 pending 0x25a47f0
c6::requirements::AllianceAtWarWithCombatTarget::AllianceAtWarWithCombatTarget() {
    /* XP2 assembly
    0x25a47f0: push   rbx
    0x25a47f1: mov    rbx,rdi
    0x25a47f4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25a47f9: mov    rax,QWORD PTR [rip+0x1566ab0]        # 3b0b2b0 <vtable for GameEffects::Requirements::AllianceAtWarWithCombatTarget+0xb5888>
    0x25a4800: add    rax,0x10
    0x25a4804: mov    QWORD PTR [rbx],rax
    0x25a4807: pop    rbx
    0x25a4808: ret
    */
    throw "TODO: reconstruct 0x25a47f0";
}
// XP2 pending 0x23af840
void c6::requirements::AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af840: ret
    */
    throw "TODO: reconstruct 0x23af840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceNotCombatTargetReligion
// XP2 pending 0x2437030
c6::requirements::AllianceNotCombatTargetReligion::~AllianceNotCombatTargetReligion() {
    /* XP2 assembly
    0x2437030: push   rbx
    0x2437031: mov    rbx,rdi
    0x2437034: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437039: mov    rdi,rbx
    0x243703c: pop    rbx
    0x243703d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437030";
}
// XP2 pending 0x25b0d90
c6::requirements::AllianceNotCombatTargetReligion::AllianceNotCombatTargetReligion() {
    /* XP2 assembly
    0x25b0d90: push   rbx
    0x25b0d91: mov    rbx,rdi
    0x25b0d94: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b0d99: mov    rax,QWORD PTR [rip+0x1562d10]        # 3b13ab0 <vtable for GameEffects::Requirements::AllianceNotCombatTargetReligion+0xbd9e8>
    0x25b0da0: add    rax,0x10
    0x25b0da4: mov    QWORD PTR [rbx],rax
    0x25b0da7: pop    rbx
    0x25b0da8: ret
    */
    throw "TODO: reconstruct 0x25b0d90";
}
// XP2 pending 0x23b4900
void c6::requirements::AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4900: ret
    */
    throw "TODO: reconstruct 0x23b4900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementDefenseStrength
// XP2 pending 0x2374420
c6::requirements::AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength() {
    /* XP2 assembly
    0x2374420: push   r15
    0x2374422: push   r14
    0x2374424: push   r13
    0x2374426: push   r12
    0x2374428: push   rbx
    0x2374429: mov    r13,rdi
    0x237442c: mov    rax,QWORD PTR [rip+0x179aeed]        # 3b0f320 <vtable for GameEffects::Requirements::AttackerPlotImprovementDefenseStrength+0xe5170>
    0x2374433: add    rax,0x10
    0x2374437: mov    QWORD PTR [r13+0x0],rax
    0x237443b: lea    r14,[r13+0xa0]
    0x2374442: mov    rdi,r14
    0x2374445: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237444a: lea    r15,[r13+0xb0]
    0x2374451: mov    rdi,r15
    0x2374454: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374459: lea    r12,[r13+0xc0]
    0x2374460: mov    rdi,r12
    0x2374463: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374468: lea    rbx,[r13+0xd0]
    0x237446f: mov    rdi,rbx
    0x2374472: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374477: mov    rdi,rbx
    0x237447a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237447f: mov    rdi,r12
    0x2374482: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374487: mov    rdi,r15
    0x237448a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237448f: mov    rdi,r14
    0x2374492: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374497: mov    rdi,r13
    0x237449a: pop    rbx
    0x237449b: pop    r12
    0x237449d: pop    r13
    0x237449f: pop    r14
    0x23744a1: pop    r15
    0x23744a3: jmp    1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x23744a8: mov    rbx,rax
    0x23744ab: lea    rdi,[r13+0xd0]
    0x23744b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744b7: lea    rdi,[r13+0xc0]
    0x23744be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744c3: lea    rdi,[r13+0xb0]
    0x23744ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744cf: mov    rdi,r14
    0x23744d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744d7: mov    rdi,r13
    0x23744da: call   1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x23744df: mov    rdi,rbx
    0x23744e2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2374420";
}
// XP2 pending 0x2374550
c6::requirements::AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength() {
    /* XP2 assembly
    0x2374550: push   rbx
    0x2374551: mov    rbx,rdi
    0x2374554: call   1ef8ec0 <GameEffects::Requirements::AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength()@plt>
    0x2374559: mov    rdi,rbx
    0x237455c: pop    rbx
    0x237455d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2374550";
}
// XP2 pending 0x2374150
void c6::requirements::AttackerPlotImprovementDefenseStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374150: ret
    */
    throw "TODO: reconstruct 0x2374150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementTypeMatches
// XP2 pending 0x23747f0
c6::requirements::AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches() {
    /* XP2 assembly
    0x23747f0: push   r15
    0x23747f2: push   r14
    0x23747f4: push   rbx
    0x23747f5: mov    r15,rdi
    0x23747f8: mov    rax,QWORD PTR [rip+0x179a0a1]        # 3b0e8a0 <vtable for GameEffects::Requirements::AttackerPlotImprovementTypeMatches+0xe4610>
    0x23747ff: add    rax,0x10
    0x2374803: mov    QWORD PTR [r15],rax
    0x2374806: lea    r14,[r15+0xa0]
    0x237480d: mov    rdi,r14
    0x2374810: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374815: lea    rbx,[r15+0xb0]
    0x237481c: mov    rdi,rbx
    0x237481f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374824: mov    rdi,rbx
    0x2374827: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237482c: mov    rdi,r14
    0x237482f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374834: mov    rdi,r15
    0x2374837: pop    rbx
    0x2374838: pop    r14
    0x237483a: pop    r15
    0x237483c: jmp    1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x2374841: mov    rbx,rax
    0x2374844: lea    rdi,[r15+0xb0]
    0x237484b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374850: mov    rdi,r14
    0x2374853: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374858: mov    rdi,r15
    0x237485b: call   1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x2374860: mov    rdi,rbx
    0x2374863: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23747f0";
}
// XP2 pending 0x2374870
c6::requirements::AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches() {
    /* XP2 assembly
    0x2374870: push   rbx
    0x2374871: mov    rbx,rdi
    0x2374874: call   1ee03d0 <GameEffects::Requirements::AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches()@plt>
    0x2374879: mov    rdi,rbx
    0x237487c: pop    rbx
    0x237487d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2374870";
}
// XP2 pending 0x2374650
void c6::requirements::AttackerPlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374650: ret
    */
    throw "TODO: reconstruct 0x2374650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotRequirement
// XP2 pending 0x23744f0
c6::requirements::AttackerPlotRequirement::~AttackerPlotRequirement() {
    /* XP2 assembly
    0x23744f0: push   r15
    0x23744f2: push   r14
    0x23744f4: push   rbx
    0x23744f5: mov    rbx,rdi
    0x23744f8: mov    rax,QWORD PTR [rip+0x17a8349]        # 3b1c848 <vtable for GameEffects::Requirements::AttackerPlotRequirement+0xf24d8>
    0x23744ff: add    rax,0x10
    0x2374503: mov    QWORD PTR [rbx],rax
    0x2374506: lea    r14,[rbx+0x88]
    0x237450d: mov    rdi,r14
    0x2374510: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374515: mov    rdi,r14
    0x2374518: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237451d: mov    rdi,rbx
    0x2374520: pop    rbx
    0x2374521: pop    r14
    0x2374523: pop    r15
    0x2374525: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237452a: mov    r15,rax
    0x237452d: mov    rdi,r14
    0x2374530: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374535: mov    rdi,rbx
    0x2374538: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237453d: mov    rdi,r15
    0x2374540: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23744f0";
}
// XP2 pending 0x2374920
c6::requirements::AttackerPlotRequirement::~AttackerPlotRequirement() {
    /* XP2 assembly
    0x2374920: ud2
    */
    throw "TODO: reconstruct 0x2374920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsPlayer
// XP2 pending 0x2436fd0
c6::requirements::CombatAttackerIsPlayer::~CombatAttackerIsPlayer() {
    /* XP2 assembly
    0x2436fd0: push   rbx
    0x2436fd1: mov    rbx,rdi
    0x2436fd4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436fd9: mov    rdi,rbx
    0x2436fdc: pop    rbx
    0x2436fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436fd0";
}
// XP2 pending 0x25af5f0
c6::requirements::CombatAttackerIsPlayer::CombatAttackerIsPlayer() {
    /* XP2 assembly
    0x25af5f0: push   rbx
    0x25af5f1: mov    rbx,rdi
    0x25af5f4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25af5f9: mov    rax,QWORD PTR [rip+0x1564978]        # 3b13f78 <vtable for GameEffects::Requirements::CombatAttackerIsPlayer+0xbe150>
    0x25af600: add    rax,0x10
    0x25af604: mov    QWORD PTR [rbx],rax
    0x25af607: pop    rbx
    0x25af608: ret
    */
    throw "TODO: reconstruct 0x25af5f0";
}
// XP2 pending 0x23b4670
void c6::requirements::CombatAttackerIsPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4670: ret
    */
    throw "TODO: reconstruct 0x23b4670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsPlayer
// XP2 pending 0x2437010
c6::requirements::CombatDefenderIsPlayer::~CombatDefenderIsPlayer() {
    /* XP2 assembly
    0x2437010: push   rbx
    0x2437011: mov    rbx,rdi
    0x2437014: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437019: mov    rdi,rbx
    0x243701c: pop    rbx
    0x243701d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437010";
}
// XP2 pending 0x25b05b0
c6::requirements::CombatDefenderIsPlayer::CombatDefenderIsPlayer() {
    /* XP2 assembly
    0x25b05b0: push   rbx
    0x25b05b1: mov    rbx,rdi
    0x25b05b4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b05b9: mov    rax,QWORD PTR [rip+0x1559710]        # 3b09cd0 <vtable for GameEffects::Requirements::CombatDefenderIsPlayer+0xb3ce8>
    0x25b05c0: add    rax,0x10
    0x25b05c4: mov    QWORD PTR [rbx],rax
    0x25b05c7: pop    rbx
    0x25b05c8: ret
    */
    throw "TODO: reconstruct 0x25b05b0";
}
// XP2 pending 0x23b4830
void c6::requirements::CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4830: ret
    */
    throw "TODO: reconstruct 0x23b4830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsUnitDied
// XP2 pending 0x2437050
c6::requirements::CombatResultsUnitDied::~CombatResultsUnitDied() {
    /* XP2 assembly
    0x2437050: push   rbx
    0x2437051: mov    rbx,rdi
    0x2437054: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437059: mov    rdi,rbx
    0x243705c: pop    rbx
    0x243705d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437050";
}
// XP2 pending 0x25b1570
c6::requirements::CombatResultsUnitDied::CombatResultsUnitDied() {
    /* XP2 assembly
    0x25b1570: push   rbx
    0x25b1571: mov    rbx,rdi
    0x25b1574: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b1579: mov    rax,QWORD PTR [rip+0x1555768]        # 3b06ce8 <vtable for GameEffects::Requirements::CombatResultsUnitDied+0xb0b40>
    0x25b1580: add    rax,0x10
    0x25b1584: mov    QWORD PTR [rbx],rax
    0x25b1587: pop    rbx
    0x25b1588: ret
    */
    throw "TODO: reconstruct 0x25b1570";
}
// XP2 pending 0x23b4a80
void c6::requirements::CombatResultsUnitDied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4a80: ret
    */
    throw "TODO: reconstruct 0x23b4a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatTypeMatches
// XP2 pending 0x2435080
c6::requirements::CombatTypeMatches::~CombatTypeMatches() {
    /* XP2 assembly
    0x2435080: push   rbx
    0x2435081: mov    rbx,rdi
    0x2435084: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435089: mov    rdi,rbx
    0x243508c: pop    rbx
    0x243508d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435080";
}
// XP2 pending 0x25080c0
c6::requirements::CombatTypeMatches::CombatTypeMatches() {
    /* XP2 assembly
    0x25080c0: push   rbx
    0x25080c1: mov    rbx,rdi
    0x25080c4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25080c9: mov    rax,QWORD PTR [rip+0x16068e0]        # 3b0e9b0 <vtable for GameEffects::Requirements::CombatTypeMatches+0xc32b8>
    0x25080d0: add    rax,0x10
    0x25080d4: mov    QWORD PTR [rbx],rax
    0x25080d7: pop    rbx
    0x25080d8: ret
    */
    throw "TODO: reconstruct 0x25080c0";
}
// XP2 pending 0x2378080
void c6::requirements::CombatTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378080: ret
    */
    throw "TODO: reconstruct 0x2378080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatVersusTypeMatches
// XP2 pending 0x2437070
c6::requirements::CombatVersusTypeMatches::~CombatVersusTypeMatches() {
    /* XP2 assembly
    0x2437070: push   rbx
    0x2437071: mov    rbx,rdi
    0x2437074: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437079: mov    rdi,rbx
    0x243707c: pop    rbx
    0x243707d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437070";
}
// XP2 pending 0x25b1d50
c6::requirements::CombatVersusTypeMatches::CombatVersusTypeMatches() {
    /* XP2 assembly
    0x25b1d50: push   rbx
    0x25b1d51: mov    rbx,rdi
    0x25b1d54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b1d59: mov    rax,QWORD PTR [rip+0x1567a10]        # 3b19770 <vtable for GameEffects::Requirements::CombatVersusTypeMatches+0xc34e8>
    0x25b1d60: add    rax,0x10
    0x25b1d64: mov    QWORD PTR [rbx],rax
    0x25b1d67: pop    rbx
    0x25b1d68: ret
    */
    throw "TODO: reconstruct 0x25b1d50";
}
// XP2 pending 0x23b4c80
void c6::requirements::CombatVersusTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4c80: ret
    */
    throw "TODO: reconstruct 0x23b4c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DistrictTypeMatches
// XP2 pending 0x24350a0
c6::requirements::DistrictTypeMatches::~DistrictTypeMatches() {
    /* XP2 assembly
    0x24350a0: push   rbx
    0x24350a1: mov    rbx,rdi
    0x24350a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24350a9: mov    rdi,rbx
    0x24350ac: pop    rbx
    0x24350ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24350a0";
}
// XP2 pending 0x250c3a0
c6::requirements::DistrictTypeMatches::DistrictTypeMatches() {
    /* XP2 assembly
    0x250c3a0: push   rbx
    0x250c3a1: mov    rbx,rdi
    0x250c3a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x250c3a9: mov    rax,QWORD PTR [rip+0x1607da0]        # 3b14150 <vtable for GameEffects::Requirements::DistrictTypeMatches+0xc8898>
    0x250c3b0: add    rax,0x10
    0x250c3b4: mov    QWORD PTR [rbx],rax
    0x250c3b7: pop    rbx
    0x250c3b8: ret
    */
    throw "TODO: reconstruct 0x250c3a0";
}
// XP2 pending 0x2379600
void c6::requirements::DistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379600: ret
    */
    throw "TODO: reconstruct 0x2379600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAgeMatches
// XP2 pending 0x2437090
c6::requirements::OpponentEraAgeMatches::~OpponentEraAgeMatches() {
    /* XP2 assembly
    0x2437090: push   rbx
    0x2437091: mov    rbx,rdi
    0x2437094: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437099: mov    rdi,rbx
    0x243709c: pop    rbx
    0x243709d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437090";
}
// XP2 pending 0x25b5760
c6::requirements::OpponentEraAgeMatches::OpponentEraAgeMatches() {
    /* XP2 assembly
    0x25b5760: push   rbx
    0x25b5761: mov    rbx,rdi
    0x25b5764: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b5769: mov    rax,QWORD PTR [rip+0x1558318]        # 3b0da88 <vtable for GameEffects::Requirements::OpponentEraAgeMatches+0xb7590>
    0x25b5770: add    rax,0x10
    0x25b5774: mov    QWORD PTR [rbx],rax
    0x25b5777: pop    rbx
    0x25b5778: ret
    */
    throw "TODO: reconstruct 0x25b5760";
}
// XP2 pending 0x23b6230
void c6::requirements::OpponentEraAgeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6230: push   rbx
    0x23b6231: mov    rbx,rdi
    0x23b6234: lea    rsi,[rip+0xae9a12]        # 2e9fc4d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa51d>
    0x23b623b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b6240: lea    rsi,[rip+0xae9a1c]        # 2e9fc63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa533>
    0x23b6247: mov    rdi,rbx
    0x23b624a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b624f: lea    rsi,[rip+0xbaafc8]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x23b6256: mov    rdi,rbx
    0x23b6259: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b625e: lea    rsi,[rip+0xae9a42]        # 2e9fca7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa577>
    0x23b6265: mov    rdi,rax
    0x23b6268: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b626d: lea    rsi,[rip+0xbc97e9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23b6274: mov    rdi,rax
    0x23b6277: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b627c: lea    rsi,[rip+0xae9a3f]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x23b6283: mov    rdi,rax
    0x23b6286: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b628b: mov    rdi,rax
    0x23b628e: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b6293: mov    rdi,rbx
    0x23b6296: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b629b: mov    rdi,rbx
    0x23b629e: call   1f39c80 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23b62a3: mov    rdi,rbx
    0x23b62a6: pop    rbx
    0x23b62a7: jmp    1ee5580 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGameInterface>()@plt>
    */
    throw "TODO: reconstruct 0x23b6230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAtLeast
// XP2 pending 0x24370b0
c6::requirements::OpponentEraAtLeast::~OpponentEraAtLeast() {
    /* XP2 assembly
    0x24370b0: push   rbx
    0x24370b1: mov    rbx,rdi
    0x24370b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370b9: mov    rdi,rbx
    0x24370bc: pop    rbx
    0x24370bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24370b0";
}
// XP2 pending 0x25b5f40
c6::requirements::OpponentEraAtLeast::OpponentEraAtLeast() {
    /* XP2 assembly
    0x25b5f40: push   rbx
    0x25b5f41: mov    rbx,rdi
    0x25b5f44: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b5f49: mov    rax,QWORD PTR [rip+0x1550050]        # 3b05fa0 <vtable for GameEffects::Requirements::OpponentEraAtLeast+0xaf9c8>
    0x25b5f50: add    rax,0x10
    0x25b5f54: mov    QWORD PTR [rbx],rax
    0x25b5f57: pop    rbx
    0x25b5f58: ret
    */
    throw "TODO: reconstruct 0x25b5f40";
}
// XP2 pending 0x23b65d0
void c6::requirements::OpponentEraAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b65d0: push   rbx
    0x23b65d1: mov    rbx,rdi
    0x23b65d4: lea    rsi,[rip+0xae971a]        # 2e9fcf5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa5c5>
    0x23b65db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b65e0: lea    rsi,[rip+0xae9721]        # 2e9fd08 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa5d8>
    0x23b65e7: mov    rdi,rbx
    0x23b65ea: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b65ef: lea    rsi,[rip+0xa54883]        # 2e0ae79 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xd9>
    0x23b65f6: mov    rdi,rbx
    0x23b65f9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b65fe: lea    rsi,[rip+0xae20d8]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23b6605: mov    rdi,rax
    0x23b6608: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b660d: lea    rsi,[rip+0xae4b8b]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x23b6614: mov    rdi,rax
    0x23b6617: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23b661c: mov    rdi,rax
    0x23b661f: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b6624: mov    rdi,rbx
    0x23b6627: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b662c: mov    rdi,rbx
    0x23b662f: call   1f39c80 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23b6634: mov    rdi,rbx
    0x23b6637: pop    rbx
    0x23b6638: jmp    1ee5580 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGameInterface>()@plt>
    */
    throw "TODO: reconstruct 0x23b65d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsBarbarian
// XP2 pending 0x24370d0
c6::requirements::OpponentIsBarbarian::~OpponentIsBarbarian() {
    /* XP2 assembly
    0x24370d0: push   rbx
    0x24370d1: mov    rbx,rdi
    0x24370d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370d9: mov    rdi,rbx
    0x24370dc: pop    rbx
    0x24370dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24370d0";
}
// XP2 pending 0x25b6720
c6::requirements::OpponentIsBarbarian::OpponentIsBarbarian() {
    /* XP2 assembly
    0x25b6720: push   rbx
    0x25b6721: mov    rbx,rdi
    0x25b6724: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b6729: mov    rax,QWORD PTR [rip+0x156a810]        # 3b20f40 <vtable for GameEffects::Requirements::OpponentIsBarbarian+0xca888>
    0x25b6730: add    rax,0x10
    0x25b6734: mov    QWORD PTR [rbx],rax
    0x25b6737: pop    rbx
    0x25b6738: ret
    */
    throw "TODO: reconstruct 0x25b6720";
}
// XP2 pending 0x23b67a0
void c6::requirements::OpponentIsBarbarian::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b67a0: ret
    */
    throw "TODO: reconstruct 0x23b67a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsDistrict
// XP2 pending 0x2435100
c6::requirements::OpponentIsDistrict::~OpponentIsDistrict() {
    /* XP2 assembly
    0x2435100: push   rbx
    0x2435101: mov    rbx,rdi
    0x2435104: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435109: mov    rdi,rbx
    0x243510c: pop    rbx
    0x243510d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435100";
}
// XP2 pending 0x2512e20
c6::requirements::OpponentIsDistrict::OpponentIsDistrict() {
    /* XP2 assembly
    0x2512e20: push   rbx
    0x2512e21: mov    rbx,rdi
    0x2512e24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2512e29: mov    rax,QWORD PTR [rip+0x15f9d10]        # 3b0cb40 <vtable for GameEffects::Requirements::OpponentIsDistrict+0xc0dd8>
    0x2512e30: add    rax,0x10
    0x2512e34: mov    QWORD PTR [rbx],rax
    0x2512e37: pop    rbx
    0x2512e38: ret
    */
    throw "TODO: reconstruct 0x2512e20";
}
// XP2 pending 0x237b380
void c6::requirements::OpponentIsDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b380: ret
    */
    throw "TODO: reconstruct 0x237b380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFortified
// XP2 pending 0x2435120
c6::requirements::OpponentIsFortified::~OpponentIsFortified() {
    /* XP2 assembly
    0x2435120: push   rbx
    0x2435121: mov    rbx,rdi
    0x2435124: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435129: mov    rdi,rbx
    0x243512c: pop    rbx
    0x243512d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435120";
}
// XP2 pending 0x2513600
c6::requirements::OpponentIsFortified::OpponentIsFortified() {
    /* XP2 assembly
    0x2513600: push   rbx
    0x2513601: mov    rbx,rdi
    0x2513604: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2513609: mov    rax,QWORD PTR [rip+0x16057a0]        # 3b18db0 <vtable for GameEffects::Requirements::OpponentIsFortified+0xccf68>
    0x2513610: add    rax,0x10
    0x2513614: mov    QWORD PTR [rbx],rax
    0x2513617: pop    rbx
    0x2513618: ret
    */
    throw "TODO: reconstruct 0x2513600";
}
// XP2 pending 0x237b430
void c6::requirements::OpponentIsFortified::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b430: ret
    */
    throw "TODO: reconstruct 0x237b430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFreeCity
// XP2 pending 0x24370f0
c6::requirements::OpponentIsFreeCity::~OpponentIsFreeCity() {
    /* XP2 assembly
    0x24370f0: push   rbx
    0x24370f1: mov    rbx,rdi
    0x24370f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370f9: mov    rdi,rbx
    0x24370fc: pop    rbx
    0x24370fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24370f0";
}
// XP2 pending 0x25b6f00
c6::requirements::OpponentIsFreeCity::OpponentIsFreeCity() {
    /* XP2 assembly
    0x25b6f00: push   rbx
    0x25b6f01: mov    rbx,rdi
    0x25b6f04: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b6f09: mov    rax,QWORD PTR [rip+0x155adb8]        # 3b11cc8 <vtable for GameEffects::Requirements::OpponentIsFreeCity+0xbb530>
    0x25b6f10: add    rax,0x10
    0x25b6f14: mov    QWORD PTR [rbx],rax
    0x25b6f17: pop    rbx
    0x25b6f18: ret
    */
    throw "TODO: reconstruct 0x25b6f00";
}
// XP2 pending 0x23b6a20
void c6::requirements::OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6a20: ret
    */
    throw "TODO: reconstruct 0x23b6a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsMinorCiv
// XP2 pending 0x2437110
c6::requirements::OpponentIsMinorCiv::~OpponentIsMinorCiv() {
    /* XP2 assembly
    0x2437110: push   rbx
    0x2437111: mov    rbx,rdi
    0x2437114: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437119: mov    rdi,rbx
    0x243711c: pop    rbx
    0x243711d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437110";
}
// XP2 pending 0x25b76e0
c6::requirements::OpponentIsMinorCiv::OpponentIsMinorCiv() {
    /* XP2 assembly
    0x25b76e0: push   rbx
    0x25b76e1: mov    rbx,rdi
    0x25b76e4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b76e9: mov    rax,QWORD PTR [rip+0x1553a70]        # 3b0b160 <vtable for GameEffects::Requirements::OpponentIsMinorCiv+0xb48e8>
    0x25b76f0: add    rax,0x10
    0x25b76f4: mov    QWORD PTR [rbx],rax
    0x25b76f7: pop    rbx
    0x25b76f8: ret
    */
    throw "TODO: reconstruct 0x25b76e0";
}
// XP2 pending 0x23b6bb0
void c6::requirements::OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6bb0: ret
    */
    throw "TODO: reconstruct 0x23b6bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsOtherReligion
// XP2 pending 0x2435140
c6::requirements::OpponentIsOtherReligion::~OpponentIsOtherReligion() {
    /* XP2 assembly
    0x2435140: push   rbx
    0x2435141: mov    rbx,rdi
    0x2435144: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435149: mov    rdi,rbx
    0x243514c: pop    rbx
    0x243514d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435140";
}
// XP2 pending 0x2513de0
c6::requirements::OpponentIsOtherReligion::OpponentIsOtherReligion() {
    /* XP2 assembly
    0x2513de0: push   rbx
    0x2513de1: mov    rbx,rdi
    0x2513de4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2513de9: mov    rax,QWORD PTR [rip+0x15fa748]        # 3b0e538 <vtable for GameEffects::Requirements::OpponentIsOtherReligion+0xc2610>
    0x2513df0: add    rax,0x10
    0x2513df4: mov    QWORD PTR [rbx],rax
    0x2513df7: pop    rbx
    0x2513df8: ret
    */
    throw "TODO: reconstruct 0x2513de0";
}
// XP2 pending 0x237b530
void c6::requirements::OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b530: ret
    */
    throw "TODO: reconstruct 0x237b530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsStronger
// XP2 pending 0x2435160
c6::requirements::OpponentIsStronger::~OpponentIsStronger() {
    /* XP2 assembly
    0x2435160: push   rbx
    0x2435161: mov    rbx,rdi
    0x2435164: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435169: mov    rdi,rbx
    0x243516c: pop    rbx
    0x243516d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435160";
}
// XP2 pending 0x25145c0
c6::requirements::OpponentIsStronger::OpponentIsStronger() {
    /* XP2 assembly
    0x25145c0: push   rbx
    0x25145c1: mov    rbx,rdi
    0x25145c4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25145c9: mov    rax,QWORD PTR [rip+0x1609c40]        # 3b1e210 <vtable for GameEffects::Requirements::OpponentIsStronger+0xd2208>
    0x25145d0: add    rax,0x10
    0x25145d4: mov    QWORD PTR [rbx],rax
    0x25145d7: pop    rbx
    0x25145d8: ret
    */
    throw "TODO: reconstruct 0x25145c0";
}
// XP2 pending 0x237b740
void c6::requirements::OpponentIsStronger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b740: ret
    */
    throw "TODO: reconstruct 0x237b740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitDomainMatches
// XP2 pending 0x24351a0
c6::requirements::OpponentUnitDomainMatches::~OpponentUnitDomainMatches() {
    /* XP2 assembly
    0x24351a0: push   rbx
    0x24351a1: mov    rbx,rdi
    0x24351a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351a9: mov    rdi,rbx
    0x24351ac: pop    rbx
    0x24351ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24351a0";
}
// XP2 pending 0x2515580
c6::requirements::OpponentUnitDomainMatches::OpponentUnitDomainMatches() {
    /* XP2 assembly
    0x2515580: push   rbx
    0x2515581: mov    rbx,rdi
    0x2515584: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2515589: mov    rax,QWORD PTR [rip+0x15fac90]        # 3b10220 <vtable for GameEffects::Requirements::OpponentUnitDomainMatches+0xc4058>
    0x2515590: add    rax,0x10
    0x2515594: mov    QWORD PTR [rbx],rax
    0x2515597: pop    rbx
    0x2515598: ret
    */
    throw "TODO: reconstruct 0x2515580";
}
// XP2 pending 0x237b9c0
void c6::requirements::OpponentUnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b9c0: ret
    */
    throw "TODO: reconstruct 0x237b9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitPromotionClassMatches
// XP2 pending 0x24351c0
c6::requirements::OpponentUnitPromotionClassMatches::~OpponentUnitPromotionClassMatches() {
    /* XP2 assembly
    0x24351c0: push   rbx
    0x24351c1: mov    rbx,rdi
    0x24351c4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351c9: mov    rdi,rbx
    0x24351cc: pop    rbx
    0x24351cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24351c0";
}
// XP2 pending 0x2515d60
c6::requirements::OpponentUnitPromotionClassMatches::OpponentUnitPromotionClassMatches() {
    /* XP2 assembly
    0x2515d60: push   rbx
    0x2515d61: mov    rbx,rdi
    0x2515d64: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2515d69: mov    rax,QWORD PTR [rip+0x15f3478]        # 3b091e8 <vtable for GameEffects::Requirements::OpponentUnitPromotionClassMatches+0xbcf40>
    0x2515d70: add    rax,0x10
    0x2515d74: mov    QWORD PTR [rbx],rax
    0x2515d77: pop    rbx
    0x2515d78: ret
    */
    throw "TODO: reconstruct 0x2515d60";
}
// XP2 pending 0x237bb90
void c6::requirements::OpponentUnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bb90: ret
    */
    throw "TODO: reconstruct 0x237bb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTagMatches
// XP2 pending 0x24351e0
c6::requirements::OpponentUnitTagMatches::~OpponentUnitTagMatches() {
    /* XP2 assembly
    0x24351e0: push   rbx
    0x24351e1: mov    rbx,rdi
    0x24351e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351e9: mov    rdi,rbx
    0x24351ec: pop    rbx
    0x24351ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24351e0";
}
// XP2 pending 0x2516540
c6::requirements::OpponentUnitTagMatches::OpponentUnitTagMatches() {
    /* XP2 assembly
    0x2516540: push   rbx
    0x2516541: mov    rbx,rdi
    0x2516544: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2516549: mov    rax,QWORD PTR [rip+0x1606850]        # 3b1cda0 <vtable for GameEffects::Requirements::OpponentUnitTagMatches+0xd0a18>
    0x2516550: add    rax,0x10
    0x2516554: mov    QWORD PTR [rbx],rax
    0x2516557: pop    rbx
    0x2516558: ret
    */
    throw "TODO: reconstruct 0x2516540";
}
// XP2 pending 0x237bd60
void c6::requirements::OpponentUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bd60: ret
    */
    throw "TODO: reconstruct 0x237bd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTypeMatches
// XP2 pending 0x2435200
c6::requirements::OpponentUnitTypeMatches::~OpponentUnitTypeMatches() {
    /* XP2 assembly
    0x2435200: push   rbx
    0x2435201: mov    rbx,rdi
    0x2435204: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435209: mov    rdi,rbx
    0x243520c: pop    rbx
    0x243520d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435200";
}
// XP2 pending 0x2516d20
c6::requirements::OpponentUnitTypeMatches::OpponentUnitTypeMatches() {
    /* XP2 assembly
    0x2516d20: push   rbx
    0x2516d21: mov    rbx,rdi
    0x2516d24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2516d29: mov    rax,QWORD PTR [rip+0x1609600]        # 3b20330 <vtable for GameEffects::Requirements::OpponentUnitTypeMatches+0xd3ec8>
    0x2516d30: add    rax,0x10
    0x2516d34: mov    QWORD PTR [rbx],rax
    0x2516d37: pop    rbx
    0x2516d38: ret
    */
    throw "TODO: reconstruct 0x2516d20";
}
// XP2 pending 0x237bef0
void c6::requirements::OpponentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bef0: ret
    */
    throw "TODO: reconstruct 0x237bef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentWasKilled
// XP2 pending 0x2437130
c6::requirements::OpponentWasKilled::~OpponentWasKilled() {
    /* XP2 assembly
    0x2437130: push   rbx
    0x2437131: mov    rbx,rdi
    0x2437134: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437139: mov    rdi,rbx
    0x243713c: pop    rbx
    0x243713d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437130";
}
// XP2 pending 0x25b7ed0
c6::requirements::OpponentWasKilled::OpponentWasKilled() {
    /* XP2 assembly
    0x25b7ed0: push   rbx
    0x25b7ed1: mov    rbx,rdi
    0x25b7ed4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b7ed9: mov    rax,QWORD PTR [rip+0x1553340]        # 3b0b220 <vtable for GameEffects::Requirements::OpponentWasKilled+0xb48c8>
    0x25b7ee0: add    rax,0x10
    0x25b7ee4: mov    QWORD PTR [rbx],rax
    0x25b7ee7: pop    rbx
    0x25b7ee8: ret
    */
    throw "TODO: reconstruct 0x25b7ed0";
}
// XP2 pending 0x23b6cf0
void c6::requirements::OpponentWasKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6cf0: push   rbx
    0x23b6cf1: mov    rbx,rdi
    0x23b6cf4: lea    rsi,[rip+0xae90bb]        # 2e9fdb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa686>
    0x23b6cfb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b6d00: lea    rsi,[rip+0xae90c2]        # 2e9fdc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa699>
    0x23b6d07: mov    rdi,rbx
    0x23b6d0a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b6d0f: mov    rdi,rbx
    0x23b6d12: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b6d17: mov    rdi,rbx
    0x23b6d1a: pop    rbx
    0x23b6d1b: jmp    1f63770 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICombatResultsInterface>()@plt>
    */
    throw "TODO: reconstruct 0x23b6cf0";
}
#endif // XP2 scaffold
