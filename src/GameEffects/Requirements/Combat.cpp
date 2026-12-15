#include "GameEffects/Requirements/Combat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <type_traits>

namespace Simulation::Requirements {
namespace {
using Int = std::int32_t;
using Proposal = GameEffects::ProposedCombat;
using RangedOperations::Slot;
using Alliance = CombatConditions::Alliance;

GameEffects::RequirementState constant(bool value) { return value ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet; }

bool valid(const Initialization::Initializer& game, Int id) {
    return std::uint32_t(id) <= Initialization::Initializer::scratch_id && game.GetPlayer(id);
}

struct Side {
    const Combat::MeleeUnit* unit;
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

const PlotUnit* result_unit(const RangedOperations::Actor* actor) {
    return actor ? &actor->xp.state.unit : nullptr;
}
} // namespace

CombatArguments CombatConditions::Arguments(const Parameters& p) const {
    return arguments ? arguments(p) : CombatArguments{};
}

Int CombatConditions::Player(const Object& object) const {
    return units.plots.player ? units.plots.player(object) : -1;
}

const PlotUnit* CombatConditions::Unit(const Combat::MeleeUnit* member) const {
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

const Initialization::UnitType* CombatConstant::OpponentDefinition(const Parameters& p) const {
    const auto* unit = OpponentUnit(p);
    return unit ? unit->GetDefinition(data_.units.Grants()) : nullptr;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374930
bool AttackerPlotRequirement::IsFixedPlot() {
    const auto* proposal = data_.proposal(GetSubject());
    return proposal && proposal->attacking_district_owner.has_value();
}

// Linux XP2 RVA 0x2374960
const GameCore::Map::IInstance::Plot* AttackerPlotRequirement::GetPlot() const {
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
bool AttackerPlotRequirement::OnInitialize(const Simulation::Requirements::Parameters& p) {
    movement_.Clear();
    const auto* proposal = data_.proposal(GetSubject());
    if (proposal && proposal->attacker) {
        movement_.handles.push_back(data_.units.plots.unit_moved.Subscribe(
            [this](const Simulation::Requirements::PlotUnit& unit, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(&unit); }));
    }
    return AttackerPlotRequirement_OnInitialize(p);
}

// Linux XP2 RVA 0x2374a70
void AttackerPlotRequirement::OnUnitMoved(const Simulation::Requirements::PlotUnit* moved) {
    if (!moved) return;
    const auto* proposal = data_.proposal(GetSubject());
    const auto* unit = proposal ? proposal->attacker : nullptr;
    if (unit && unit->owner == moved->GetOwner() && unit->id == moved->GetID()) SetState(true);
}

// Linux XP2 RVA 0x2374b00
bool AttackerPlotRequirement::AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

// Linux XP2 RVA 0x2374b10
GameEffects::RequirementState AttackerPlotRequirement::Test() {
    const auto* plot = GetPlot();
    return plot ? TestPlot(plot) : GameEffects::RequirementState::NotMet;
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
bool AttackerPlotImprovementDefenseStrength::AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    amount_ = Simulation::PlayerEffects::AsInt(data_.Arguments(p).amount_q8);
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
GameEffects::RequirementState AttackerPlotImprovementDefenseStrength::TestPlot(const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NeverMet;
    const auto& world = data_.units.plots.terrain.world.build;
    const auto& tile = world.yields.plots.at(plot->index);
    if (tile.IsImprovementPillaged() || tile.GetImprovementType() == -1) return GameEffects::RequirementState::NotMet;
    return amount_ <= world.definitions.at(tile.GetImprovementType()).defense_modifier ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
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
bool AttackerPlotImprovementTypeMatches::AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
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
GameEffects::RequirementState AttackerPlotImprovementTypeMatches::TestPlot(const Plot* plot) {
    const auto& tiles = data_.units.plots.terrain.world.build.yields.plots;
    return plot && tiles.at(plot->index).GetImprovementType() == improvement_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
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
bool CombatTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto owner = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(
        std::const_pointer_cast<GameEffects::IModifierObject>(p.context));
    const GameEffects::ArgumentProcessor arguments(p.definition->GetArguments(), owner);
    const auto type = GameCore::Utilities::MakeHash(arguments.GetStringValue("CombatType", "").c_str());
    const auto subject = std::const_pointer_cast<GameEffects::IModifierObject>(p.subject);
    auto* queried = subject ? subject->QueryInterface(
        GameEffects::IProposedCombatInterface::GetInterfaceTypeId(), true) : nullptr;
    const auto* proposal = queried ? &static_cast<Simulation::Combat::ProposedCombatInterface*>(queried)->GetCombat() : nullptr;
    SetState(Simulation::Requirements::constant(proposal && std::uint32_t(proposal->type) == type));
    return true;
}

// Linux XP2 RVA 0x23795f0
std::string_view DistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2379610
bool DistrictTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto& plots = data_.units.plots;
    const auto type = plots.arguments ? plots.arguments(p).district : -1;
    const auto* district = data_.district ? data_.district(p.subject) : nullptr;
    SetState(Simulation::Requirements::constant(district && plots.terrain.world.build.yields.defs.AreSameOrReplacement(
        district->GetType(), type)));
    return true;
}

// Linux XP2 RVA 0x237b370
std::string_view OpponentIsDistrict::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_DISTRICT";
}

// Linux XP2 RVA 0x237b390
bool OpponentIsDistrict::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(Simulation::Requirements::constant(player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).district));
    return true;
}

// Linux XP2 RVA 0x237b420
std::string_view OpponentIsFortified::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FORTIFIED";
}

// Linux XP2 RVA 0x237b440
bool OpponentIsFortified::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    const auto* unit = player != -1 && proposal && proposal->PlayerIsAttacking(player)
        ? data_.Unit(proposal->defender) : nullptr;
    SetState(Simulation::Requirements::constant(unit && Simulation::Fortify::GetFortifyTurns(unit->operations) > 0));
    return true;
}

// Linux XP2 RVA 0x237b520
std::string_view OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b540
bool OpponentIsOtherReligion::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    const bool different = player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).Matches(
        [&](Int other) { return ArePlayersFollowingDifferentReligions(player, other); });
    SetState(different ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet);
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
bool OpponentIsStronger::OnInitialize(const Simulation::Requirements::Parameters& p) {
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
    SetState(Simulation::Requirements::constant(stronger));
    return true;
}

// Linux XP2 RVA 0x237b9b0
std::string_view OpponentUnitDomainMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES";
}

// Linux XP2 RVA 0x237b9d0
bool OpponentUnitDomainMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const auto names = data_.units.domain_names;
    SetState(Simulation::Requirements::constant(def && std::uint32_t(def->domain) < names.size() && names[def->domain] == args.domain));
    return true;
}

// Linux XP2 RVA 0x237bb80
std::string_view OpponentUnitPromotionClassMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x237bba0
bool OpponentUnitPromotionClassMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const bool present = def && (data_.has_promotion_class ? data_.has_promotion_class(*def)
                                                           : !def->promotion_class.empty());
    SetState(Simulation::Requirements::constant(present && def->promotion_class == args.promotion_class));
    return true;
}

// Linux XP2 RVA 0x237bd50
std::string_view OpponentUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x237bd70
bool OpponentUnitTagMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.units.Arguments(p);
    const auto* def = OpponentDefinition(p);
    const auto* tags = data_.units.plots.tags;
    SetState(Simulation::Requirements::constant(def && tags && tags->HasTag(def->hash, args.tag)));
    return true;
}

// Linux XP2 RVA 0x237bee0
std::string_view OpponentUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x237bf00
bool OpponentUnitTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto type = data_.units.Arguments(p).type;
    const auto* unit = OpponentUnit(p);
    SetState(Simulation::Requirements::constant(unit && unit->GetType() ==
        data_.units.Grants().players.at(unit->GetOwner()).GetBuildUnit(type)));
    return true;
}

// Linux XP2 RVA 0x23af830
std::string_view AllianceAtWarWithCombatTarget::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET";
}

// Linux XP2 RVA 0x23af850
bool AllianceAtWarWithCombatTarget::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto pair = data_.alliance ? data_.alliance(p.context) : std::nullopt;
    const auto* proposal = pair ? data_.proposal(p.subject) : nullptr;
    bool at_war = false;
    if (proposal) {
        const auto& game = data_.units.Grants().game;
        const auto target = [&](Simulation::Requirements::Side participant) {
            const auto owner = participant.DistrictFirst();
            return Simulation::Requirements::outside(*pair, owner) && Simulation::Requirements::valid(game, owner) ? owner : -1;
        };
        auto player = target(Simulation::Requirements::side(*proposal, true));
        // The defending-unit path also checks for an attacking unit at 0x23af985.
        if (player == -1 && (proposal->defending_district_owner || proposal->attacker))
            player = target(Simulation::Requirements::side(*proposal, false));
        const auto* relations = data_.units.plots.relations;
        at_war = player != -1 && (game.IsMinor(player) || game.IsMajor(player)) && relations &&
                 relations->IsAtWarWith(player, pair->first) && relations->IsAtWarWith(player, pair->second);
    }
    SetState(Simulation::Requirements::constant(at_war));
    return true;
}

// Linux XP2 RVA 0x23b4660
std::string_view CombatAttackerIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4680
bool CombatAttackerIsPlayer::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(Simulation::Requirements::constant(Simulation::Requirements::valid(data_.units.Grants().game, player) && proposal &&
                      Simulation::Requirements::side(*proposal, true).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b4820
std::string_view CombatDefenderIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4840
bool CombatDefenderIsPlayer::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(Simulation::Requirements::constant(Simulation::Requirements::valid(data_.units.Grants().game, player) && proposal &&
                      Simulation::Requirements::side(*proposal, false).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b48f0
std::string_view AllianceNotCombatTargetReligion::GetTypeName() {
    return "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION";
}

// Linux XP2 RVA 0x23b4910
bool AllianceNotCombatTargetReligion::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto pair = data_.alliance ? data_.alliance(p.context) : std::nullopt;
    const auto* proposal = pair ? data_.proposal(p.subject) : nullptr;
    const Simulation::Combat::MeleeUnit* enemy = nullptr;
    if (proposal && proposal->type == Simulation::Combat::CombatType::religious && proposal->attacker) {
        if (Simulation::Requirements::outside(*pair, proposal->attacker->owner)) enemy = proposal->attacker;
        else if (proposal->defender && Simulation::Requirements::outside(*pair, proposal->defender->owner)) enemy = proposal->defender;
    }
    GameEffects::RequirementState result = GameEffects::RequirementState::NeverMet;
    if (enemy) {
        const auto& world = data_.units.plots.terrain.world.build.game;
        const auto& grants = world.grants;
        const auto& mover = grants.players.at(enemy->owner).movement.units.at(enemy->id);
        const auto type = GameCore::Unit::Religion::GetReligionType(mover);
        if (Simulation::Requirements::valid(grants.game, pair->first) && Simulation::Requirements::valid(grants.game, pair->second)) {
            const auto first = grants.players.at(pair->first).religion.GetReligionTypeCreated(world.religions);
            const auto second = grants.players.at(pair->second).religion.GetReligionTypeCreated(world.religions);
            if (type != first && type != second) result = GameEffects::RequirementState::Met;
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
bool CombatResultsUnitDied::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.Arguments(p);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const GameCore::Combat::Member* dead = nullptr;
    if (results) {
        const auto* defense = results->GetCombatMember(Simulation::RangedOperations::Slot::defender);
        const auto* attack = results->GetCombatMember(Simulation::RangedOperations::Slot::attacker);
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
    SetState(Simulation::Requirements::constant(match));
    return true;
}

// Linux XP2 RVA 0x23b4c70
std::string_view CombatVersusTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23b4c90
bool CombatVersusTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto type = GameCore::Utilities::MakeHash(data_.Arguments(p).versus_type.c_str());
    const auto* proposal = data_.proposal(p.subject);
    SetState(Simulation::Requirements::constant(proposal && proposal->GetVersusType() == type));
    return true;
}

// Linux XP2 RVA 0x23b6220
std::string_view OpponentEraAgeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AGE_MATCHES";
}

// Linux XP2 RVA 0x23b62b0
bool OpponentEraAgeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto age = data_.Arguments(p).age;
    if (age != "NONE" && age != "DARK" && age != "GOLDEN") return false;
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    bool matches = false;
    if (player != -1 && proposal) {
        const auto other = Simulation::Requirements::opponent(*proposal, player);
        const auto id = other.DistrictFirst();
        if (const auto* eras = data_.eras ? data_.eras(p.subject) : nullptr) {
            if (age == "DARK") matches = eras->HasDarkAge(id);
            else if (age == "GOLDEN") matches = eras->HasGoldenAge(id);
            else matches = !eras->HasGoldenAge(id) && !eras->HasDarkAge(id);
        }
    }
    SetState(Simulation::Requirements::constant(matches));
    return true;
}

// Linux XP2 RVA 0x23b65c0
std::string_view OpponentEraAtLeast::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x23b6640
bool OpponentEraAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto minimum = data_.Arguments(p).minimum_era_type;
    const auto* unit = OpponentUnit(p);
    const auto type = unit ? unit->GetType() : -1;
    const auto era = type != -1 ? Simulation::RangedOperations::GetEraOfPrereqs(data_.units.Grants(), type) : -1;
    SetState(Simulation::Requirements::constant(era != -1 && era >= minimum));
    return true;
}

// Linux XP2 RVA 0x23b6790
std::string_view OpponentIsBarbarian::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_BARBARIAN";
}

// Linux XP2 RVA 0x23b67b0
bool OpponentIsBarbarian::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    if (player == -1) return false;
    const auto* proposal = data_.proposal(p.subject);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const auto& game = data_.units.Grants().game;
    if (proposal) {
        SetState(Simulation::Requirements::constant(Simulation::Requirements::opponent(*proposal, player).Matches([&](Int id) { return game.IsBarbarian(id); })));
    } else if (results) {
        const auto attacker = results->GetCombatMember(Simulation::RangedOperations::Slot::attacker)->GetPlayer();
        const auto defender = results->GetCombatMember(Simulation::RangedOperations::Slot::defender)->GetPlayer();
        SetState(Simulation::Requirements::constant((player == attacker && game.IsBarbarian(defender)) ||
                          (player == defender && game.IsBarbarian(attacker))));
    } else return false;
    return true;
}

// Linux XP2 RVA 0x23b6a10
std::string_view OpponentIsFreeCity::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FREE_CITY";
}

// Linux XP2 RVA 0x23b6a30
bool OpponentIsFreeCity::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    if (player == -1) return false;
    const auto* proposal = data_.proposal(p.subject);
    if (!proposal) return false;
    const auto& game = data_.units.Grants().game;
    SetState(Simulation::Requirements::constant(Simulation::Requirements::opponent(*proposal, player).Matches([&](Int id) { return game.IsFreeCities(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ba0
std::string_view OpponentIsMinorCiv::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_MINOR_CIV";
}

// Linux XP2 RVA 0x23b6bc0
bool OpponentIsMinorCiv::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    SetState(Simulation::Requirements::constant(player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).Matches(
        [&](Int id) { return data_.units.Grants().game.IsMinor(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ce0
std::string_view OpponentWasKilled::GetTypeName() {
    return "REQUIREMENT_OPPONENT_WAS_KILLED";
}

// Linux XP2 RVA 0x23b6d20
bool OpponentWasKilled::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto player = data_.Player(p.context);
    const auto* results = data_.results ? data_.results(p.subject) : nullptr;
    const auto* a = results ? Simulation::Requirements::result_unit(results->GetUnit(Simulation::RangedOperations::Slot::attacker)) : nullptr;
    const auto* d = results ? Simulation::Requirements::result_unit(results->GetUnit(Simulation::RangedOperations::Slot::defender)) : nullptr;
    SetState(Simulation::Requirements::constant(player != -1 && a && d &&
        ((a->GetOwner() == player && d->health.IsDead()) || (d->GetOwner() == player && a->health.IsDead()))));
    return true;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace {
template<class... Leaves, class Data>
bool register_leaf(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name, Data& data) {
    const auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        if constexpr (std::is_constructible_v<T, Data&>)
            system.leaf_types[type].create = [&data] { return std::make_shared<T>(data); };
        else
            system.leaf_types[type].create = [] { return std::make_shared<T>(); };
        return true;
    };
    return (bind.template operator()<Leaves>() || ...);
}
} // namespace

bool CombatConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    if (register_leaf<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Requirements::AttackerPlotImprovementTypeMatches,
        GameEffects::Requirements::CombatTypeMatches, GameEffects::Requirements::DistrictTypeMatches, GameEffects::Requirements::OpponentIsDistrict, GameEffects::Requirements::OpponentIsFortified,
        GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Requirements::OpponentIsStronger, GameEffects::Requirements::OpponentUnitDomainMatches,
        GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Requirements::OpponentUnitTypeMatches,
        GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Requirements::CombatAttackerIsPlayer, GameEffects::Requirements::CombatDefenderIsPlayer,
        GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Requirements::CombatResultsUnitDied, GameEffects::Requirements::CombatVersusTypeMatches,
        GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Requirements::OpponentIsFreeCity,
        GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Requirements::OpponentWasKilled>(system, type, name, *this)) return true;
    return emergencies && register_leaf<GameEffects::Requirements::CombatAttackerIsEmergencyMember, GameEffects::Requirements::CombatDefenderIsEmergencyMember,
        GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore, GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore>(
            system, type, name, *emergencies);
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af840
void AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a47f0
void AllianceAtWarWithCombatTarget::Construct() {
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
    ::xp2::unimplemented(0x25a47f0);
}

// Linux XP2 RVA 0x23b4900
void AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b0d90
void AllianceNotCombatTargetReligion::Construct() {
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
    ::xp2::unimplemented(0x25b0d90);
}

// Linux XP2 RVA 0x2374150
void AttackerPlotImprovementDefenseStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2374650
void AttackerPlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b4670
void CombatAttackerIsPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25af5f0
void CombatAttackerIsPlayer::Construct() {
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
    ::xp2::unimplemented(0x25af5f0);
}

// Linux XP2 RVA 0x23b4830
void CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b05b0
void CombatDefenderIsPlayer::Construct() {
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
    ::xp2::unimplemented(0x25b05b0);
}

// Linux XP2 RVA 0x23b4a80
void CombatResultsUnitDied::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b1570
void CombatResultsUnitDied::Construct() {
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
    ::xp2::unimplemented(0x25b1570);
}

// Linux XP2 RVA 0x2378080
void CombatTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25080c0
CombatTypeMatches::CombatTypeMatches() = default;

// Linux XP2 RVA 0x23b4c80
void CombatVersusTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b1d50
void CombatVersusTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x25b1d50);
}

// Linux XP2 RVA 0x2379600
void DistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x250c3a0
void DistrictTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x250c3a0);
}

// Linux XP2 RVA 0x23b6230
void OpponentEraAgeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("OpponentEraAgeMatches");
    info.Description("Checks whether the opponent is in a Golden or Dark age (or neither)");
    info.Argument("Type")
        .Description("Type of Age: GOLDEN, DARK, NONE")
        .ArgumentType("text")
        .DefaultValue("NONE")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

// XP2 pending 0x25b5760
void OpponentEraAgeMatches::Construct() {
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
    ::xp2::unimplemented(0x25b5760);
}

// Linux XP2 RVA 0x23b65d0
void OpponentEraAtLeast::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("OpponentEraAtLeast");
    info.Description("Checks whether the opponent unit is from this era or later");
    info.Argument("MinimumEra")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

// XP2 pending 0x25b5f40
void OpponentEraAtLeast::Construct() {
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
    ::xp2::unimplemented(0x25b5f40);
}

// Linux XP2 RVA 0x23b67a0
void OpponentIsBarbarian::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b6720
void OpponentIsBarbarian::Construct() {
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
    ::xp2::unimplemented(0x25b6720);
}

// Linux XP2 RVA 0x237b380
void OpponentIsDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2512e20
void OpponentIsDistrict::Construct() {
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
    ::xp2::unimplemented(0x2512e20);
}

// Linux XP2 RVA 0x237b430
void OpponentIsFortified::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2513600
void OpponentIsFortified::Construct() {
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
    ::xp2::unimplemented(0x2513600);
}

// Linux XP2 RVA 0x23b6a20
void OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b6f00
void OpponentIsFreeCity::Construct() {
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
    ::xp2::unimplemented(0x25b6f00);
}

// Linux XP2 RVA 0x23b6bb0
void OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25b76e0
void OpponentIsMinorCiv::Construct() {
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
    ::xp2::unimplemented(0x25b76e0);
}

// Linux XP2 RVA 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2513de0
void OpponentIsOtherReligion::Construct() {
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
    ::xp2::unimplemented(0x2513de0);
}

// Linux XP2 RVA 0x237b740
void OpponentIsStronger::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25145c0
void OpponentIsStronger::Construct() {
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
    ::xp2::unimplemented(0x25145c0);
}

// Linux XP2 RVA 0x237b9c0
void OpponentUnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2515580
void OpponentUnitDomainMatches::Construct() {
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
    ::xp2::unimplemented(0x2515580);
}

// Linux XP2 RVA 0x237bb90
void OpponentUnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2515d60
void OpponentUnitPromotionClassMatches::Construct() {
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
    ::xp2::unimplemented(0x2515d60);
}

// Linux XP2 RVA 0x237bd60
void OpponentUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2516540
void OpponentUnitTagMatches::Construct() {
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
    ::xp2::unimplemented(0x2516540);
}

// Linux XP2 RVA 0x237bef0
void OpponentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2516d20
void OpponentUnitTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x2516d20);
}

// Linux XP2 RVA 0x23b6cf0
void OpponentWasKilled::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("PlayerIsVictorious");
    info.Description("Is the player in the context the victor in the provided combat results?");
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// XP2 pending 0x25b7ed0
void OpponentWasKilled::Construct() {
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
    ::xp2::unimplemented(0x25b7ed0);
}

} // namespace GameEffects::Requirements
