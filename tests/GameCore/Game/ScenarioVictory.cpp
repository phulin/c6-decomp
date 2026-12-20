#include "GameCore/City/Instance.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameEffects/Requirements/EraIs.hpp"
#include "GameEffects/Requirements/PlayerEnvironment.hpp"
#include "GameEffects/Requirements/PlayerExploitation.hpp"
#include "GameEffects/Requirements/PlayerHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"
#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"
#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameEffects/Requirements/PlayerDominationVictory.hpp"
#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "ConstructionFixture.hpp"
#include "Localization/String.hpp"

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Horde = GameEffects::Requirements::PlayerHasGoldenHordeVictory;
using Stomp = GameEffects::Requirements::PlayerHasCompStompVictory;
using Rivals = GameEffects::Requirements::TeamHasAncientRivalsVictory;
namespace v = GameEffects::Requirements::Victory;

void check(bool success, const char* message) {
    if (!success) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture {
    CityTransfer::World transfers{cities};
    Victory::TeamWorld teams{game, transfers};
    Modifiers::Events::Objects objects{cities, yields};
    ScenarioBindings data{objects, teams};
    GameEffects::RequirementSystem registry;
    GameCore::Game::Signals& events = game.GetSignals();
    GameCore::Map::Player::Visibility::Manager sight{game};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    std::array<Score::Player, 3> inputs;
    std::array<GameCore::Player::Congress, 3> congress;
    std::array<std::optional<GameCore::Player::Stats>, 3> statistics;
    std::array<std::optional<GameCore::Player::Scoring>, 3> scores;
    std::array<std::optional<PlayerUpkeep>, 3> upkeep;
    std::array<Modifiers::Object, 4> subjects;
    unsigned next = 1;

    Fixture() {
        game.grants = &grants;
        transfers.improvements = &builder;
        game.lists.majors = {2, 1, 0};
        game.lists.alive = game.lists.ever_alive = game.allocation = {0, 1, 2, 3};
        game.lists.ever_majors = {0, 1, 2, 4};
        game.EditTeamPlayers(GameCore::TeamTypes(5)) = {&game.players[2], &game.players[0]};
        game.EditTeamPlayers(GameCore::TeamTypes(1)) = {&game.players[1]};
        for (int i = 0; i <= 4; ++i) {
            game.players[i].id = i;
            game.players[i].game = &game;
            game.player_to_id[i] = game.player_to_index[i] = i;
            config.slots[i].team = i == 0 || i == 2 ? 5 : i;
            config.slots[i].level = i == 3 ? Initialization::none : Initialization::major;
            config.slots[i].status = i < 3 ? 3 : 1;
            processor.players[i].valid = true;
            if (i == 4) continue;
            processor.players[i].alive = true;
            subjects[i] = objects.MakeObject(&game.players[i]);
            cities.players[i].peak = 1;
            if (i == 3) continue;
            auto& state = grants.State(i);
            congress[i].id = inputs[i].id = i;
            auto& live = upkeep[i].emplace(techs, state.techs, state.treasury, culture,
                                           state.culture, influence, resources);
            live.scoring = &scores[i].emplace(inputs[i]);
            live.stats = &statistics[i].emplace(state.treasury, congress[i]);
            game.players[i].upkeep = &live;
            scores[i]->cached_turn = processor.turn;
            scores[i]->cached_score = i == 1 ? 100 : 1;
        }
        game.visibility = &sight;
        sight.Initialize(16, 12, true, false);
        city.identity.original_owner = 0;
        city.original_capital = true;
    }

    template<class T>
    std::shared_ptr<T> make(int player, Modifiers::ModifierArguments args = {}) {
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        row->id = std::string(T::GetTypeName()) + std::to_string(next);
        row->arguments.assign(args.begin(), args.end());
        row->type = next++;
        check(data.Register(registry, row->type, T::GetTypeName()), "register scenario requirement");
        registry.AddRequirementDefinition(row);
        auto leaf = registry.GetRequirement(subjects[0], subjects[player], row->id);
        auto result = std::dynamic_pointer_cast<T>(leaf);
        check(bool(result), "bind live requirement");
        return result;
    }

    GameCore::City::Instance& add(int owner, int original, unsigned id) {
        auto& result = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            grants.State(owner).religion).first->second;
        result.identity.original_owner = original;
        return result;
    }
};

void followers() {
    Fixture f;
    const GameCore::Game::ReligionData founded[] = {{1, 0, {1, 1}}, {2, 1, {2, 2}}, {3, 2, {3, 3}}};
    f.religions.religions = founded;
    auto& a = f.city.faith;
    auto& b = f.add(1, 1, 50).faith;
    auto& c = f.add(2, 2, 51).faith;
    GameCore::City::Religion* cities[] = {&a, &b, &c};
    f.religions.ever_alive_cities = cities;
    a.majority = 1;
    b.majority = 2;
    c.majority = 3;
    a.entries = {{GameCore::ReligionTypes(1), 5, GameCore::FixedPoint::FromRaw(500), false}, {GameCore::ReligionTypes(2), 1, GameCore::FixedPoint::FromRaw(100), false}};
    b.entries = {{GameCore::ReligionTypes(2), 5, GameCore::FixedPoint::FromRaw(500), false}};
    c.entries = {{GameCore::ReligionTypes(3), 2, GameCore::FixedPoint::FromRaw(200), false}};
    auto player = f.make<GameEffects::Requirements::PlayerHasMostReligionFollowers>(0);
    auto team = f.make<GameEffects::Requirements::TeamHasMostReligionFollowers>(0);
    int count = -1;
    std::vector<int> tied;
    check(player->CheckFollowerCount(count, tied) && count == 5 && tied == std::vector{1} &&
          !player->IsMet() && team->IsMet(), "majority followers only, individual tie, team lead");
    b.entries = {{GameCore::ReligionTypes(2), 7, GameCore::FixedPoint::FromRaw(700), false}};
    std::vector<const v::Members*> teams;
    check(team->CheckFollowerCount(count, teams) && count == 7 && teams.size() == 1 &&
          team->IsMet() && team->Test() == GameEffects::RequirementState::NotMet, "team tie before turn refresh");
    f.events.turn_started.Emit(7);
    check(!team->IsMet() && !player->CheckFollowerCount(count, tied), "greater rival, tied team");
    b.entries = {{GameCore::ReligionTypes(2), 8, GameCore::FixedPoint::FromRaw(800), false}};
    check(!team->CheckFollowerCount(count, teams), "higher team rejects");
    b.entries = {{GameCore::ReligionTypes(2), 4, GameCore::FixedPoint::FromRaw(400), false}};
    f.events.turn_started.Emit(8);
    check(player->IsMet() && team->IsMet(), "unique leader after turn");
    check(player->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, f.subjects[0]}) &&
          !player->IsMet(), "missing game");
    player.reset();
    team.reset();
    check(f.events.turn_started.Empty(), "follower handles released");
}

void promotions() {
    Fixture f;
    f.grants.types.resize(3);
    f.grants.types[0].promotion_class = "MELEE";
    f.grants.types[1].promotion_class = "melee";
    auto add = [&](int owner, int type, int formation) -> GameCore::Unit::Instance& {
        auto& units = f.grants.State(owner).units;
        auto id = static_cast<Simulation::Movement::Id>(units.size() + 1);
        return units.try_emplace(id, owner, type, id, -1, formation).first->second;
    };
    auto& own = add(0, 0, 1);
    auto& other = add(1, 0, 2);
    auto& ally = add(2, 0, 0);
    auto& unrelated = add(0, 1, 2);
    auto& empty = add(0, 2, 2);
    const Modifiers::ModifierArguments args{{"PromotionClass", "MELEE"}};
    auto player = f.make<GameEffects::Requirements::PlayerHasMostPromotionClass>(0, args);
    auto team = f.make<GameEffects::Requirements::TeamHasMostPromotionClass>(0, args);
    check(!player->IsMet() && !team->IsMet(), "army beats corps, opposing team wins score tie");
    std::vector<const v::Members*> tied;
    int count = 0;
    check(team->CheckUnitCount(count, tied) && count == 3 && tied.size() == 2 &&
          !team->CountTeamScore(nullptr) && !team->CountPromotionClass(nullptr) &&
          team->FindLowestPlayerID(nullptr) == -1, "team ties include own roster");
    f.scores[1]->cached_score = 2;
    f.events.unit_created.Emit(&unrelated, nullptr);
    f.events.unit_destroyed.Emit(&empty);
    check(!team->IsMet() && team->Test() == GameEffects::RequirementState::Met, "different and absent classes ignored");
    f.events.unit_created.Emit(&ally, nullptr);
    check(team->IsMet(), "equal score resolved by lowest member");
    ally.operations.delayed_death = true;
    f.events.unit_destroyed.Emit(&ally);
    check(!team->IsMet(), "departing unit excluded");
    other.military_formation = 1;
    std::vector<int> players;
    check(player->CheckUnitCount(count, players) && count == 2 && players == std::vector{1} &&
          player->Test() == GameEffects::RequirementState::NotMet && team->Test() == GameEffects::RequirementState::Met, "score advantage differs by roster");
    f.scores[1]->cached_score = 1;
    f.events.turn_started.Emit(1);
    check(player->IsMet() && !f.make<GameEffects::Requirements::PlayerHasMostPromotionClass>(1, args)->IsMet(),
          "equal scores use lowest player");
    own.military_formation = 0;
    f.events.unit_created.Emit(&other, nullptr);
    check(!player->IsMet(), "matching opponent creation invalidates");
    other.operations.delayed_death = true;
    f.events.unit_destroyed.Emit(&other);
    check(player->IsMet() && team->IsMet(), "sole leader");
    player.reset();
    team.reset();
    check(f.events.unit_created.Empty() && f.events.unit_destroyed.Empty() &&
          f.events.turn_started.Empty(), "unit handles released");
}

void army() {
    Fixture f;
    auto& a = f.statistics[0]->history.strength[2];
    auto& b = f.statistics[1]->history.strength[2];
    auto rule = f.make<GameEffects::Requirements::PlayerStandingArmyLead>(1, {{"MinimumDelta", "-5"}, {"StrengthRatio", "1.5"}});
    check(!rule->IsMet(), "no armies");
    a = 10;
    b = 14;
    f.events.unit_created.Emit(nullptr, nullptr);
    check(!rule->IsMet(), "delta too small");
    b = 15;
    f.events.unit_promotion_earned.Emit(nullptr, 2);
    check(rule->IsMet(), "inclusive positive ratio and delta");
    a = 20;
    b = 29;
    f.events.unit_destroyed.Emit(nullptr);
    check(!rule->IsMet(), "below positive ratio");
    auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    row->arguments = {{"StrengthRatio", "-2"}};
    a = 20;
    b = 10;
    check(rule->Initialize({row, f.subjects[0], f.subjects[1]}) && rule->IsMet(),
          "negative ratio reverses comparison");
    --a;
    check(rule->Test() == GameEffects::RequirementState::NotMet, "negative ratio misses by one");
    row->arguments = {};
    a = 0;
    b = 5;
    check(rule->Initialize({row, f.subjects[0], f.subjects[1]}) && rule->IsMet(),
          "zero ratio with default delta");
    rule.reset();
    check(f.events.unit_created.Empty() && f.events.unit_promotion_earned.Empty() &&
          f.events.unit_destroyed.Empty(), "army handles released");
}

void observations() {
    Fixture f;
    auto& seen = f.statistics[0]->history.observations;
    seen.parks[1] = 8;
    seen.forests[1] = 3;
    seen.removed[1] = 1;
    auto green = f.make<GameEffects::Requirements::PlayerEnvironment>(1);
    check(!green->IsMet() && !f.make<GameEffects::Requirements::PlayerEnvironment>(0)->IsMet(), "equal threshold and self");
    ++seen.forests[1];
    f.events.player_turn_start.Emit(1);
    check(!green->IsMet() && green->Test() == GameEffects::RequirementState::Met, "subject turn ignored");
    f.events.player_turn_start.Emit(0);
    check(green->IsMet(), "context turn refresh");
    auto below = f.make<GameEffects::Requirements::PlayerEnvironment>(1, {{"BelowThreshold", "1"}, {"ForestPlacedValue", "4"}});
    check(!below->IsMet(), "score 51 above threshold");
    ++seen.removed[1];
    f.events.player_turn_start.Emit(0);
    check(below->IsMet() && !green->IsMet(), "score 46 and exact equality");
    auto& city = f.add(1, 1, 50);
    for (int i = 0; i < 4; ++i) {
        f.cities.plots[i].purchased = city.key;
        f.yields.plots.at(i).terrain = 0;
        f.yields.plots.at(i).improvement = i ? -1 : 0;
    }
    const Modifiers::ModifierArguments args{{"TileExploitationPercentageHighThreshold", "75"},
        {"TileExploitationPercentageLowThreshold", "25"}, {"TileExploitationValue", "10"},
        {"PlotFeaturesRemovedValue", "4"}, {"NationalParksConstructedValue", "1"},
        {"TotalScoreThreshold", "0"}, {"BelowThreshold", "1"}};
    auto exploit = f.make<GameEffects::Requirements::PlayerExploitation>(1, args);
    check(exploit->IsMet() && !f.make<GameEffects::Requirements::PlayerExploitation>(0, args)->IsMet(), "inclusive low and self");
    f.yields.plots.at(1).improvement = 0;
    f.events.player_turn_start.Emit(1);
    check(exploit->IsMet() && exploit->Test() == GameEffects::RequirementState::NotMet, "neutral band equality and turn filtering");
    f.events.player_turn_start.Emit(0);
    check(!exploit->IsMet(), "context refresh");
    --seen.removed[1];
    check(exploit->Test() == GameEffects::RequirementState::Met, "removed minus parks");
    f.yields.plots.at(2).improvement = 0;
    check(exploit->Test() == GameEffects::RequirementState::NotMet, "inclusive high");
    city.queue.effects.delayed_death = true;
    check(exploit->Test() == GameEffects::RequirementState::Met, "absent holdings yield zero percent");
    green.reset();
    below.reset();
    exploit.reset();
    check(f.events.player_turn_start.Empty(), "observation handles released");
}

void chronology() {
    Fixture f;
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras world{f.game, people, f.techs, f.culture, scores};
    GameCore::Definition::EraCollection definitions;
    for (int index = 0; index < 3; ++index) {
        auto row = std::make_unique<GameCore::Definition::Era>();
        row->m_EraType = "ERA_" + std::to_string(index);
        row->SetCollectionIndex(index);
        row->SetChronologyIndex(index ? 4 : 3);
        definitions.push_back(std::move(row));
    }
    f.transfers.eras = &world;
    f.data.era_definitions = &definitions;
    people.current_era = 0;
    auto era = f.make<GameEffects::Requirements::EraIs>(0, {{"EraType", "ERA_1"}});
    check(!era->IsMet() && f.events.player_era_changed.Empty(), "only game era subscribed");
    people.current_era = 2;
    f.events.game_era_changed.Emit(0, 2);
    check(era->IsMet(), "different index with matching chronology");
    people.current_era = 0;
    f.events.game_era_changed.Emit(2, 0);
    f.events.game_era_changed.Emit(0, -1);
    era->OnPlayerChangeEra(1, 2, 0);
    check(era->IsMet() && era->Test() == GameEffects::RequirementState::NotMet, "leaving target does not refresh cached state");
    era->OnPlayerChangeEra(0, 2, 0);
    check(!era->IsMet(), "direct context-player handler");
    people.current_era = -1;
    check(era->Test() == GameEffects::RequirementState::NotMet && !f.make<GameEffects::Requirements::EraIs>(1)->IsMet(), "missing era");
    era.reset();
    check(f.events.game_era_changed.Empty(), "era handle released");
}

void horde() {
    Fixture f;
    auto zero = f.make<Horde>(0);
    check(zero->IsMet() && Horde::GetPlayerScore(f.data, 1) == 100, "all tied, lowest player wins");
    check(!f.make<Horde>(3)->IsMet(), "non-major excluded");
    f.statistics[1]->history.barbarians = 7;
    f.statistics[0]->history.camps = 1;
    f.builder.players[0].AddImprovement(f.p->index);
    check(Horde::GetBarbariansKilledScore(f.data, 1) == 7 &&
          Horde::GetBarbariansCampsClearedScore(f.data, 0) == 3 &&
          Horde::GetUnpillagedImprovementScore(f.data, 0) == 5 && zero->Test() == GameEffects::RequirementState::Met,
          "weighted sum beats individual category");
    f.plot.pillaged = true;
    check(zero->IsMet() && zero->Test() == GameEffects::RequirementState::NotMet, "live pillage, cached leaf before turn");
    f.events.turn_started.Emit(5);
    check(!zero->IsMet(), "game turn invalidates");
    auto& players = f.game.players;
    PlayerStandings points{{&players[1], -5}, {&players[2], -4}, {&players[0], -3}};
    zero->AwardPoints(points, {{&players[2], 1}});
    zero->FilterByHighestScore(points);
    check(points == PlayerStandings{{&players[2], -3}, {&players[0], -3}} && !zero->ContainsPlayer(points, 1),
          "stable signed maximum");
    check(zero->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, f.subjects[0]}) &&
          zero->Test() == GameEffects::RequirementState::NotMet, "absent game context");
    zero.reset();
    check(f.events.turn_started.Empty(), "horde disconnects after reinitialization");
}

void stomp() {
    Fixture f;
    auto one = f.make<Stomp>(1);
    check(!one->IsMet(), "lowest ID wins equal capture counts despite civilization score");
    auto& captured = f.add(1, 4, 50);
    f.add(1, 3, 51);
    f.add(1, 0, 52);
    f.add(1, 1, 53);
    f.add(1, -1, 54);
    f.config.slots[4].nickname = "former";
    check(!Stomp::GetAICitiesCaptured(f.data, 1) && f.data.GetAICitiesCaptured(1, false) == 1,
          "exclude named AI, minor, human, self and missing founders");
    f.config.slots[4].nickname.clear();
    f.events.city_conquered.Emit(4, &captured);
    check(one->IsMet(), "capture from eliminated AI major");
    f.config.slots[2].status = 1;
    f.events.turn_started.Emit(4);
    check(!one->IsMet(), "remaining AI major suppresses victory");
    f.game.lists.majors = {1, 0};
    check(one->Test() == GameEffects::RequirementState::Met, "removed AI no longer blocks");
    captured.queue.effects.delayed_death = true;
    check(one->Test() == GameEffects::RequirementState::NotMet, "departing city excluded");
    check(one->ScoreTieBreaker({{&f.game.players[1], 4}}, 1) == GameEffects::RequirementState::Met && one->ScoreTieBreaker({}, 1) == GameEffects::RequirementState::NotMet,
          "single and empty tiebreaks");
    one.reset();
    check(f.events.turn_started.Empty() && f.events.city_conquered.Empty(), "stomp disconnects");
}

void domination() {
    Fixture f;
    auto& rival = f.add(2, 4, 50);
    rival.original_capital = true;
    f.add(1, 3, 51).original_capital = true;
    f.cities.players[1].peak = 0;
    auto rule = f.make<GameEffects::Requirements::PlayerDominationVictory>(0);
    int current = -1, total = -1;
    check(!rule->IsMet() && rule->GetProgress(current, total) && current == 1 && total == 3,
          "teammate holds eliminated founder capital, unfounded major adds one");
    f.cities.players[1].peak = 1;
    check(rule->Test() == GameEffects::RequirementState::NotMet, "teammate cannot hold a required capital");
    rival.queue.effects.delayed_death = true;
    f.events.city_built.Emit(nullptr, false);
    f.events.player_destroyed.Emit(0);
    auto& other = f.add(1, 1, 52);
    f.events.city_destroyed.Emit(&other);
    f.events.city_razed.Emit(1, &other);
    check(!rule->IsMet() && rule->Test() == GameEffects::RequirementState::AlwaysMet, "unrelated changes ignored");
    f.events.city_razed.Emit(2, &rival);
    check(rule->IsMet() && rule->GetProgress(current, total) && total == 1, "capital raze refresh");
    f.transfers.states[2][50].transferring = true;
    f.events.city_destroyed.Emit(&rival);
    check(!rule->IsMet() && rule->GetProgress(current, total) && total == 2, "transfer still counts");
    f.transfers.states[2][50].transferring = false;
    f.events.city_built.Emit(&f.city, true);
    check(rule->IsMet(), "own city refresh");
    rival.queue.effects.delayed_death = false;
    f.events.city_built.Emit(&rival, false);
    check(!rule->IsMet(), "rival capital restored");
    f.transfers.Destroy(&rival, false);
    check(rule->IsMet(), "destruction publishes delayed death before erasing the record");
    f.cities.players[0].peak = 0;
    f.events.player_destroyed.Emit(2);
    check(!rule->IsMet(), "other removal refresh");
    f.game.lists.alive = {0};
    check(rule->Test() == GameEffects::RequirementState::AlwaysMet, "last player bypasses founding");
    f.game.lists.alive.clear();
    check(rule->Test() == GameEffects::RequirementState::NeverMet && !rule->GetProgress(current, total) && total == 2,
          "empty alive roster preserves outputs");
    check(rule->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>()}) && rule->Test() == GameEffects::RequirementState::NeverMet,
          "missing player interface");
    check(f.events.city_built.Empty() && f.events.city_destroyed.Empty() &&
          f.events.city_razed.Empty() && f.events.player_destroyed.Empty(), "domination disconnects");
}

void teams() {
    Fixture f;
    auto zero = f.make<Rivals>(0);
    check(!zero->IsMet(), "four ties broken by team score sum");
    f.sight.EditVisibility(2).SetGroupRevealed(Visibility::own, 5, true);
    f.events.turn_started.Emit(1);
    check(zero->IsMet() && Rivals::GetNumRevealedHexes(f.data, 2) == 1,
          "teammate reveal wins category");
    f.inputs[1].tiles_pillaged = 500;
    check(zero->Test() == GameEffects::RequirementState::NotMet, "category awards one point regardless of margin");
    f.scores[1]->cached_score = 2;
    check(zero->Test() == GameEffects::RequirementState::Met && !f.make<Rivals>(1)->IsMet(), "lowest player wins, not lowest team");
    f.grants.State(1).culture.repeated = 5;
    check(!Rivals::GetNumCivicsCompleted(f.data, 1) && !Rivals::GetNumWonders(f.data, 1) &&
          Rivals::GetPlayerID(f.data, 2) == 2, "no repeat civics");
    v::TeamScoreVec points;
    v::CalculatePoints(points, f.game.lists.teams, f.data, Rivals::GetScore);
    check(v::GetScoreForTeam(points, f.game, 5) == 1 && v::GetScoreForTeam(points, f.game, 3) == -1 &&
          v::FindLowestPlayerID(f.game.GetTeamPlayers(GameCore::TeamTypes(5))) == 0 && v::FindLowestPlayerID(nullptr) == -1 &&
          !v::CalcTeamPointsSum(nullptr, f.data, Rivals::GetScore), "team identity and absent rows");
    std::vector<const v::Members*> tied;
    int sum = 0;
    check(v::CheckTeamPointsSumLead(f.data, f.subjects[0], f.subjects[0], sum, tied, Rivals::GetScore)
          && sum == 2 && tied == std::vector{&f.game.GetTeamPlayersMap().at(GameCore::TeamTypes(1))}, "equal opponents only");
    f.scores[1]->cached_score = 3;
    check(!v::CheckTeamPointsSumLead(f.data, f.subjects[0], f.subjects[0], sum, tied, Rivals::GetScore)
          && sum == 2 && tied.size() == 1, "higher opponent rejects without clearing output");
    f.scores[1]->cached_score = 2;
    zero.reset();
    auto territory = f.make<GameEffects::Requirements::TeamHasMostTerritory>(0);
    check(territory->IsMet(), "sole territory leader");
    f.yields.plots.at(f.neighbor(0)->index).owner = 1;
    f.events.turn_started.Emit(2);
    check(!territory->IsMet(), "equal scores use lowest team");
    using GameCore::Definition::ScoringLineItem;
    const ScoringLineItem items[] = {
        ScoringLineItem{{Score::scenario1}, 1},
        ScoringLineItem{{Score::scenario2}, 4}};
    f.teams.tie_breakers = items;
    f.inputs[1].scenario1 = 5;
    f.inputs[2].scenario2 = 1;
    check(territory->Test() == GameEffects::RequirementState::Met, "priority-ordered raw team scores");
    territory.reset();
    check(f.events.turn_started.Empty(), "team cleanup");
}

void scoring_callbacks() {
    Fixture f;
    auto* a = &f.game.players[0];
    auto* b = &f.game.players[1];
    auto* c = &f.game.players[2];
    const GameCore::Player::List majors{c, b, a};
    const auto metric = +[](const GameCore::Player::Instance* p) { return -p->GetID(); };
    auto exercise = [&](auto& rule) {
        PlayerStandings points;
        rule.CalculatePoints(points, majors, metric);
        check(points == PlayerStandings{{c, -2}, {b, -1}, {a, 0}}, "metric follows roster order");
        auto* duplicate = &f.game.players[4];
        duplicate->id = 1;
        rule.AwardPoints(points, {{duplicate, 4}, {b, 1}, {duplicate, -4}});
        duplicate->id = 4;
        check(points == PlayerStandings{{c, -2}, {b, 0}, {a, 0}, {duplicate, 0}},
              "award by object identity, accumulate repeated entries");
        rule.FilterByHighestScore(points);
        check(points.size() == 3 && rule.ContainsPlayer(points, 4) && !rule.ContainsPlayer(points, 2),
              "filter preserves ties and membership reads live IDs");
        Localization::String label;
        label << 7;
        rule.AddStatusIcon("leader", GameCore::PlayerTypes(0), label, majors, metric);
        rule.AddStatusIcon("tied", GameCore::PlayerTypes(1), label, majors,
            +[](const GameCore::Player::Instance*) { return -1; });
        rule.AddStatusIcon("missing", GameCore::PlayerTypes(3), label, majors, metric);
        rule.AddStatusIcon("empty", GameCore::PlayerTypes(0), label, {}, {});
        check(label.arguments.size() == 5 && label.arguments[0].integer == 7 &&
              label.arguments[1].name == "leader" && label.arguments[1].kind == 5 &&
              std::string_view(label.arguments[1].text->base.buffer.get()) == "[ICON_CheckSuccess]" &&
              std::string_view(label.arguments[2].text->base.buffer.get()) == "[ICON_Checkmark]" &&
              std::string_view(label.arguments[3].text->base.buffer.get()) == "[ICON_Bolt]" &&
              std::string_view(label.arguments[4].text->base.buffer.get()) == "[ICON_Bolt]",
              "append named leader, tie and absent player status");
    };
    exercise(*f.make<Stomp>(0));
    exercise(*f.make<Horde>(0));

    const auto& teams = f.game.GetTeamPlayersMap();
    const auto* home = f.game.GetTeamPlayers(GameCore::TeamTypes(5));
    const auto* away = f.game.GetTeamPlayers(GameCore::TeamTypes(1));
    v::TeamScoreVec points{{home, 2}}, category{{away, -3}, {home, -3}};
    v::AwardPoints(points, category);
    check(points == v::TeamScoreVec{{home, 3}, {away, 1}}, "each tied roster earns one point");
    std::vector<int> calls;
    check(v::CalcTeamPointsSum(home, [&](auto* player) {
        calls.push_back(player->GetID());
        return player == c ? ~0u : 2u;
    }) == 1 && calls == std::vector{2, 0}, "unsigned team sum follows roster order");
    Localization::String label;
    v::AddStatusIcon("home", GameCore::TeamTypes(5), label, teams, [](auto*) { return 1u; });
    v::AddStatusIcon("away", GameCore::TeamTypes(1), label, teams, [](auto*) { return 0u; });
    v::AddStatusIcon("empty", GameCore::TeamTypes(1), label, {}, {});
    check(label.arguments.size() == 3 && label.arguments[1].name == "away" &&
          std::string_view(label.arguments[0].text->base.buffer.get()) == "[ICON_CheckSuccess]" &&
          std::string_view(label.arguments[1].text->base.buffer.get()) == "[ICON_Checkmark]" &&
          std::string_view(label.arguments[2].text->base.buffer.get()) == "[ICON_Bolt]",
          "team status uses category awards");
    auto highest = f.make<GameEffects::Requirements::PlayerHasHighestScore>(0);
    GameEffects::Requirements::PlayerHasHighestScore::FixedScores fixed{
        {a, FixedPointT<8>::FromRaw(-1)}, {b, FixedPointT<8>::FromRaw(-2)}, {c, FixedPointT<8>::FromRaw(-1)}};
    highest->FilterByHighestScore(fixed);
    check(fixed.size() == 2 && highest->ContainsPlayer(fixed, 2) && !highest->ContainsPlayer(fixed, 1),
          "signed fractional ties");
    f.game.lists.majors.clear();
    check(highest->Test() == GameEffects::RequirementState::NotMet, "empty major list");
}

void highest() {
    Fixture f;
    auto zero = f.make<GameEffects::Requirements::PlayerHasHighestScore>(0);
    check(!zero->IsMet(), "trailing major");
    f.scores[1]->cached_score = 1;
    f.events.player_turn_start.Emit(3);
    check(zero->IsMet(), "any player start, tied score lowest ID");
    using GameCore::Definition::ScoringLineItem;
    const ScoringLineItem items[] = {
        ScoringLineItem{{Score::scenario1}, 1},
        ScoringLineItem{{Score::scenario2}, 4}};
    f.teams.tie_breakers = items;
    f.inputs[0].scenario1 = 8;
    f.inputs[2].scenario2 = 1;
    check(zero->Test() == GameEffects::RequirementState::NotMet && f.make<GameEffects::Requirements::PlayerHasHighestScore>(2)->IsMet(),
          "raw score per player by descending priority");
    f.scores[2]->cached_score = 1 << 23;
    check(zero->Test() == GameEffects::RequirementState::Met, "signed Q8 overflow excludes player");
    zero.reset();
    check(f.events.player_turn_start.Empty() && !f.gameplay.GetCallCount() &&
          !f.map_rng.GetCallCount(), "score cleanup and unchanged RNG");
}
}

int main() {
    followers();
    promotions();
    army();
    observations();
    chronology();
    horde();
    stomp();
    domination();
    teams();
    scoring_callbacks();
    highest();
}
