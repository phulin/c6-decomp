#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/UnitAbility.hpp"

namespace {
namespace req = Simulation::Requirements;
namespace def = GameCore::Definition;
using Modifiers::Object;

struct Rules : OwnerFixture {
    CityTransfer::World transfer{cities};
    CityTransfer::Player owner{transfer, 0};
    CityTransfer::Roster roster{owner};
    Modifiers::GameEventHandler::Movement moved;
    Modifiers::GameEventHandler handler;
    GameCore::Tag::Repository tags;
    def::LeaderCollection leaders;
    def::DifficultyCollection difficulties;
    def::BuildingCollection buildings;
    def::GreatPersonIndividualCollection individuals;
    def::GreatPersonClassCollection classes;
    def::UnitAbilityCollection abilities;
    req::Scenario scenario{objects, handler, tags, leaders, difficulties, buildings, individuals, classes, abilities};
    GameEffects::RequirementSystem registry;
    Object player, soldier, capital;
    int serial = 0;
    GameCore::Game::Signals& signals = game.GetSignals();

    Rules() {
        handler.BindMovement(moved);
        game.players[0].initialized = true;
        game.player_to_id[0] = game.player_to_index[0] = 0;
        player = objects.MakeObject(&game.players[0]);
        unit.operations.SetLocation(p.location);
        soldier = objects.MakeObject(&unit);
        city.identity.location = {9, 14};
        capital = objects.MakeObject(&city);
        check(!scenario.Register(registry, 123, "UNKNOWN"), "unknown requirement");
    }

    req::Leaf make(const Object& subject, const char* type, Modifiers::ModifierArguments args = {}) {
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        row->id = type + std::to_string(++serial);
        row->type = GameCore::Utilities::MakeHash(type);
        row->arguments.assign(args.begin(), args.end());
        check(scenario.Register(registry, row->type, type), "registration");
        registry.AddRequirementDefinition(row);
        return registry.GetRequirement(player, subject, row->id);
    }

    void leader(const char* type) {
        auto row = std::make_unique<def::Leader>();
        row->m_LeaderType = type;
        row->m_LeaderTypeHash = GameCore::Utilities::MakeHash(type);
        config.slots[0].leader_name = type;
        config.slots[0].leader = row->GetLeaderTypeHash();
        leaders.push_back(std::move(row));
    }
};

void constants() {
    Rules f;
    check(f.make(f.player, "REQUIREMENT_MET")->GetState() == GameEffects::RequirementState::Met &&
          f.make(f.player, "REQUIREMENT_NOT_MET")->GetState() == GameEffects::RequirementState::NotMet, "ordinary constant states");
    f.city.original_capital = true;
    auto original = f.make(f.capital, "REQUIREMENT_CITY_IS_ORIGINAL_CAPITAL");
    check(original->GetState() == GameEffects::RequirementState::AlwaysMet, "original capital");
    auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    check(original->Initialize({row, f.capital, f.player}) && original->IsMet(), "city context fallback");
    f.city.original_capital = false;
    check(original->IsMet() && original->Initialize({row, f.player, f.capital}) &&
          original->GetState() == GameEffects::RequirementState::NeverMet, "constant until reinitialized");
    row->inverse = true;
    check(original->Initialize({row}) && original->GetState() == GameEffects::RequirementState::AlwaysMet, "inverted absent city");
    f.leader("LEADER_CLEOPATRA");
    f.tags.tag_names = {"PIRATE_CIVILIZATION"};
    f.tags.hash_types = {{f.config.slots[0].leader, 0}};
    f.tags.type_tags = {{0, 0}};
    check(f.make(f.player, "REQUIREMENT_PLAYER_LEADER_TAG_MATCHES",
                 {{"Tag", "PIRATE_CIVILIZATION"}})->GetState() == GameEffects::RequirementState::AlwaysMet, "leader tag");
    check(f.make(f.player, "REQUIREMENT_PLAYER_LEADER_TYPE_MATCHES",
                 {{"LeaderType", "LEADER_CLEOPATRA"}})->IsMet(), "leader name");
    f.config.slots[0].leader_name = "LEADER_AMANITORE";
    check(!f.make(f.soldier, "REQUIREMENT_PLAYER_LEADER_TYPE_MATCHES",
                  {{"LeaderType", "LEADER_CLEOPATRA"}})->IsMet(), "mismatch");
    const Modifiers::ModifierArguments paris{{"X", "9"}, {"Y", "14"}};
    check(f.make(f.capital, "REQUIREMENT_CITY_LOCATION_MATCHES", paris)->IsMet(), "Paris");
    check(!f.make(f.player, "REQUIREMENT_CITY_LOCATION_MATCHES", paris), "requires city");
    check(!f.make(f.capital, "REQUIREMENT_CITY_LOCATION_MATCHES", {{"X", "-9999"}}), "invalid coordinate");
    f.config.game_mode = 0xe9685ee7;
    auto mode = f.make(f.player, "REQUIREMENT_GAME_IS_MULTIPLAYER");
    check(mode->GetState() == GameEffects::RequirementState::NeverMet, "single player");
    f.config.game_mode = 0x0c67cee3;
    static_cast<GameEffects::Requirements::SimpleRequirement&>(*mode).Invalidate();
    check(mode->GetState() == GameEffects::RequirementState::AlwaysMet, "hotseat");
}

void turns() {
    Rules f;
    f.leader("LEADER_MINOR_CIV_VIENNA");
    for (int i = 0; i < 3; ++i) f.difficulties.push_back(std::make_unique<def::Difficulty>());
    auto& p = f.game.players[0];
    p.difficulty = 2;
    p.score = 400;
    auto score = f.make(f.player, "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD",
                        {{"ScoreLowestDifficulty", "200"}, {"IncrementPerDifficulty", "100"},
                         {"ExtraIncrementHighestDifficulty", "0"}});
    auto leader = f.make(f.player, "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED",
                         {{"LeaderType", "LEADER_MINOR_CIV_VIENNA"}});
    check(!score->IsMet() && !leader->IsMet(), "major and initialization gates");
    f.game.initialized = true;
    f.processor.players[0].alive = true;
    f.game.lists.majors = {1};
    f.processor.players[1].valid = true;
    f.game.players[1].id = 1;
    f.signals.player_turn_start.Emit(0);
    check(!score->IsMet(), "other major cannot meet the subject score");
    f.game.lists.majors = {1, 0};
    f.signals.player_turn_start.Emit(1);
    check(score->IsMet() && !leader->IsMet(), "inclusive threshold, Vienna alive");
    p.score = 399;
    f.processor.players[0].alive = false;
    f.signals.player_turn_start.Emit(0);
    check(!score->IsMet() && leader->GetState() == GameEffects::RequirementState::AlwaysMet, "threshold and elimination");
    score.reset();
    leader.reset();
    check(f.signals.player_turn_start.Empty(), "turn subscriptions released");
    auto extra = f.make(f.soldier, "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD");
    check(!extra->IsMet(), "highest difficulty adds default bonus");
    p.score = 400;
    f.signals.player_turn_start.Emit(0);
    check(extra->IsMet(), "default threshold");
}

void alexander() {
    Rules f;
    auto row = std::make_unique<def::GreatPersonIndividual>();
    row->m_GreatPersonIndividualType = "GREAT_PERSON_INDIVIDUAL_ALEXANDER";
    f.individuals.push_back(std::move(row));
    f.classes.push_back(std::make_unique<def::GreatPersonClass>());
    auto ability = std::make_unique<def::UnitAbility>();
    ability->m_UnitAbilityType = "ABILITY_GREAT_GENERAL_SINGLE_STRENGTH";
    f.abilities.push_back(std::move(ability));
    auto general = f.make(f.player, "REQUIREMENT_PLAYER_HAS_GREAT_PERSON",
                          {{"GreatPersonIndividual", "GREAT_PERSON_INDIVIDUAL_ALEXANDER"}});
    auto strength = f.make(f.soldier, "REQUIREMENT_UNIT_HAS_ABILITY",
                           {{"UnitAbilityType", "ABILITY_GREAT_GENERAL_SINGLE_STRENGTH"}});
    GameCore::Unit::Instance other{1, 3, 42};
    f.unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(2), 0);
    f.unit.veteran.abilities = {1};
    auto& s = f.signals;
    s.great_person_created.Emit(&other, 0, 0, 0);
    s.unit_ability_earned.Emit(&other, 0);
    s.unit_ability_earned.Emit(&f.unit, 1);
    check(!general->IsMet() && !strength->IsMet(), "filter owner, component and ability");
    s.great_person_created.Emit(&f.unit, 0, 0, 0);
    s.unit_ability_earned.Emit(&f.unit, 0);
    check(general->IsMet() && strength->IsMet(), "individual and earned ability");
    f.unit.operations.delayed_death = true;
    f.unit.veteran.abilities[0] = 0;
    s.great_person_activated.Emit(&f.unit, 0);
    s.unit_ability_revoked.Emit(&f.unit, 0);
    check(!general->IsMet() && !strength->IsMet(), "delayed death and revoke");
    f.unit.operations.delayed_death = false;
    s.unit_retreated.Emit(&f.unit);
    check(general->IsMet(), "retreat");
    f.unit.EditGreatPerson().Reset();
    s.unit_destroyed.Emit(&f.unit);
    check(!general->IsMet(), "destroyed");
    general.reset();
    strength.reset();
    check(s.great_person_created.Empty() && s.great_person_activated.Empty() && s.unit_retreated.Empty() &&
          s.unit_destroyed.Empty() && s.unit_ability_earned.Empty() && s.unit_ability_revoked.Empty(), "cleanup");
}

void temples() {
    Rules f;
    auto row = std::make_unique<def::Building>();
    row->m_BuildingType = "BUILDING_TEMPLE_AMUN";
    f.buildings.push_back(std::move(row));
    GameCore::Player::Congress voter;
    GameCore::Player::Stats stats{f.grants.State(0).treasury, voter};
    Score::Player score;
    stats.score = &score;
    f.grants.State(0).statistics = &stats;
    GameCore::City::Buildings temples{{{0}}};
    std::vector<Score::CityView> cities(7, {f.city.city, temples});
    auto leaf = f.make(f.player, "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS",
                       {{"BuildingType", "BUILDING_TEMPLE_AMUN"}, {"Amount", "7"}});
    score.cities = cities;
    auto& s = f.signals;
    s.building_constructed.Emit(nullptr, 0, 0, true);
    check(!leaf->IsMet(), "null city");
    s.building_constructed.Emit(&f.city, 2, 0, true);
    check(leaf->IsMet(), "any building change by owner");
    score.cities = score.cities.first(6);
    s.building_destroyed.Emit(&f.city, 0, 0, true);
    check(!leaf->IsMet(), "six temples");
    score.cities = cities;
    s.building_pillage_changed.Emit(&f.city, 0, false);
    check(leaf->IsMet(), "pillage signal");
    leaf.reset();
    check(s.building_constructed.Empty() && s.building_destroyed.Empty() &&
          s.building_pillage_changed.Empty(), "building cleanup");
}

void properties() {
    Rules f;
    const Modifiers::ModifierArguments args{{"PropertyName", "EdgeLordZone"}, {"PropertyMinimum", "1"}};
    check(!f.make(f.player, "REQUIREMENT_PLOT_PROPERTY_MATCHES", args), "plot required");
    auto leaf = f.make(f.soldier, "REQUIREMENT_PLOT_PROPERTY_MATCHES", args);
    f.tile.EditDynamicProperties().SetVariant(GameCore::Utilities::MakeHash("EdgeLordZone"), 1);
    auto& signal = f.signals.plot_property_changed;
    signal.Emit({1, 6}, 0, 0);
    check(!leaf->IsMet(), "other plot");
    signal.Emit(f.p.location, 0, 0);
    check(leaf->IsMet(), "any key on this plot");
    f.unit.operations.SetLocation({1, 6});
    f.moved.Emit(f.unit, f.p.location, {1, 6});
    check(!leaf->IsMet(), "movement rechecks current plot");
    leaf.reset();
    check(signal.Empty(), "property cleanup");
    f.moved.Emit(f.unit, {1, 6}, f.p.location);
}
} // namespace

int main() {
    constants();
    turns();
    alexander();
    temples();
    properties();
}
