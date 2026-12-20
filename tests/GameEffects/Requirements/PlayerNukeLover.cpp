#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Requirements/PlayerNukeLover.hpp"
#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"

#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "Simulation/Components/Game.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace GameEffects::Requirements;
using GameCore::Context::Globals;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Restore {
    GameCore::Context::Instance* context = Globals::GetContext();
    GameCore::Game::Instance* game = Globals::GetGame();
    ~Restore() {
        Globals::ms_pkCurrentContext = context;
        Globals::ms_pkCurrentGame = game;
    }
};

struct Fixture : Test::PlayerAmountFixture {
    Components::Context parent;
    Components::Game components{parent, {}};
    GameCore::Game::Instance active;
    GameCore::Player::Congress voters[3];
    GameCore::Player::Diplomacy diplomacy[3];
    Score::Player points[3];
    std::optional<GameCore::Player::Scoring> scores[3];
    std::optional<GameCore::Player::Stats> stats[3];
    std::optional<PlayerUpkeep> live[3];

    Fixture() {
        active.components = game.components = &components;
        active.effects = &effects;
        Globals::ms_pkCurrentGame = &active;
        for (int i = 0; i < 3; ++i) {
            const int id = i == 2 ? 63 : i;
            game.player_to_index[id] = i;
            game.player_to_id[id] = id;
            processor.players[id].valid = true;
            auto& p = game.players[id];
            p.id = voters[i].id = diplomacy[i].player = id;
            auto& state = grants.State(id);
            auto& components = live[i].emplace(techs, state.techs, state.treasury, culture,
                                               state.culture, influence, resources);
            components.stats = &stats[i].emplace(state.treasury, voters[i]);
            components.stats->player = &state;
            components.diplomacy = &diplomacy[i];
            components.scoring = &scores[i].emplace(points[i]);
            scores[i]->cached_turn = processor.turn;
            if (i == 0) roster.manager.upkeep = &components;
            else p.upkeep = &components;
        }
        game.lists.majors = {0, 1};
        game.lists.teams[GameCore::TeamTypes(7)] = {&game.players[63], &game.players[0]};
        game.lists.teams[GameCore::TeamTypes(8)] = {&game.players[1]};
    }

    template<class Rule>
    auto create(const Modifiers::Object& context, const Modifiers::Object& subject,
                GameEffects::ArgumentList arguments = {}) {
        auto& system = effects.GetRequirementSystem();
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(
            Rule::GetTypeName(), GameCore::Utilities::MakeHash(Rule::GetTypeName()));
        def->arguments = std::move(arguments);
        system.AddRequirementDefinition(def);
        auto leaf = std::dynamic_pointer_cast<Rule>(system.GetRequirement(context, subject, def->id));
        check(bool(leaf), "factory product");
        return leaf;
    }
};

struct TeamProbe : TeamHasMostWMDCityHits {
    using TeamHasMostWMDCityHits::CheckWMDHitCount;
    using TeamHasMostWMDCityHits::CountTeamScore;
    using TeamHasMostWMDCityHits::CountTeamWMDHits;
    using TeamHasMostWMDCityHits::FindLowestPlayerID;
};

void cityHits(Fixture& f) {
    auto game = std::make_shared<GameEffects::Objects::Game>(f.objects, 0, 0);
    auto team = std::make_shared<GameEffects::Objects::Team>(f.objects, 7);
    auto& signals = f.game.GetSignals();
    auto& a = *f.stats[0];
    auto& b = *f.stats[1];
    auto& c = *f.stats[2];
    {
        auto single = f.create<PlayerHasMostWMDCityHits>(game, f.objects.MakeObject(&f.game.players[0]), {{"MinHitsRequired", "2.75"}});
        auto group = f.create<TeamHasMostWMDCityHits>(game, team, {{"MinHitsRequired", "3"}});
        check(!single->IsMet() && !group->IsMet(), "minimum gates");
        int deliveries = 0;
        auto stop = signals.wmd_city_hits_changed.Subscribe([&](const auto* owner, int hits) {
            check(owner == &f.game.players[0] && hits == 2, "live publisher arguments");
            ++deliveries;
        });
        a.ChangeWMDCityHits(2);
        stop();
        check(deliveries == 1 && single->IsMet() && !group->IsMet(), "fractional minimum and one delivery");
        c.ChangeWMDCityHits(1);
        check(group->IsMet(), "sum all members");
        b.ChangeWMDCityHits(3);
        check(!single->IsMet() && group->IsMet(), "more hits and equal team scores");
        f.scores[1]->cached_score = 7;
        signals.turn_started.Emit(1);
        check(!group->IsMet(), "team loses score tie breaker");
        f.scores[2]->cached_score = 7;
        b.ChangeWMDCityHits(-1);
        check(!single->IsMet() && group->IsMet(), "player loses score tie breaker");
        f.scores[0]->cached_score = 7;
        signals.turn_started.Emit(2);
        check(single->IsMet(), "lowest player ID wins");
        c.ChangeWMDCityHits(9);
        check(single->IsMet(), "nonmajor excluded");
        c.ChangeWMDCityHits(-9);
        b.ChangeWMDCityHits(1);

        TeamProbe probe;
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        GameEffects::RequirementParameters params(f.effects, def, game, team);
        check(probe.Initialize(params) && probe.Initialize(params), "replace team subscriptions");
        const auto* members = team->GetTeamPlayers();
        eastl::vector<const GameCore::Player::List*> ties;
        int hits = -1;
        check(probe.CheckWMDHitCount(hits, ties) && hits == 3 && ties.size() == 2 &&
              std::find(ties.begin(), ties.end(), members) != ties.end(), "team includes itself");
        check(probe.CountTeamScore(members) == 14 && probe.CountTeamWMDHits(members) == 3 &&
              int(probe.FindLowestPlayerID(members)) == 0, "aggregate and minimum in reverse order");
        check(!probe.CountTeamScore(nullptr) && !probe.CountTeamWMDHits(nullptr) &&
              int(probe.FindLowestPlayerID(nullptr)) == -1, "empty team sentinels");
        f.scores[0]->cached_score = -8;
        signals.turn_started.Emit(3);
        check(!group->IsMet(), "signed team comparison");
        b.ChangeWMDCityHits(1);
        check(!probe.CheckWMDHitCount(hits, ties), "higher team total rejects subject");
        check(probe.Initialize(GameEffects::RequirementParameters(f.effects, def, game, game)) &&
              !probe.IsMet(), "missing team interface");
    }
    check(signals.turn_started.Empty() && signals.wmd_city_hits_changed.Empty(), "release hit subscriptions");
}

void nukeLover(Fixture& f) {
    auto& signal = f.game.GetSignals().player_turn_start;
    auto other = f.objects.MakeObject(&f.game.players[1]);
    f.diplomacy[0].nukes_used_against[1] = 1;
    f.diplomacy[2].nukes_used_against[1] = 2;
    auto& known = f.stats[0]->history.observations.known_wmd[1];
    known = 2;
    {
        auto rule = f.create<PlayerNukeLover>(f.objects.MakeObject(&f.game.players[0]), other,
            {{"UsedNukeValue", "2.75"}, {"BuiltNukeValue", "3"}, {"TotalScoreThreshold", "12"}});
        check(!rule->IsMet(), "equality fails above");
        ++known;
        signal.Emit(1);
        check(!rule->IsMet(), "ignore subject turn");
        signal.Emit(0);
        check(rule->IsMet(), "context knowledge and all valid victims including slot 63");
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        def->arguments = {{"BelowThreshold", "true"}, {"TotalScoreThreshold", "6"}};
        GameEffects::RequirementParameters below(f.effects, def, f.recipient, other);
        check(rule->Initialize(below) && !rule->IsMet(), "default weights and equality fails below");
        f.game.player_to_index[63] = -1;
        signal.Emit(0);
        check(rule->IsMet(), "ignore invalid victim");
        check(rule->Initialize(GameEffects::RequirementParameters(f.effects, def, f.recipient, f.recipient))
              && !rule->IsMet(), "self exclusion");
    }
    check(signal.Empty(), "release player subscription");
}
}

int main() {
    try {
        Restore restore;
        auto f = std::make_unique<Fixture>();
        cityHits(*f);
        nukeLover(*f);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
