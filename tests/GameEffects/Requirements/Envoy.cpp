#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "DiplomaticSubjects.hpp"
#include "EnvoyRequirementFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Envoy.hpp"

#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Effects/EnvoyOrders.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Int = std::int32_t;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    GameCore::Game::DiplomaticRelations game{5};
    GameCore::Player::Diplomacy diplomacy[5];
    GameCore::Player::Instance players[5];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]}, x{players[3]}, y{players[4]};
    const PlayerView* views[5]{&a, &b, &c, &x, &y};
    GameCore::Player::Influence influence[5];
    DismissalCommands::Player levy[5];
    Influence::EnvoyOrders orders{game};
    GameCore::Configuration::Game::Instance configuration;
    Int turn = 7;
    Int majors[3]{0, 1, 2};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(3),
                      std::make_shared<ModifierObject>(0)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->GetInstanceId();
            return std::nullopt;
        },
        [this](Int id) { return id >= 0 && id < 5 ? views[id] : nullptr; },
        nullptr, nullptr, &configuration};
    RelationQueries r{game, turn, majors, [](Int) { return true; }};
    EnvoyQueries envoys{r, orders};

    Fixture() {
        for (Int id = 0; id < 5; ++id) {
            players[id].id = diplomacy[id].player = id;
            game.players[id] = &diplomacy[id];
            auto kind = id < 3 ? Influence::Kind::major : Influence::Kind::minor;
            levy[id].level = Influence::CivilizationLevel{id < 3, id >= 3};
            orders.players.emplace(id, Influence::EnvoyPlayer{influence[id], levy[id], kind});
            orders.alive.push_back(id);
        }
    }
};

void shared() {
    Fixture f;
    auto& game = f.game;
    check(game.SharesSuzerain(1, 1) && game.GetSharesSuzerainTurn(1, 1) == -1 &&
          !game.SharesSuzerain(1, 0) && game.GetSharesSuzerainTurn(0, 1) == -1, "unset pairs");
    game.SetSharesSuzerain(1, 0, true, 10);
    check(game.SharesSuzerain(0, 1) && game.GetSharesSuzerainTurn(1, 0) == 10 &&
          !game.SharesSuzerain(1, 2), "symmetric value and turn");
    game.SetSharesSuzerain(0, 1, true, 12);
    check(game.GetSharesSuzerainTurn(1, 0) == 12, "refresh date even on same value");
    game.SetSharesSuzerain(0, 1, false, 15);
    check(!game.SharesSuzerain(1, 0) && game.GetSharesSuzerainTurn(0, 1) == 15, "stop sharing");
}

void tokens() {
    Fixture f;
    auto live = std::make_unique<Test::EnvoyRequirementFixture>(f.orders);
    auto params = live->parameters(3, 0);
    GameEffects::Requirements::PlayerHasGivenInfluenceTokens two, zero;
    check(zero.Initialize(params) && zero.IsMet(), "default zero minimum");
    params.Definition->EditArguments().emplace_back("MinimumTokens", "2.99609375");
    check(two.Initialize(params) && !two.IsMet(), "positive threshold");
    auto& x = f.orders.players.at(3);
    x.received[0] = 1;
    x.virtual_tokens[0] = 1;
    live->signals.gave_influence_token.Emit(0, 4, 1, 0, true);
    check(!two.IsMet() && two.Test() == GameEffects::RequirementState::Met, "different recipient");
    live->signals.gave_influence_token.Emit(1, 3, -3, 1, false);
    check(two.IsMet(), "other sender triggers recount including virtual tokens");
    x.virtual_tokens[0] = 0;
    two.OnPlayerGaveInfluenceToken(live->game.GetPlayer(0), live->game.GetPlayer(3));
    check(!two.IsMet(), "token loss");
    params.Context.reset();
    check(zero.Initialize(params) && !zero.IsMet(), "missing context");
}

void suzerain() {
    Fixture f;
    auto live = std::make_unique<Test::EnvoyRequirementFixture>(f.orders);
    auto params = live->parameters(3, 0);
    auto& players = live->game.players;
    GameEffects::Requirements::PlayerIsSuzerain current;
    check(current.Initialize(params) && current.Test() == GameEffects::RequirementState::NotMet, "no suzerain");
    f.levy[3].suzerain = 0;
    live->signals.gave_influence_token.Emit(0, 4, 1, -1, false);
    check(!current.IsMet(), "other city");
    live->signals.gave_influence_token.Emit(1, 3, 1, -1, false);
    check(current.IsMet(), "direct suzerain");
    f.levy[3].suzerain = 1;
    current.OnPlayerGaveInfluenceToken(&players[0], &players[3]);
    check(!current.IsMet(), "changed suzerain");
    namespace col = Modifiers::Collections;
    auto source = std::make_shared<Test::AllianceSubject>(42, col::AllianceReference{1, 0, 2});
    auto definition = std::make_shared<Modifiers::DefinitionRef>(std::make_shared<GameEffects::SimpleModifierDefinition>());
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain> factory;
    auto sharing = factory.Create({live->effects, definition, live->player(0)});
    live->processor.turn = f.orders.turn = f.turn;
    check(sharing && sharing->Apply(source, 0) && sharing->Remove(source, 0) &&
          f.game.GetSharesSuzerainTurn(0, 1) == -1, "missing alliance interface succeeds without a write");
    check(sharing->Initialize({live->effects, definition, source}) && source.use_count() >= 2 &&
          sharing->Apply(live->player(0), 0) && source->calls == 2 &&
          f.game.GetSharesSuzerainTurn(0, 1) == f.turn && current.Test() == GameEffects::RequirementState::Met,
          "effect owner supplies the two sharing players");
    live->signals.alliance_declared.Emit(&players[0], &players[2], 0);
    check(!current.IsMet(), "only the live suzerain's alliances trigger a refresh");
    live->signals.alliance_declared.Emit(&players[1], &players[2], 0);
    check(current.IsMet(), "shared suzerain");
    live->processor.turn = f.orders.turn = ++f.turn;
    check(sharing->Remove({}, 0) && source->calls == 4 && !f.game.SharesSuzerain(0, 1) &&
          f.game.GetSharesSuzerainTurn(1, 0) == f.turn, "removal queries owner again and uses current turn");
    live->signals.alliance_ended.Emit(&players[0], &players[1], 0);
    check(!current.IsMet(), "sharing ended");
    f.game.SetSharesSuzerain(0, 1, true, f.turn);
    live->signals.alliance_leveled.Emit(players[1], players[0], 2);
    check(current.IsMet(), "level event");
    params.Subject = live->player(4);
    check(current.Initialize(params) && current.Test() == GameEffects::RequirementState::NeverMet, "minor cannot qualify");
    params.Subject.reset();
    check(current.Initialize(params) && current.Test() == GameEffects::RequirementState::NeverMet, "missing subject");
}

void types() {
    Fixture f;
    f.configuration.slots[3].leader = 77;
    f.configuration.slots[4].leader = 78;
    f.envoys.inherited_leader = [](std::uint32_t hash) -> std::optional<Int> {
        if (hash == 77 || hash == 78) return 6;
        return std::nullopt;
    };
    GameEffects::Requirements::PlayerIsSuzerainXType two(f.q, f.envoys, 6, 2 * 256), zero(f.q, f.envoys, 5);
    check(two.Initialize(f.params) && zero.Initialize(f.params) && !zero.IsMet() && !two.IsMet(),
          "zero still requires a suzerain");
    f.levy[3].suzerain = 0;
    f.envoys.token.Emit(f.b, f.y, 1, -1, false);
    check(zero.IsMet() && !two.IsMet(), "unrelated token refreshes all minor counts");
    f.levy[4].suzerain = 0;
    two.OnPlayerGaveInfluenceToken(f.b, f.x);
    check(two.IsMet(), "inherited leader type");
    f.configuration.slots[4].leader = 99;
    check(two.Test() == GameEffects::RequirementState::NotMet, "unknown leader");
    f.configuration.slots[4].leader = 77;
    f.orders.alive.pop_back();
    check(two.Test() == GameEffects::RequirementState::NotMet, "dead minor excluded");
}

void unique_bonus() {
    Fixture f;
    auto live = std::make_unique<Test::EnvoyRequirementFixture>(f.orders);
    auto params = live->parameters(3, 0);
    auto& changed = live->signals.player_suzerain_unique_bonus_disable_changed;
    GameEffects::Requirements::PlayerIsSuzerainBonusEnabled enabled;
    check(enabled.Initialize(params) && enabled.Test() == GameEffects::RequirementState::Met, "enabled");
    f.orders.players.at(3).unique_bonus_disabled = 2;
    changed.Emit(nullptr, true);
    changed.Emit(live->game.GetPlayer(0), true);
    check(enabled.IsMet(), "unrelated change ignored");
    changed.Emit(live->game.GetPlayer(3), false);
    check(!enabled.IsMet(), "live disable count");
    f.orders.players.at(3).unique_bonus_disabled = 0;
    enabled.OnPlayerSuzerainUniqueBonusDisableChanged(live->game.GetPlayer(3), true);
    check(enabled.IsMet(), "reenabled");
    live->game.players[3].game = &live->game;
    GameEffects::EffectParameters effect_params{live->effects, {}, live->player(3)};
    auto disable = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>()
                       .Create(effect_params);
    std::vector<bool> states;
    f.orders.signals.unique_bonus = [&](Int, bool) {
        states.push_back(enabled.IsMet());
    };
    check(disable && disable->SupportsRemove() && disable->Apply(effect_params.Owner, 0) &&
          disable->Apply(effect_params.Owner, 0) && disable->Remove(effect_params.Owner, 0) && !enabled.IsMet() &&
          disable->Remove(effect_params.Owner, 0) && enabled.IsMet() && disable->Remove(effect_params.Owner, 0) &&
          f.orders.players.at(3).unique_bonus_disabled == -1 &&
          states == std::vector<bool>{false, false, false, true, true},
          "stacked disable effects notify the live requirement on every signed count change");
    params.Context.reset();
    check(enabled.Initialize(params) && enabled.Test() == GameEffects::RequirementState::NeverMet, "missing player");
}

void competition() {
    Fixture f;
    f.params.context = std::make_shared<ModifierObject>(1);
    GameEffects::Requirements::PlayerCompetingMinors half(f.q, f.envoys, 50 * 256 + 255), any(f.q, f.envoys);
    GameEffects::Requirements::PlayerNotCompetingMinors separate(f.q, f.envoys);
    check(half.Initialize(f.params) && any.Initialize(f.params) && separate.Initialize(f.params) &&
          !half.IsMet() && !any.IsMet() && separate.IsMet(), "no investment");
    auto& x = f.orders.players.at(3);
    x.received[0] = 2;
    f.envoys.token.Emit(f.a, f.x, 2, 0, false);
    check(!any.IsMet() && separate.IsMet(), "context needs tokens");
    x.received[1] = 4;
    f.envoys.token.Emit(f.b, f.x, 4, 1, true);
    check(!any.IsMet() && any.Test() == GameEffects::RequirementState::Met && separate.IsMet() && separate.Test() == GameEffects::RequirementState::NotMet,
          "context token changes leave cached result untouched");
    f.envoys.token.Emit(f.a, f.y, 1, 0, true);
    check(!half.IsMet() && any.IsMet() && !separate.IsMet(), "strict half and any recipient");
    x.virtual_tokens[0] = 1;
    half.OnPlayerGaveInfluenceToken(f.a, f.x, 1);
    check(half.IsMet(), "virtual tokens count");
    x.virtual_tokens[0] = 0;
    x.received[1] = 3;
    check(half.Test() == GameEffects::RequirementState::Met, "truncate percent product");
    x.received[1] = 1 << 30;
    x.received[0] = 0;
    check(half.Test() == GameEffects::RequirementState::Met && separate.Test() == GameEffects::RequirementState::Met, "signed 32-bit product wraps before division");
    x.received[1] = x.received[0] = 3;
    x.kind = Influence::Kind::free_cities;
    check(half.Test() == GameEffects::RequirementState::NotMet && separate.Test() == GameEffects::RequirementState::NotMet, "free cities only in wider scan");
    x.kind = Influence::Kind::barbarian;
    separate.OnPlayerGaveInfluenceToken(f.a, f.x, -1);
    check(separate.IsMet(), "barbarians excluded");
    x.kind = Influence::Kind::minor;
    f.params.context = std::make_shared<ModifierObject>(3);
    x.received[3] = 1;
    check(any.Initialize(f.params) && !any.IsMet() && separate.Initialize(f.params) &&
          !separate.IsMet(), "only competing skips the context's own row");
    f.orders.alive.clear();
    check(half.Test() == GameEffects::RequirementState::NotMet && separate.Test() == GameEffects::RequirementState::Met, "empty roster");
}

void involvement() {
    Fixture f;
    GameEffects::Requirements::PlayerConqueringAllyingMinors involved(f.q, f.envoys);
    GameEffects::Requirements::PlayerNotInvolvedMinors clear(f.q, f.envoys);
    check(involved.Initialize(f.params) && clear.Initialize(f.params) &&
          !involved.IsMet() && clear.IsMet(), "neither war nor occupation nor suzerainty");
    auto& kind = f.orders.players.at(3).kind;
    auto& war = f.game.war_types[f.game.index(0, 3)];
    war = 0;
    f.r.war.Emit(f.b, f.x, 0, false);
    check(!involved.IsMet() && clear.IsMet() && f.envoys.HasActiveDOWOnMinor(0),
          "war between others ignored");
    f.r.war.Emit(f.x, f.a, 0, true);
    check(involved.IsMet() && !clear.IsMet(), "defender also qualifies");
    for (auto excluded : {Influence::Kind::major, Influence::Kind::barbarian, Influence::Kind::free_cities}) {
        kind = excluded;
        check(!f.envoys.HasActiveDOWOnMinor(0), "war status excludes special civilizations");
    }
    kind = Influence::Kind::other;
    check(f.envoys.HasActiveDOWOnMinor(0), "war excludes only three kinds");
    war = -1;
    f.r.peace.Emit(f.x, f.c);
    check(involved.IsMet() && !clear.IsMet(), "peace between others ignored");
    f.r.peace.Emit(f.a, f.x);
    check(!involved.IsMet() && clear.IsMet(), "peace refresh");
    kind = Influence::Kind::free_cities;
    f.levy[3].suzerain = 0;
    f.envoys.token.Emit(f.c, f.x, 1, 2, false);
    check(!involved.IsMet() && clear.IsMet(), "recipient alone does not trigger");
    f.envoys.token.Emit(f.a, f.y, -1, 1, false);
    check(involved.IsMet() && !clear.IsMet(), "suzerain scan includes free cities");
    kind = Influence::Kind::barbarian;
    involved.OnPlayerGaveInfluenceToken(f.a, f.y, 0);
    clear.OnPlayerGaveInfluenceToken(f.a, f.y, 0);
    check(!involved.IsMet() && clear.IsMet(), "barbarian suzerainty ignored");
    f.levy[3].suzerain = -1;
    FoundCity::Player towns;
    GameCore::Player::Religion religion{0};
    auto& city = towns.cities.try_emplace(4, WorkerCityID{0, 4}, religion).first->second;
    f.game.sources[0].cities = &towns;
    for (Int original : {0, 1, 3}) {
        city.identity.original_owner = original;
        check(!f.envoys.HasConqueredMinor(0), "own city, major and barbarian ignored");
    }
    kind = Influence::Kind::free_cities;
    f.orders.alive = {0, 1, 2, 4};
    check(f.envoys.HasConqueredMinor(0), "original owner can be defeated");
    f.game.sources[0].roster = &f.players[0];
    check(!f.envoys.HasConqueredMinor(0), "city outside live roster");
    f.players[0].city_order.push_back(4);
    involved.OnWarDeclared(f.a, f.b, 0);
    clear.OnWarDeclared(f.a, f.b, 0);
    check(involved.IsMet() && !clear.IsMet(), "captured noncapital counts");
    f.players[0].city_order.clear();
    involved.OnPeaceDeclared(f.b, f.a);
    clear.OnPeaceDeclared(f.b, f.a);
    check(!involved.IsMet() && clear.IsMet(), "losing last captured city");
}

void protection() {
    Fixture f;
    GameCore::Player::Treasury treasury{3};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{treasury, congress};
    f.envoys.statistics = [&](Int player) { return player == 3 ? &stats : nullptr; };
    GameEffects::Requirements::PlayerCityStateProtector bounded(f.q, f.envoys, {511, 2 * 256});
    GameEffects::Requirements::PlayerCityStateProtector unbounded(f.q, f.envoys, {5 * 256, 0, true, true});
    check(bounded.Initialize(f.params) && !bounded.IsMet() &&
          unbounded.Initialize(f.params) && unbounded.IsMet(), "independent bounds");
    stats.history.observations.wars[0] = 1;
    f.r.started.Emit(&f.a);
    check(!bounded.IsMet(), "only context turn");
    f.r.started.Emit(&f.x);
    check(bounded.IsMet(), "inclusive lower");
    stats.history.observations.wars[0] = 2;
    check(bounded.Test() == GameEffects::RequirementState::Met, "inclusive upper");
    stats.history.observations.wars[0] = 3;
    bounded.OnTurnStarted(f.x);
    check(!bounded.IsMet() && unbounded.Test() == GameEffects::RequirementState::Met, "above upper");
    f.params.subject = f.params.context;
    check(unbounded.Initialize(f.params) && !unbounded.IsMet(), "self excluded");
}

void lahore() {
    Fixture f;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"LeaderType", "LEADER_MINOR_CIV_LAHORE"}};
    f.params.definition = def;
    const auto lahore = GameCore::Utilities::MakeHash("LEADER_MINOR_CIV_LAHORE");
    f.configuration.leaders = {{lahore, 7}, {77, 8}};
    f.configuration.slots[3].leader = 77;
    f.configuration.slots[4].leader = lahore;
    f.levy[3].suzerain = 0;
    f.levy[4].suzerain = 1;
    f.envoys.inherited_leader = [](auto) { return 7; };
    {
        GameEffects::Requirements::PlayerIsSuzerainOfX leaf(f.q, f.envoys);
        check(leaf.Initialize(f.params) && leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet,
              "match exact leader and suzerain on the same minor");
        f.levy[4].suzerain = 0;
        f.envoys.token.Emit(f.b, f.x, 1, -1, false);
        check(leaf.IsMet(), "even an unrelated token invalidates");
        f.orders.alive.pop_back();
        leaf.OnPlayerGaveInfluenceToken(f.a, f.y);
        check(!leaf.IsMet(), "exclude dead minor");
        f.orders.alive.push_back(4);
        f.params.context = f.params.subject;
        f.params.subject = std::make_shared<ModifierObject>(99);
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "unresolved player blocks context fallback");
        f.params.subject.reset();
        check(leaf.Initialize(f.params) && leaf.IsMet(), "missing interface falls back to context");
        f.configuration.leaders.erase(lahore);
        check(leaf.Test() == GameEffects::RequirementState::NotMet, "unresolved configured leader");
        def->arguments.clear();
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing leader is not a wildcard");
        f.params.context.reset();
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "neither object exposes player");
    }
    check(f.envoys.token.Empty(), "disconnect token handler");
}

void capital_bonuses() {
    namespace col = Modifiers::Collections;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    col::Roster roster;
    Modifiers::EffectBindings bindings;
    constexpr auto attach = "MODIFIER_ALL_PLAYERS_ATTACH_MODIFIER";
    constexpr auto capital = "MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_CITY_YIELD_CHANGE";
    for (auto name : {"COLLECTION_ALL_PLAYERS", "COLLECTION_PLAYER_CAPITAL_CITY"})
        bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(
            roster.Factory(MakeHash(name), name).value()));
    bindings.modifiers.rows = {
        {MakeHash("COLLECTION_ALL_PLAYERS"), MakeHash("EFFECT_ATTACH_MODIFIER"), MakeHash(attach)},
        {MakeHash("COLLECTION_PLAYER_CAPITAL_CITY"), MakeHash("EFFECT_ADJUST_CITY_YIELD_CHANGE"), MakeHash(capital)}};
    auto live = std::make_unique<Test::EnvoyRequirementFixture>(f.orders, std::move(bindings));
    auto& effects = live->effects;
    auto& modifiers = effects.GetModifierSystem();
    auto& requirements = effects.GetRequirementSystem();
    Modifiers::EventRules rules{live->objects, modifiers};
    effects.GetGameEventHandler().BindPlayerInitialization(rules, roster);
    live->game.players[3].ever_alive = true;
    auto& city = live->city;
    city.yields.emplace(CityYields{city.city, city.citizens, city.queue, live->yields, city.plot_state});
    col::City home{live->objects.MakeObject(&city), city.key, true};
    col::Player major{live->player(0), 0}, rival{live->player(1), 1}, minor{live->player(3), 3, false, true};
    major.cities = {&home};
    roster.alive = {&major, &rival, &minor};
    roster.player = [&](int id) -> const col::Player* {
        for (auto* p : roster.alive) if (p->id == id) return p;
        return nullptr;
    };

    auto& context = live->catalog.context;
    context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Test::YieldEffectFixture::SetYields({"YIELD_CULTURE", "YIELD_FAITH", "YIELD_SCIENCE", "YIELD_GOLD"});
    auto leaf = [&](std::string id, const char* type, int minimum = 0) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(type));
        if (minimum) definition->arguments.emplace_back("MinimumTokens", std::to_string(minimum));
        requirements.AddRequirementDefinition(definition);
        return id;
    };
    auto set = [&](const std::string& name, std::vector<std::string> members) {
        requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::move(members), name, MakeHash("REQUIREMENTSET_TEST_ALL")));
    };
    const auto peace = leaf("REQUIRES_PLAYER_AT_PEACE", "REQUIREMENT_PLAYER_IS_AT_PEACE");
    for (const auto& [tier, threshold] : {std::pair{"SMALL", 1}, {"MEDIUM", 3}, {"LARGE", 6}}) {
        const auto name = std::string("PLAYER_HAS_") + tier + "_INFLUENCE";
        set(name, {leaf("REQUIRES_" + name, "REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS", threshold), peace});
    }
    set("PLAYER_IS_SUZERAIN", {peace, leaf("REQUIRES_PLAYER_IS_SUZERAIN", "REQUIREMENT_PLAYER_IS_SUZERAIN"),
        leaf("REQUIRES_PLAYER_IS_SUZERAIN_BONUS_ENABLED", "REQUIREMENT_PLAYER_IS_SUZERAIN_BONUS_ENABLED")});
    auto parent = [&](const std::string& name, const std::string& subject, const std::string& child) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = name;
        definition->type = MakeHash(attach);
        definition->subject_set = subject;
        definition->arguments = {{"ModifierId", child}};
        modifiers.AddModifierDefinition(definition);
    };
    struct Bonus { const char* trait; const char* type; int amount; };
    // Four capital links from XP2 gameplay.sqlite.
    const Bonus bonuses[]{{"CULTURAL", "YIELD_CULTURE", 2}, {"RELIGIOUS", "YIELD_FAITH", 2},
                          {"SCIENTIFIC", "YIELD_SCIENCE", 2}, {"TRADE", "YIELD_GOLD", 4}};
    for (int i = 0; i < 4; ++i) {
        const auto& [trait, type, amount] = bonuses[i];
        const auto base = std::string("MINOR_CIV_") + trait;
        auto child = std::make_shared<GameEffects::SimpleModifierDefinition>();
        child->id = base + "_YIELD_FOR_CAPITAL";
        child->type = MakeHash(capital);
        child->arguments = {{"Amount", std::to_string(amount)}, {"YieldType", type}};
        modifiers.AddModifierDefinition(child);
        parent(base + "_SMALL_INFLUENCE_BONUS", "PLAYER_HAS_SMALL_INFLUENCE", child->id);
        const auto leader = MakeHash(("LEADER_" + base).c_str());
        live->config.slots[3].leader = leader;
        live->config.leaders[leader] = i;
        rules.traits.push_back({leader, {}, base + "_SMALL_INFLUENCE_BONUS"});
        roster.player_initialized.Emit(minor);
        check(modifiers.GetModifierOwnedByCount(base + "_SMALL_INFLUENCE_BONUS", minor.object) == 1,
              "minor owns trait parent");
        auto& change = city.yields->effects.at(i).change;
        f.orders.SetTokensReceived(3, 0, 1);
        if (i == 0) {
            check(!change, "contact required");
            f.game.SetHasMet(3, 0, 5);
            live->signals.players_met.Emit(0, 3);
        }
        check(change == amount && modifiers.GetModifierOwnedByCount(child->id, major.object) == 1 &&
              !modifiers.GetModifierOwnedByCount(child->id, rival.object), "major owns only its qualifying child");
        f.game.war_types[f.game.index(3, 0)] = 0;
        live->signals.war_declared.Emit(0, 3, 0, false);
        check(!change && !modifiers.GetModifierOwnedByCount(child->id, major.object), "war removes child");
        f.game.war_types[f.game.index(3, 0)] = -1;
        live->signals.peace_declared.Emit(3, 0);
        check(change == amount, "peace restores child");
        f.orders.SetTokensReceived(3, 0, 0);
        check(!change, "last token lost");
        f.orders.SetVirtualTokensReceived(3, 0, 1);
        check(change == amount, "virtual token reacquires");
        modifiers.ClearModifiers(minor.object);
        check(!change && modifiers.GetAllModifiers().empty(), "parent teardown removes capital yield");
        f.orders.SetVirtualTokensReceived(3, 0, 0);
    }

    // Isolate the higher thresholds with a known reversible child.
    for (auto name : {"PLAYER_HAS_MEDIUM_INFLUENCE", "PLAYER_HAS_LARGE_INFLUENCE", "PLAYER_IS_SUZERAIN"}) {
        parent(name, name, "MINOR_CIV_CULTURAL_YIELD_FOR_CAPITAL");
        check(modifiers.AttachModifier(minor.object, name, true).code == 0, "attach higher requirement set");
    }
    auto& change = city.yields->effects.at(0).change;
    f.orders.SetTokensReceived(3, 0, 2);
    check(!change, "below three");
    f.orders.SetTokensReceived(3, 0, 3);
    check(change == 4, "three tokens plus suzerain");
    f.orders.SetTokensReceived(3, 0, 6);
    check(change == 6, "six tokens");
    f.orders.SetTokensReceived(3, 1, 6);
    check(change == 4, "rival tie removes suzerain");
    f.orders.SetTokensReceived(3, 1, 5);
    check(change == 6, "suzerain regained");
    f.orders.ChangeSuzerainUniqueBonusDisabledCount(3, 1);
    check(change == 4, "unique bonus disabled");
    f.orders.ChangeSuzerainUniqueBonusDisabledCount(3, -1);
    check(change == 6, "unique bonus restored");
    modifiers.ClearModifiers(minor.object);
    check(!change && live->signals.gave_influence_token.Empty() && live->signals.players_met.Empty() &&
          live->signals.player_suzerain_unique_bonus_disable_changed.Empty(), "release nested listeners");
}

void test_constructors() {
    Fixture f;
    Simulation::Test::CheckFreshRequirement(GameEffects::Requirements::PlayerIsSuzerainOfX(f.q, f.envoys));
    check(GameEffects::Requirements::PlayerIsSuzerainOfX::GetTypeName() == "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X", "requirement type");
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlayerCityStateProtector(f.q, f.envoys));
    CheckFreshRequirement(GameEffects::Requirements::PlayerCompetingMinors(f.q, f.envoys));
    CheckFreshRequirement(GameEffects::Requirements::PlayerConqueringAllyingMinors(f.q, f.envoys));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasGivenInfluenceTokens());
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsSuzerain());
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsSuzerainXType(f.q, f.envoys, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerNotCompetingMinors(f.q, f.envoys));
    CheckFreshRequirement(GameEffects::Requirements::PlayerNotInvolvedMinors(f.q, f.envoys));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsSuzerainBonusEnabled());
}

} // namespace

int main() try {
    lahore();
    test_constructors();
    shared();
    capital_bonuses();
    tokens();
    suzerain();
    types();
    unique_bonus();
    competition();
    involvement();
    protection();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
