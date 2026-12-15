#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "ResearchFixture.hpp"
#include "GameEffects/Effects/Research.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/Espionage.hpp"
#include "GameCore/Game/GreatPeople.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation::ResearchEffects;
namespace research = Simulation::Research;
namespace civics = Simulation::Civics;
namespace mod = Simulation::Modifiers;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Graph>
Graph& setup_graph(Graph& game) {
    game.definitions = {{100, 0}, {60, 1}, {40, 0}, {20, 2}};
    Simulation::Test::SetResearchNodes(game, {{0}, {1}, {2}, {3, true, -256, {0}}});
    using Type = typename decltype(game.iteration)::value_type;
    game.iteration = {Type{2}, Type{0}, Type{3}, Type{1}};
    game.eras = {{9, {0, 2}}, {3, {1}}, {11, {3}}};
    game.boosts = {{0, 50}, {1, 50}, {2, 50}, {3, 50}};
    return game;
}

struct Fixture {
    GameCore::Game::Techs technologies;
    GameCore::Game::Culture civic_graph;
    GameCore::Player::Techs techs{setup_graph(technologies)};
    GameCore::Player::Culture culture{setup_graph(civic_graph)};
    Simulation::Test::PlayerAmountFixture live;
    Simulation::PlayerUpkeep upkeep{technologies, techs, live.roster.grants.treasury, civic_graph,
                                     culture, live.influence, live.resources};
    research::ResearchEffects& effects = upkeep.research_effects;
    civics::CivicEffects civic_effects{};
    GameCore::Random& gameplay = live.gameplay;
    Player player{technologies, techs, culture, effects};
    Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(42);
    Object other = std::make_shared<GameEffects::Objects::ModifierObject>(91);
    Resolve resolve = [this](const Object& object) { return object == owner ? &player : nullptr; };
    std::vector<Id> completed_techs, completed_civics;
    std::vector<std::pair<Id, Id>> eurekas, inspirations;

    Fixture() {
        live.roster.manager.upkeep = &upkeep;
        live.game.players[0].era = 0;
        using namespace GameCore::Definition;
        for (int i : {0, 1}) {
            auto era = std::make_unique<Era>();
            era->SetEraType(i ? "EARLY" : "LATE");
            era->SetCollectionIndex(i);
            const_cast<EraCollection&>(GameCore::Definitions::GetEraDefinitions()).push_back(std::move(era));
        }
        auto tech = std::make_unique<Technology>();
        tech->SetTechnologyType("TECH_LOCKED");
        tech->SetCollectionIndex(3);
        const_cast<TechnologyCollection&>(GameCore::Definitions::GetTechnologyDefinitions()).push_back(std::move(tech));
        gameplay.Initialize(3);
        culture.effects = &civic_effects;
        effects.report = [this](research::Report event, Id id) {
            if (event == research::Report::completed) completed_techs.push_back(id);
        };
        upkeep.culture_turn.report = [this](civics::Report event, Id id) {
            if (event == civics::Report::completed) completed_civics.push_back(id);
        };
        effects.boost = [this](research::BoostReport event, Id id, Id, Id source) {
            if (event == research::BoostReport::triggered) eurekas.emplace_back(id, source);
        };
        civic_effects.boost = [this](civics::BoostReport event, Id id, Id, Id source) {
            if (event == civics::BoostReport::triggered) inspirations.emplace_back(id, source);
        };
    }

    template<class Product>
    GameEffects::ModifierEffectReference create(GameEffects::ArgumentList args = {}) {
        live.definition->arguments = std::move(args);
        GameEffects::Factories::EffectFactory<Product> factory;
        auto effect = factory.Create(live.params);
        check(effect && !effect->Apply(live.owner, 1) && !effect->Remove(live.owner, 1), Product::GetTypeName());
        live.definition->arguments.clear();
        return effect;
    }

    void rng(std::uint32_t calls, std::uint32_t seed) const {
        check(gameplay.calls == calls && gameplay.seed == seed, "gameplay draw count and seed");
    }
};

template<class T>
void hooks(const T& effect) {
    effect.AttachModifier(7);
    effect.BeforeUpdate(7);
    effect.AfterUpdate(7);
    effect.DetachModifier(7);
}

void steal_boosts() {
    GameCore::Player::Espionage player{0};
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.espionage = &player;
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerStealTechBoosts>(live, nullptr);
    check(effect->Apply(live.recipient, 0) && !player.GetExtraStealTechBoosts(), "default steal count change");
    player.ChangeExtraStealTechBoosts(INT32_MAX);
    live.definition->arguments = {{"Amount", "1.99609375"}};
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) &&
          player.GetExtraStealTechBoosts() == INT32_MIN && effect->Remove(live.recipient, 0) &&
          player.GetExtraStealTechBoosts() == INT32_MAX, "signed wrapping apply and remove");
    live.definition->arguments.front().value = "-0.00390625";
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) &&
          player.GetExtraStealTechBoosts() == INT32_MAX - 1, "negative Q8 steal adjustment");
}

void earned_boosts() {
    using namespace Simulation::GreatPeople;
    GameCore::Game::GreatPeople game;
    GameCore::Player::GreatPeoplePoints points{game, nullptr};
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.great_people.emplace(points, Simulation::PlotYield::YieldTypes{});
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::GrantBoostWithGreatPerson>(live, nullptr);
    check(effect->Apply(live.recipient, 1) && points.earned_boosts.front() == GreatPersonEarnedBoost{-1, true, true},
          "earned boost defaults");
    using namespace GameCore::Definition;
    auto type = std::make_unique<GreatPersonClass>();
    type->SetGreatPersonClassType("ARTIST");
    type->SetCollectionIndex(1);
    const_cast<GreatPersonClassCollection&>(GameCore::Definitions::GetGreatPersonClassDefinitions()).push_back(std::move(type));
    live.definition->arguments = {{"GreatPersonClass", "ARTIST"}, {"TechBoost", "false"}};
    const GreatPersonEarnedBoost row{1, false, true};
    check(row == row && row != GreatPersonEarnedBoost{2, false, true} &&
          row != GreatPersonEarnedBoost{1, true, true} && row != GreatPersonEarnedBoost{1, false, false},
          "all three fields must match");
    points.AddGreatPersonEarnedBoost(1, false, true);
    points.AddGreatPersonEarnedBoost(1, false, false);
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 1) && points.earned_boosts.size() == 4 &&
          points.earned_boosts[1] == row && points.earned_boosts[3] == row, "append duplicate grants");
    check(effect->Remove(live.recipient, 1) && points.earned_boosts ==
          std::vector<GreatPersonEarnedBoost>{{-1, true, true}, {1, false, false}},
          "stable removal of all exact grants");
    points.RemoveGreatPersonEarnedBoost(-1, true, true);
    check(effect->Remove(live.recipient, 1) && points.earned_boosts.size() == 1, "absent grant still succeeds");
}

void adjustments() {
    Fixture f;
    GameEffects::Effects::AdjustCivicBoost civic;
    check(civic.Initialize(f.owner, {.amount_q8 = -257}) && civic.amount == -2,
        "negative Q8 amount rounds down");
    hooks(civic);
    check(f.culture.modified_boost == 0 && civic.Apply(f.resolve) && f.culture.modified_boost == -2,
        "owner inspiration adjustment");
    f.culture.TriggerBoost(f.civic_graph, 0);
    check(f.culture.progress_q8[0] == 48 * 256 && civic.Remove(f.resolve)
        && f.culture.modified_boost == 0 && f.culture.lifetime_culture_q8 == 48 * 256,
        "removal leaves the previous award intact");
    check(civic.Initialize(f.other, {.amount_q8 = 256}) && civic.Apply(f.resolve)
        && f.culture.modified_boost == 0 && civic.Remove(f.resolve), "missing civic owner succeeds");

    GameEffects::Effects::AdjustTechnologyBoost tech;
    check(tech.SupportsRemove() && civic.SupportsRemove(), "boost adjustments support removal");
    check(tech.Initialize(f.owner, {.amount_q8 = 10 * 256 + 255}) && tech.amount == 10,
        "whole technology boost amount");
    hooks(tech);
    check(f.techs.modified_boost == 0 && tech.Apply(f.resolve) && f.techs.modified_boost == 10,
        "owner eureka adjustment");
    f.techs.TriggerBoost(f.technologies, 0);
    check(f.techs.progress_q8[0] == 60 * 256 && tech.Remove(f.resolve) && !f.techs.modified_boost,
        "eureka bonus affects research");
    check(tech.Initialize(f.other, {.amount_q8 = 256}) && tech.Apply(f.resolve)
        && !f.techs.modified_boost && tech.Remove(f.resolve), "missing technology owner succeeds");

    // DynamicModifier applies to a subject that has no player interface.
    check(tech.Initialize(f.owner, {.amount_q8 = 256}), "rebind adjustment");
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->id = "eureka";
    GameEffects::Modifiers::DynamicModifier dynamic(f.owner, def, BindOwner(tech, f.resolve));
    dynamic.SetInstanceId(8);
    dynamic.ApplyEffect(f.other);
    check(f.techs.modified_boost == 1, "retained owner wins over subject");
    dynamic.RemoveEffect(f.other);
    check(!f.techs.modified_boost && civic.Initialize(f.owner, {}) && !civic.amount
        && tech.Initialize(f.owner, {}) && !tech.amount, "zero defaults replace old values");
    f.rng(0, 3);
}

void wonders() {
    Simulation::Test::PlayerAmountFixture live;
    live.gameplay.Initialize(3);
    auto civic = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>(live, "1.99609375");
    check(civic->SupportsRemove()
        && civic->Apply(live.recipient, 0) && live.upkeep.culture.GetFreeCivicBoostWonderEra() == 1,
        "wonder inspiration counter");
    check(civic->Remove(live.recipient, 0) && !live.upkeep.culture.GetFreeCivicBoostWonderEra(), "remove inspiration");
    auto tech = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFreeTechBoostWonderEra>(live, "1");
    live.upkeep.techs.ChangeFreeTechBoostWonderEra(std::numeric_limits<Id>::max());
    check(tech->SupportsRemove() && tech->Apply(live.recipient, 0)
        && live.upkeep.techs.free_boost_wonder_era == std::numeric_limits<Id>::min(),
        "wonder technology counter wraps");
    check(tech->Remove(live.recipient, 0) && live.upkeep.techs.free_boost_wonder_era == std::numeric_limits<Id>::max(),
        "remove eureka");
    check(!live.gameplay.calls && live.gameplay.seed == 3, "wonder effects preserve RNG");
}

void random_grants() {
    Fixture f;
    auto civic = f.create<GameEffects::Effects::GrantPlayerRandomCivic>();
    auto tech = f.create<GameEffects::Effects::GrantPlayerRandomTechnology>({{"Amount", "-0.00390625"}});
    check(!civic->SupportsRemove() && !civic->Apply({}, 1) && civic->Apply(f.live.recipient, 1),
          "random civic requires player, zero count succeeds");
    check(!tech->SupportsRemove() && !tech->Apply({}, 1) && tech->Apply(f.live.recipient, 1),
          "nonpositive technology grant");
    f.rng(0, 3);
    f.culture.queue = {1, 2, 0};
    f.culture.progress_q8[1] = 1;
    f.live.definition->arguments = {{"Amount", "2.99609375"}};
    check(civic->Initialize(f.live.params) && civic->Apply(f.live.recipient, 1)
        && f.completed_civics == std::vector<Id>{1, 2} && f.culture.queue == std::vector<Id>{0}
        && f.culture.lifetime_culture_q8 == 100 * 256 - 1, "free civic order, queue and lifetime");
    f.rng(2, 0x1bc3e5b9);

    f.live.definition->arguments = {{"Amount", "5"}};
    check(tech->Initialize(f.live.params), "technology grant amount");
    auto binding = Simulation::Modifiers::BindEffect(tech);
    auto subject = f.live.objects.MakeObject(&f.live.game.players[0]);
    check(!binding.apply(f.other, 9), "unresolved subject rejected");
    f.rng(2, 0x1bc3e5b9);
    check(binding.apply(subject, 9) && f.completed_techs == std::vector<Id>{2, 1, 0}
        && !f.techs.acquired[3] && f.techs.CanResearch(f.technologies, 3),
        "pool fixed before prerequisite is acquired");
    f.rng(5, 0xd08e6fac);
    check(!binding.remove(subject, 9) && f.techs.acquired[0] && tech->Apply(f.live.recipient, 1)
        && f.techs.acquired[3] && tech->Apply(f.live.recipient, 1), "single remaining draw and exhaustion");
    f.rng(6, 0x3db42475);
}

void starting_grants() {
    Simulation::Test::PlayerAmountFixture live;
    live.roster.manager.upkeep = nullptr;
    live.gameplay.Initialize(3);
    setup_graph(live.techs);
    setup_graph(live.culture);
    auto& state = live.roster.grants;
    state.techs = GameCore::Player::Techs(live.techs);
    state.culture = GameCore::Player::Culture(live.culture);
    live.policies.policies = {{0}, {0, 2}};
    live.policies.obsolete = {{0, 1}};
    state.policies = Simulation::Policies::PlayerPolicies(live.policies);
    state.policies.slots = {{0, 0}};
    state.policies.SetPolicyActive(0, true);
    bool obsoleted = false;
    state.policy_observer = [&](const auto&, Simulation::Policies::Signal signal, int id) {
        obsoleted = signal == Simulation::Policies::Signal::PolicyObsoleted && id == 0;
    };
    std::vector<Id> completed;
    state.research_effects.report = [&](research::Report event, Id id) {
        if (event == research::Report::completed) completed.push_back(id);
    };
    auto tech = Simulation::Test::CreateAmount<GameEffects::Effects::GrantPlayerRandomTechnology>(live, "1");
    auto civic = Simulation::Test::CreateAmount<GameEffects::Effects::GrantPlayerRandomCivic>(live, "1");
    check(tech->Apply(live.recipient, 1) && completed == std::vector<Id>{1} && state.techs.acquired[1] &&
          civic->Apply(live.recipient, 2) && obsoleted && !state.policies.IsPolicyActive(0) &&
          live.gameplay.calls == 2 && live.gameplay.seed == 0x1bc3e5b9, "starting roster grants and shared RNG");
}

void random_recheck() {
    Fixture f;
    f.technologies.iteration = {GameCore::TechTypes{-1}, GameCore::TechTypes{3}, GameCore::TechTypes{1}, GameCore::TechTypes{0}, GameCore::TechTypes{2}, GameCore::TechTypes{99}};
    f.technologies.definitions[1].present = false;
    f.effects.dispatch = [&](research::ResearchStep step, Id id) {
        if (step == research::ResearchStep::player_acquired && id == 2)
            f.techs.SetTech(f.technologies, 0, true);
    };
    f.techs.GrantRandomTechs(f.technologies, 6, f.gameplay, f.effects);
    check(f.completed_techs == std::vector<Id>{2} && f.techs.acquired[0],
        "a callback-acquired candidate is drawn and skipped");
    f.rng(2, 0x1bc3e5b9);
}

void specific_technology() {
    Fixture f;
    auto grant = f.create<GameEffects::Effects::GrantPlayerSpecificTechnology>();
    check(!grant->Apply(f.live.recipient, 1) && !grant->SupportsRemove(), "missing technology default");
    f.techs.queue = {3, 1};
    f.techs.progress_q8[3] = 7;
    f.technologies.definitions[3].repeatable = true;
    std::vector<Id> acquired;
    f.effects.dispatch = [&](research::ResearchStep step, Id id) {
        if (step == research::ResearchStep::game_acquired) acquired.push_back(id);
    };
    f.live.definition->arguments = {{"TechType", "TECH_LOCKED"}};
    check(!f.techs.CanResearch(f.technologies, 3) && grant->Initialize(f.live.params)
        && !grant->Apply(f.live.recipient, 1) && f.techs.acquired[3], "direct grant bypasses prerequisites");
    check(!grant->Apply(f.live.recipient, 1) && !grant->Remove(f.live.recipient, 1) && f.techs.acquired[3]
        && !f.techs.repeated && acquired == std::vector<Id>{3} && f.completed_techs.empty()
        && f.techs.queue == std::vector<Id>{3, 1} && f.techs.progress_q8[3] == 7,
        "direct ownership preserves progress and queue, no repeat grant");
    f.rng(0, 3);
}

void great_person() {
    Fixture f;
    GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson grant;
    check(grant.Initialize(f.other, {.tech_type = 0}) && !grant.Apply(f.resolve)
        && !grant.SupportsRemove() && !f.techs.boost_triggered[0], "missing Great Person owner");
    check(grant.Initialize(f.owner, {}) && grant.tech == -1 && !grant.grant_tech_if_boosted
        && !grant.Apply(f.resolve), "default technology and grant flag");
    hooks(grant);
    f.techs.queue = {0, 1};
    f.techs.overflow_q8 = 17;
    f.techs.progress_q8[0] = 2;
    check(grant.Initialize(f.owner, {.tech_type = 0, .grant_tech_if_boosted = true})
        && !grant.Apply(f.resolve) && f.techs.progress_q8[0] == 50 * 256 + 2
        && f.eurekas == decltype(f.eurekas){{0, 3}}, "unboosted technology receives source three");
    check(grant.Initialize(f.owner, {.tech_type = 0}) && !grant.Apply(f.resolve)
        && !f.techs.acquired[0] && f.eurekas.size() == 1, "default suppresses extra award");
    check(grant.Initialize(f.owner, {.tech_type = 0, .grant_tech_if_boosted = true})
        && !grant.Apply(f.resolve) && f.techs.acquired[0] && !f.techs.progress_q8[0]
        && f.techs.queue == std::vector<Id>{1} && f.techs.overflow_q8 == 17,
        "boosted technology completes through absolute progress");
    check(!grant.Apply(f.resolve) && !grant.Remove({}) && f.techs.acquired[0]
        && f.completed_techs == std::vector<Id>{0}, "no repeat completion or reversal");
    f.rng(0, 3);
}

void era_boosts() {
    Fixture f;
    auto all = f.create<GameEffects::Effects::GrantAllTechnologyBoostByEra>();
    auto tech = f.create<GameEffects::Effects::GrantRandomTechnologyBoostByEra>({{"Amount", "1"}});
    auto civic = f.create<GameEffects::Effects::GrantRandomCivicBoostByEra>({{"Amount", "1"}});
    check(!all->Apply(f.live.recipient, 1) && !tech->Apply(f.live.recipient, 1) && !civic->Apply(f.live.recipient, 1)
        && f.eurekas.empty() && f.inspirations.empty(), "unresolved era range");
    f.rng(0, 3);

    f.live.definition->arguments = {{"Amount", "2.5"}, {"StartEraType", "EARLY"}, {"EndEraType", "LATE"}};
    check(tech->Initialize(f.live.params) && !tech->SupportsRemove() && !tech->Apply(f.live.recipient, 1)
        && !tech->Remove(f.live.recipient, 1) && f.eurekas == decltype(f.eurekas){{1, 3}, {0, 3}}
        && f.techs.boost_triggered[1] && f.techs.boost_triggered[0], "random era eurekas");
    f.rng(2, 0x1bc3e5b9);
    check(civic->Initialize(f.live.params) && !civic->SupportsRemove() && !civic->Apply(f.live.recipient, 1)
        && !civic->Remove(f.live.recipient, 1) && f.inspirations == decltype(f.inspirations){{0, 2}, {1, 2}}
        && f.culture.boost_triggered[0] && f.culture.boost_triggered[1], "random era inspirations");
    f.rng(4, 0xa078995f);
    check(all->Initialize(f.live.params) && !all->SupportsRemove() && !all->Apply(f.live.recipient, 1)
        && !all->Remove(f.live.recipient, 1) && f.eurekas == decltype(f.eurekas){{1, 3}, {0, 3}, {2, 2}}
        && f.techs.boost_triggered[2] && !f.techs.boost_triggered[3],
        "all-era grant fills remaining eligible technologies without drawing");
    f.rng(4, 0xa078995f);
}

void new_era() {
    Fixture f;
    auto civic = f.create<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>();
    auto tech = f.create<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>();
    f.live.definition->arguments = {{"Amount", "1.99609375"}};
    check(civic->Initialize(f.live.params) && civic->Apply(f.live.recipient, 1) && f.culture.free_boosts_on_new_era == 1
        && tech->Initialize(f.live.params) && tech->Apply(f.live.recipient, 1) && f.techs.free_boosts_on_new_era == 1,
        "new era amounts default to deferred");
    f.rng(0, 3);
    f.live.definition->arguments = {{"Amount", "1"}, {"ApplyImmediately", "true"}};
    check(civic->Initialize(f.live.params) && civic->Apply(f.live.recipient, 1) && f.culture.free_boosts_on_new_era == 2
        && f.inspirations == decltype(f.inspirations){{2, 2}} && civic->Remove(f.live.recipient, 1)
        && f.culture.free_boosts_on_new_era == 1 && f.culture.boost_triggered[2],
        "remove count while retaining immediate inspiration");
    f.rng(1, 0xc5531b80);
    check(tech->Initialize(f.live.params) && tech->Apply(f.live.recipient, 1) && f.techs.free_boosts_on_new_era == 2
        && f.eurekas == decltype(f.eurekas){{0, 3}} && tech->Remove(f.live.recipient, 1)
        && f.techs.free_boosts_on_new_era == 1 && f.techs.boost_triggered[0],
        "remove count while retaining immediate eureka");
    f.rng(2, 0x1bc3e5b9);

    f.live.definition->arguments.front().value = "-0.00390625";
    check(civic->Initialize(f.live.params) && civic->Apply(f.live.recipient, 1) && civic->Remove(f.live.recipient, 1)
        && tech->Initialize(f.live.params) && tech->Apply(f.live.recipient, 1) && tech->Remove(f.live.recipient, 1)
        && f.culture.free_boosts_on_new_era == 1 && f.techs.free_boosts_on_new_era == 1,
        "positive change on removal never grants a boost");
    f.live.game.players[0].era = -1;
    f.live.definition->arguments.front().value = "1";
    check(tech->Initialize(f.live.params) && tech->Apply(f.live.recipient, 1)
        && civic->Initialize(f.live.params) && civic->Apply(f.live.recipient, 1)
        && f.culture.free_boosts_on_new_era == 2 && f.techs.free_boosts_on_new_era == 2,
        "missing player era still updates counts");
    f.rng(2, 0x1bc3e5b9);
}

void modifier_lifetime() {
    Fixture f;
    auto tech = f.create<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>(
        {{"Amount", "1"}, {"ApplyImmediately", "true"}});
    auto owner = f.live.objects.MakeObject(&f.live.game.players[0]);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->id = "era boost";
    GameEffects::Modifiers::DynamicModifier dynamic(owner, def, Simulation::Modifiers::BindEffect(tech));
    tech.reset();
    dynamic.SetInstanceId(14);
    dynamic.Activate();
    check(f.techs.free_boosts_on_new_era == 1 && f.techs.boost_triggered[2],
        "activation grants to the subject");
    dynamic.Deactivate();
    check(f.techs.free_boosts_on_new_era == 0 && f.techs.boost_triggered[2],
        "deactivation removes only the counter");
    f.rng(1, 0xc5531b80);
}

} // namespace

int main() try {
    steal_boosts();
    earned_boosts();
    adjustments();
    wonders();
    random_grants();
    starting_grants();
    random_recheck();
    specific_technology();
    great_person();
    era_boosts();
    new_era();
    modifier_lifetime();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x2349b80 AdjustCivicBoost::PushTextArguments
// XP2 test 0x247f840 AdjustCivicBoost::AdjustCivicBoost

// XP2 test 0x23547a0 AdjustTechnologyBoost::PushTextArguments
// XP2 test 0x24acf60 AdjustTechnologyBoost::AdjustTechnologyBoost

// XP2 test 0x236c1c0 GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments
// XP2 test 0x24eb1f0 GrantPlayerSpecificTechBoostGreatPerson::GrantPlayerSpecificTechBoostGreatPerson
