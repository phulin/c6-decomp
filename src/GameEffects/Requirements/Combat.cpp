#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "Simulation/Initialization/UnitType.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/Combat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <type_traits>

namespace Simulation::Requirements {

CombatConstant::CombatConstant(CombatConditions& data) : data_(data) {}

namespace {
using Int = std::int32_t;
using Proposal = GameEffects::ProposedCombat;
using RangedOperations::Slot;
using Alliance = CombatConditions::Alliance;

GameEffects::RequirementState constant(bool value) { return value ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet; }

int player_id(const GameEffects::ModifierObjectReference& context) {
    const auto* view = context ? context->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
    const auto* player = view ? view->GetPlayer() : nullptr;
    return player ? player->GetID() : -1;
}

const Initialization::Initializer* initializer(const GameEffects::ModifierObjectReference& context) {
    const auto* view = dynamic_cast<const Modifiers::Events::GameContext*>(context.get());
    return view ? view->GetInitializer() : nullptr;
}

const Proposal* proposed(const GameEffects::ModifierObjectReference& subject) {
    const auto* view = subject ? subject->QueryInterface<GameEffects::IProposedCombatInterface>() : nullptr;
    return view ? view->GetCombat() : nullptr;
}

std::optional<Alliance> alliance(const GameEffects::ModifierObjectReference& context) {
    const auto* view = context ? context->QueryInterface<GameEffects::IAllianceInterface>() : nullptr;
    if (!view) return {};
    const auto [a, b, type] = view->GetAlliance();
    return Alliance{int(a), int(b)};
}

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

// MeleeUnit stores the participant key. Resolve it in the proposal's own world
// so preview units never borrow a matching ID from the live roster.
const GameCore::Definition::Unit* opponent_definition(const GameEffects::RequirementParameters& params) {
    const auto player = player_id(params.Context);
    const auto* combat = proposed(params.Subject);
    if (player == -1 || !combat) return nullptr;
    const auto* member = opponent(*combat, player).unit;
    if (!member) return nullptr;
    const auto* object = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(params.Subject.get());
    const auto* objects = object ? object->Objects() : nullptr;
    const auto* units = params.GameEffects.units();
    auto* grants = objects ? &objects->world.grants : units ? &units->grants : nullptr;
    if (!grants) return nullptr;
    const auto owner = grants->players.find(member->owner);
    if (owner == grants->players.end()) return nullptr;
    const auto* unit = owner->second.FindByID(member->id);
    using GameCore::Context::Globals;
    if (!unit || !Globals::GetContext() || !Globals::GetDefinitions()) return nullptr;
    return GameCore::Definitions::GetUnitDefinitions().At(unit->GetType());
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

const PlotUnit* CombatConditions::OpponentUnit(const GameEffects::RequirementParameters& p) const {
    const auto player = player_id(p.Context);
    const auto* proposal = proposed(p.Subject);
    return player != -1 && proposal ? Unit(opponent(*proposal, player).unit) : nullptr;
}

const Initialization::UnitType* CombatConditions::OpponentDefinition(const GameEffects::RequirementParameters& p) const {
    const auto* unit = OpponentUnit(p);
    return unit ? unit->GetDefinition(units.Grants()) : nullptr;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24fd020
AttackerPlotRequirement::AttackerPlotRequirement(Simulation::Requirements::CombatConditions& data) : data_(data) {}

// Linux XP2 RVA 0x24fcf80
AttackerPlotImprovementDefenseStrength::AttackerPlotImprovementDefenseStrength(
    Simulation::Requirements::CombatConditions& data)
    : AttackerPlotRequirement(data) {}

// Linux XP2 RVA 0x24fd840
AttackerPlotImprovementTypeMatches::AttackerPlotImprovementTypeMatches(
    Simulation::Requirements::CombatConditions& data)
    : AttackerPlotRequirement(data) {}

// Linux XP2 RVA 0x2385df0
const char* PlayerIsAttacking::GetTypeName() { return "REQUIREMENT_PLAYER_IS_ATTACKING"; }

// Linux XP2 RVA 0x2385e10
bool PlayerIsAttacking::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* combat = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(player != -1 && combat && combat->PlayerIsAttacking(player)));
    return true;
}

// Linux XP2 RVA 0x237b8b0
const char* OpponentIsWounded::GetTypeName() { return "REQUIREMENT_OPPONENT_IS_WOUNDED"; }

// Linux XP2 RVA 0x237b8d0
bool OpponentIsWounded::OnInitialize(const RequirementParameters& params) {
    ArgumentProcessor arguments(params);
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* combat = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(player != -1 && combat && combat->PlayerIsAttacking(player) &&
        combat->defender && combat->defender->damage > 0));
    return true;
}

// Linux XP2 RVA 0x23961b0
const char* UnitDamageMinimum::GetTypeName() { return "REQUIREMENT_UNIT_DAMAGE_MINIMUM"; }

// Linux XP2 RVA 0x23961d0
bool UnitDamageMinimum::OnInitialize(const RequirementParameters& params) {
    const auto minimum = ArgumentProcessor(params).GetNumericValue("MinimumAmount", 0) >> 8;
    const auto* combat = Simulation::Requirements::proposed(params.Subject);
    if (!combat) return false;
    SetState(Simulation::Requirements::constant(combat->defender && combat->defender->damage >= minimum));
    return true;
}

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
const char* CombatTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2378090
bool CombatTypeMatches::OnInitialize(const RequirementParameters& params) {
    const ArgumentProcessor arguments(params);
    const auto type = GameCore::Utilities::MakeHash(arguments.GetStringValue("CombatType", "").c_str());
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(proposal && std::uint32_t(proposal->type) == type));
    return true;
}

// Linux XP2 RVA 0x23795f0
const char* DistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2379610
bool DistrictTypeMatches::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto& plots = data->units.plots;
    const auto type = int(ArgumentProcessor(params).GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    const auto* view = params.Subject ? params.Subject->QueryInterface<IDistrictInterface>() : nullptr;
    const auto* district = view ? view->GetDistrict() : nullptr;
    SetState(Simulation::Requirements::constant(district && plots.terrain.world.build.yields.defs.AreSameOrReplacement(
        district->GetType(), type)));
    return true;
}

// Linux XP2 RVA 0x237b370
const char* OpponentIsDistrict::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_DISTRICT";
}

// Linux XP2 RVA 0x237b390
bool OpponentIsDistrict::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).district));
    return true;
}

// Linux XP2 RVA 0x237b420
const char* OpponentIsFortified::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FORTIFIED";
}

// Linux XP2 RVA 0x237b440
bool OpponentIsFortified::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    const auto* unit = player != -1 && proposal && proposal->PlayerIsAttacking(player)
        ? data->Unit(proposal->defender) : nullptr;
    SetState(Simulation::Requirements::constant(unit && Simulation::Fortify::GetFortifyTurns(unit->operations) > 0));
    return true;
}

// Linux XP2 RVA 0x237b520
const char* OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b540
bool OpponentIsOtherReligion::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    const bool different = player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).Matches(
        [&](int other) {
            return ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes(player), GameCore::PlayerTypes(other));
        });
    SetState(different ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet);
    return true;
}

// Linux XP2 RVA 0x237b6a0
bool OpponentIsOtherReligion::ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes first,
                                                                     GameCore::PlayerTypes second) {
    const auto* proposal = dynamic_cast<const Objects::ProposedCombat*>(GetSubject().get());
    if (!proposal || !proposal->Objects()) return false;
    const auto& world = proposal->Objects()->world;
    const auto following = [&](GameCore::PlayerTypes player) {
        const auto& religion = world.grants.players.at(int(player)).religion;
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
const char* OpponentUnitDomainMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES";
}

// Linux XP2 RVA 0x237b9d0
bool OpponentUnitDomainMatches::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto domain = ArgumentProcessor(params).GetStringValue("UnitDomain", "");
    const auto* def = data->OpponentDefinition(params);
    const auto names = data->units.domain_names;
    SetState(Simulation::Requirements::constant(def && std::uint32_t(def->domain) < names.size() && names[def->domain] == domain));
    return true;
}

// Linux XP2 RVA 0x237bb80
const char* OpponentUnitPromotionClassMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x237bba0
bool OpponentUnitPromotionClassMatches::OnInitialize(const RequirementParameters& params) {
    const auto promotion_class = ArgumentProcessor(params).GetStringValue("UnitPromotionClass", "");
    const auto* def = Simulation::Requirements::opponent_definition(params);
    const auto* actual = def ? def->GetPromotionClass() : nullptr;
    SetState(Simulation::Requirements::constant(actual && promotion_class == actual));
    return true;
}

// Linux XP2 RVA 0x237bd50
const char* OpponentUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x237bd70
bool OpponentUnitTagMatches::OnInitialize(const RequirementParameters& params) {
    const auto tag = ArgumentProcessor(params).GetStringValue("Tag", "");
    const auto* def = Simulation::Requirements::opponent_definition(params);
    const auto* tags = def ? GameCore::Context::Globals::GetTags() : nullptr;
    SetState(Simulation::Requirements::constant(tags && tags->HasTag(def->GetTypeHash(), tag)));
    return true;
}

// Linux XP2 RVA 0x237bee0
std::string_view OpponentUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x237bf00
bool OpponentUnitTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto type = data_.units.Arguments(p).type;
    const auto player = data_.Player(p.context);
    const auto* proposal = data_.proposal(p.subject);
    const auto* unit = player != -1 && proposal ? data_.Unit(Simulation::Requirements::opponent(*proposal, player).unit) : nullptr;
    SetState(Simulation::Requirements::constant(unit && unit->GetType() ==
        data_.units.Grants().players.at(unit->GetOwner()).GetBuildUnit(type)));
    return true;
}

// Linux XP2 RVA 0x23af830
const char* AllianceAtWarWithCombatTarget::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET";
}

// Linux XP2 RVA 0x23af850
bool AllianceAtWarWithCombatTarget::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto pair = Simulation::Requirements::alliance(params.Context);
    const auto* proposal = pair ? Simulation::Requirements::proposed(params.Subject) : nullptr;
    bool at_war = false;
    if (proposal) {
        const auto& game = data->units.Grants().game;
        const auto target = [&](Simulation::Requirements::Side participant) {
            const auto owner = participant.DistrictFirst();
            return Simulation::Requirements::outside(*pair, owner) && Simulation::Requirements::valid(game, owner) ? owner : -1;
        };
        auto player = target(Simulation::Requirements::side(*proposal, true));
        // The defending-unit path also checks for an attacking unit at 0x23af985.
        if (player == -1 && (proposal->defending_district_owner || proposal->attacker))
            player = target(Simulation::Requirements::side(*proposal, false));
        const auto* relations = data->units.plots.relations;
        at_war = player != -1 && (game.IsMinor(player) || game.IsMajor(player)) && relations &&
                 relations->IsAtWarWith(player, pair->first) && relations->IsAtWarWith(player, pair->second);
    }
    SetState(Simulation::Requirements::constant(at_war));
    return true;
}

// Linux XP2 RVA 0x23b4660
const char* CombatAttackerIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4680
bool CombatAttackerIsPlayer::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(player != -1 && proposal &&
                      Simulation::Requirements::side(*proposal, true).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b4820
const char* CombatDefenderIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4840
bool CombatDefenderIsPlayer::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(player != -1 && proposal &&
                      Simulation::Requirements::side(*proposal, false).Owner() == player));
    return true;
}

// Linux XP2 RVA 0x23b48f0
const char* AllianceNotCombatTargetReligion::GetTypeName() {
    return "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION";
}

// Linux XP2 RVA 0x23b4910
bool AllianceNotCombatTargetReligion::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto pair = Simulation::Requirements::alliance(params.Context);
    const auto* proposal = pair ? Simulation::Requirements::proposed(params.Subject) : nullptr;
    const Simulation::Combat::MeleeUnit* enemy = nullptr;
    if (proposal && proposal->type == Simulation::Combat::CombatType::religious && proposal->attacker) {
        if (Simulation::Requirements::outside(*pair, proposal->attacker->owner)) enemy = proposal->attacker;
        else if (proposal->defender && Simulation::Requirements::outside(*pair, proposal->defender->owner)) enemy = proposal->defender;
    }
    GameEffects::RequirementState result = GameEffects::RequirementState::NeverMet;
    if (enemy) {
        const auto& world = data->units.plots.terrain.world.build.game;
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
const char* CombatVersusTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23b4c90
bool CombatVersusTypeMatches::OnInitialize(const RequirementParameters& params) {
    const auto type = GameCore::Utilities::MakeHash(ArgumentProcessor(params).GetStringValue("CombatVersusType", "").c_str());
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    SetState(Simulation::Requirements::constant(proposal && proposal->GetVersusType() == type));
    return true;
}

// Linux XP2 RVA 0x23b6220
const char* OpponentEraAgeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AGE_MATCHES";
}

// Linux XP2 RVA 0x23b62b0
bool OpponentEraAgeMatches::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    const auto age = ArgumentProcessor(params).GetStringValue("Type", "NONE");
    if (age == "NONE") m_Type = -1;
    else if (age == "DARK") m_Type = -2;
    else if (age == "GOLDEN") m_Type = -3;
    else return false;
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    bool matches = false;
    if (player != -1 && proposal) {
        const auto other = Simulation::Requirements::opponent(*proposal, player);
        const auto id = other.DistrictFirst();
        if (const auto* eras = data->eras ? data->eras(params.Subject) : nullptr) {
            if (m_Type == -2) matches = eras->HasDarkAge(id);
            else if (m_Type == -3) matches = eras->HasGoldenAge(id);
            else matches = !eras->HasGoldenAge(id) && !eras->HasDarkAge(id);
        }
    }
    SetState(Simulation::Requirements::constant(matches));
    return true;
}

// Linux XP2 RVA 0x23b65c0
const char* OpponentEraAtLeast::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x23b6640
bool OpponentEraAtLeast::OnInitialize(const RequirementParameters& params) {
    const auto* data = params.GameEffects.GetRequirementSystem().combat;
    if (!data) return false;
    m_MinimumEra = GameCore::EraTypes(ArgumentProcessor(params).GetDefinitionIndex(
        "MinimumEraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    const auto* unit = data->OpponentUnit(params);
    const auto type = unit ? unit->GetType() : -1;
    const auto era = type != -1 ? Simulation::RangedOperations::GetEraOfPrereqs(data->units.Grants(), type) : -1;
    SetState(Simulation::Requirements::constant(era != -1 && era >= int(m_MinimumEra)));
    return true;
}

// Linux XP2 RVA 0x23b6790
const char* OpponentIsBarbarian::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_BARBARIAN";
}

// Linux XP2 RVA 0x23b67b0
bool OpponentIsBarbarian::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    if (player == -1) return false;
    if (!params.Subject) return false;
    const auto* combat = params.Subject->TryQueryInterface<IProposedCombatInterface>();
    const auto* record = params.Subject->TryQueryInterface<ICombatResultsInterface>();
    const auto* proposal = combat ? combat->GetCombat() : nullptr;
    const auto* game = Simulation::Requirements::initializer(params.Context);
    if (!game) return false;
    if (proposal) {
        SetState(Simulation::Requirements::constant(Simulation::Requirements::opponent(*proposal, player).Matches([&](int id) { return game->IsBarbarian(id); })));
    } else if (record && record->GetCombatResults()) {
        const auto* results = record->GetCombatResults();
        const auto attacker = results->GetCombatMember(Simulation::RangedOperations::Slot::attacker)->GetPlayer();
        const auto defender = results->GetCombatMember(Simulation::RangedOperations::Slot::defender)->GetPlayer();
        SetState(Simulation::Requirements::constant((player == attacker && game->IsBarbarian(defender)) ||
                          (player == defender && game->IsBarbarian(attacker))));
    } else return false;
    return true;
}

// Linux XP2 RVA 0x23b6a10
const char* OpponentIsFreeCity::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FREE_CITY";
}

// Linux XP2 RVA 0x23b6a30
bool OpponentIsFreeCity::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    if (player == -1) return false;
    const auto* combat = params.Subject ? params.Subject->TryQueryInterface<IProposedCombatInterface>() : nullptr;
    const auto* proposal = combat ? combat->GetCombat() : nullptr;
    if (!proposal) return false;
    const auto* game = Simulation::Requirements::initializer(params.Context);
    if (!game) return false;
    SetState(Simulation::Requirements::constant(Simulation::Requirements::opponent(*proposal, player).Matches([&](int id) { return game->IsFreeCities(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ba0
const char* OpponentIsMinorCiv::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_MINOR_CIV";
}

// Linux XP2 RVA 0x23b6bc0
bool OpponentIsMinorCiv::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* proposal = Simulation::Requirements::proposed(params.Subject);
    const auto* game = Simulation::Requirements::initializer(params.Context);
    SetState(Simulation::Requirements::constant(game && player != -1 && proposal && Simulation::Requirements::opponent(*proposal, player).Matches(
        [&](int id) { return game->IsMinor(id); })));
    return true;
}

// Linux XP2 RVA 0x23b6ce0
const char* OpponentWasKilled::GetTypeName() {
    return "REQUIREMENT_OPPONENT_WAS_KILLED";
}

// Linux XP2 RVA 0x23b6d20
bool OpponentWasKilled::OnInitialize(const RequirementParameters& params) {
    const auto player = Simulation::Requirements::player_id(params.Context);
    const auto* record = params.Subject ? params.Subject->QueryInterface<ICombatResultsInterface>() : nullptr;
    const auto* results = record ? record->GetCombatResults() : nullptr;
    const auto* a = results ? Simulation::Requirements::result_unit(results->GetUnit(Simulation::RangedOperations::Slot::attacker)) : nullptr;
    const auto* d = results ? Simulation::Requirements::result_unit(results->GetUnit(Simulation::RangedOperations::Slot::defender)) : nullptr;
    SetState(Simulation::Requirements::constant(player != -1 && a && d &&
        ((a->GetOwner() == player && d->health.IsDead()) || (d->GetOwner() == player && a->health.IsDead()))));
    return true;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace {
using namespace GameEffects::Requirements;
using CombatRequirements = NativeRequirements<
        PlayerIsAttacking, OpponentIsWounded, UnitDamageMinimum,
        CombatTypeMatches, DistrictTypeMatches, OpponentIsDistrict, OpponentIsFortified,
        OpponentIsOtherReligion, OpponentUnitDomainMatches, OpponentUnitPromotionClassMatches,
        OpponentUnitTagMatches, AllianceAtWarWithCombatTarget, CombatAttackerIsPlayer,
        CombatDefenderIsPlayer, AllianceNotCombatTargetReligion, CombatVersusTypeMatches,
        OpponentEraAgeMatches, OpponentEraAtLeast, OpponentIsBarbarian, OpponentIsFreeCity,
        OpponentIsMinorCiv, OpponentWasKilled>;
} // namespace

void RegisterCombatRequirements(GameEffects::RequirementLibrary& library) {
    CombatRequirements::Register(library);
}

bool CombatConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    using namespace GameEffects::Requirements;
    if (CombatRequirements::Contains(type, name) || RegisterLeaf<
        AttackerPlotImprovementDefenseStrength, AttackerPlotImprovementTypeMatches, OpponentIsStronger,
        OpponentUnitTypeMatches, CombatResultsUnitDied>(system, type, name, *this)) {
        system.combat = this;
        return true;
    }
    return emergencies && RegisterLeaf<
        CombatAttackerIsEmergencyMember, CombatDefenderIsEmergencyMember, CombatAttackerIsEmergencyMemberWithScore,
        CombatDefenderIsEmergencyMemberWithScore>(system, type, name, *emergencies);
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af840
void AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25a47f0
AllianceAtWarWithCombatTarget::AllianceAtWarWithCombatTarget() = default;

// Linux XP2 RVA 0x23b4900
void AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25b0d90
AllianceNotCombatTargetReligion::AllianceNotCombatTargetReligion() = default;

// Linux XP2 RVA 0x2374150
void AttackerPlotImprovementDefenseStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2374650
void AttackerPlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b4670
void CombatAttackerIsPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25af5f0
CombatAttackerIsPlayer::CombatAttackerIsPlayer() = default;

// Linux XP2 RVA 0x23b4830
void CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25b05b0
CombatDefenderIsPlayer::CombatDefenderIsPlayer() = default;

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

// Linux XP2 RVA 0x25b1d50
CombatVersusTypeMatches::CombatVersusTypeMatches() = default;

// Linux XP2 RVA 0x2379600
void DistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x250c3a0
DistrictTypeMatches::DistrictTypeMatches() = default;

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

// Linux XP2 RVA 0x25b5760
OpponentEraAgeMatches::OpponentEraAgeMatches() = default;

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

// Linux XP2 RVA 0x25b5f40
OpponentEraAtLeast::OpponentEraAtLeast() = default;

// Linux XP2 RVA 0x23b67a0
void OpponentIsBarbarian::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25b6720
OpponentIsBarbarian::OpponentIsBarbarian() = default;

// Linux XP2 RVA 0x237b380
void OpponentIsDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2512e20
OpponentIsDistrict::OpponentIsDistrict() = default;

// Linux XP2 RVA 0x237b430
void OpponentIsFortified::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2513600
OpponentIsFortified::OpponentIsFortified() = default;

// Linux XP2 RVA 0x23b6a20
void OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25b6f00
OpponentIsFreeCity::OpponentIsFreeCity() = default;

// Linux XP2 RVA 0x23b6bb0
void OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25b76e0
OpponentIsMinorCiv::OpponentIsMinorCiv() = default;

// Linux XP2 RVA 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2513de0
OpponentIsOtherReligion::OpponentIsOtherReligion() = default;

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

// Linux XP2 RVA 0x2515580
OpponentUnitDomainMatches::OpponentUnitDomainMatches() = default;

// Linux XP2 RVA 0x237bb90
void OpponentUnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2515d60
OpponentUnitPromotionClassMatches::OpponentUnitPromotionClassMatches() = default;

// Linux XP2 RVA 0x237bd60
void OpponentUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2516540
OpponentUnitTagMatches::OpponentUnitTagMatches() = default;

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

// Linux XP2 RVA 0x25b7ed0
OpponentWasKilled::OpponentWasKilled() = default;

} // namespace GameEffects::Requirements
