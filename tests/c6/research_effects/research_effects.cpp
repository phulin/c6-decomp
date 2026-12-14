#include "c6/research_effects/research_effects.hpp"
#include "c6/spy_operations.hpp"
#include "c6/great_people/great_people.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::research_effects;
namespace research = c6::research;
namespace civics = c6::civics;
namespace mod = c6::modifiers;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Graph>
Graph graph() {
    Graph game;
    game.definitions = {{100, 0}, {60, 1}, {40, 0}, {20, 2}};
    game.nodes = {{0}, {1}, {2}, {3, true, -256, {0}}};
    game.iteration = {2, 0, 3, 1};
    game.eras = {{9, {0, 2}}, {3, {1}}, {11, {3}}};
    game.boosts = {{0, 50}, {1, 50}, {2, 50}, {3, 50}};
    return game;
}

struct Fixture {
    research::GameTechs technologies = graph<research::GameTechs>();
    civics::GameCulture civic_graph = graph<civics::GameCulture>();
    research::PlayerTechs techs{technologies};
    civics::PlayerCulture culture{civic_graph};
    research::ResearchEffects effects{};
    civics::CivicEffects civic_effects{};
    c6::Random gameplay;
    Player player{technologies, civic_graph, techs, culture, effects, gameplay, 0};
    Object owner = std::make_shared<mod::ModifierObject>(42);
    Object other = std::make_shared<mod::ModifierObject>(91);
    Resolve resolve = [this](const Object& object) { return object == owner ? &player : nullptr; };
    std::vector<Id> completed_techs, completed_civics;
    std::vector<std::pair<Id, Id>> eurekas, inspirations;

    Fixture() {
        gameplay.Initialize(3);
        culture.effects = &civic_effects;
        effects.report = [this](research::Report event, Id id) {
            if (event == research::Report::completed) completed_techs.push_back(id);
        };
        player.turn.report = [this](civics::Report event, Id id) {
            if (event == civics::Report::completed) completed_civics.push_back(id);
        };
        effects.boost = [this](research::BoostReport event, Id id, Id, Id source) {
            if (event == research::BoostReport::triggered) eurekas.emplace_back(id, source);
        };
        civic_effects.boost = [this](civics::BoostReport event, Id id, Id, Id source) {
            if (event == civics::BoostReport::triggered) inspirations.emplace_back(id, source);
        };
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
    c6::PlayerEspionage player{3};
    c6::spy_operations::AdjustPlayerStealTechBoosts effect;
    check(effect.Initialize() && !effect.amount && effect.Apply(player) &&
          !player.GetExtraStealTechBoosts(), "default steal count change");
    player.ChangeExtraStealTechBoosts(INT32_MAX);
    check(effect.Initialize(511) && effect.amount == 1 && effect.Apply(player) &&
          player.GetExtraStealTechBoosts() == INT32_MIN && effect.Remove(player) &&
          player.GetExtraStealTechBoosts() == INT32_MAX, "signed wrapping apply and remove");
    check(effect.Initialize(-1) && effect.Apply(player) &&
          player.GetExtraStealTechBoosts() == INT32_MAX - 1, "negative Q8 steal adjustment");
}

void earned_boosts() {
    using namespace c6::great_people;
    GreatPeople game;
    GreatPeoplePoints points{game, nullptr};
    GrantBoostWithGreatPerson effect;
    check(effect.Initialize() && effect.person_class == -1 && effect.tech_boost &&
          effect.other_players && effect.Apply(points), "earned boost defaults");
    const GreatPersonEarnedBoost row{1, false, true};
    check(row == row && row != GreatPersonEarnedBoost{2, false, true} &&
          row != GreatPersonEarnedBoost{1, true, true} && row != GreatPersonEarnedBoost{1, false, false},
          "all three fields must match");
    points.AddGreatPersonEarnedBoost(1, false, true);
    points.AddGreatPersonEarnedBoost(1, false, false);
    check(effect.Initialize(1, false, true) && effect.Apply(points) && points.earned_boosts.size() == 4 &&
          points.earned_boosts[1] == row && points.earned_boosts[3] == row, "append duplicate grants");
    check(effect.Remove(points) && points.earned_boosts ==
          std::vector<GreatPersonEarnedBoost>{{-1, true, true}, {1, false, false}},
          "stable removal of all exact grants");
    points.RemoveGreatPersonEarnedBoost(-1, true, true);
    check(effect.Remove(points) && points.earned_boosts.size() == 1, "absent grant still succeeds");
}

void adjustments() {
    Fixture f;
    AdjustCivicBoost civic;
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

    AdjustTechnologyBoost tech;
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
    auto def = std::make_shared<mod::SimpleModifierDefinition>();
    def->id = "eureka";
    mod::DynamicModifier dynamic(f.owner, def, BindOwner(tech, f.resolve));
    dynamic.SetInstanceId(8);
    dynamic.ApplyEffect(f.other);
    check(f.techs.modified_boost == 1, "retained owner wins over subject");
    dynamic.RemoveEffect(f.other);
    check(!f.techs.modified_boost && civic.Initialize(f.owner, {}) && !civic.amount
        && tech.Initialize(f.owner, {}) && !tech.amount, "zero defaults replace old values");
    f.rng(0, 3);
}

void wonders() {
    Fixture f;
    AdjustFreeCivicBoostWonderEra civic;
    check(civic.Initialize({.amount_q8 = 511}) && civic.SupportsRemove()
        && civic.Apply(f.player) && f.culture.GetFreeCivicBoostWonderEra() == 1,
        "wonder inspiration counter");
    check(civic.Remove(f.player) && !f.culture.GetFreeCivicBoostWonderEra(), "remove inspiration");
    AdjustFreeTechBoostWonderEra tech;
    f.techs.ChangeFreeTechBoostWonderEra(std::numeric_limits<Id>::max());
    check(tech.Initialize({.amount_q8 = 256}) && tech.SupportsRemove() && tech.Apply(f.player)
        && f.techs.free_boost_wonder_era == std::numeric_limits<Id>::min(),
        "wonder technology counter wraps");
    check(tech.Remove(f.player) && f.techs.free_boost_wonder_era == std::numeric_limits<Id>::max(),
        "remove eureka");
    f.rng(0, 3);
}

void random_grants() {
    Fixture f;
    GrantPlayerRandomCivic civic;
    GrantPlayerRandomTechnology tech;
    check(civic.Initialize({}) && !civic.count && !civic.SupportsRemove() && !civic.Apply(nullptr)
        && civic.Apply(&f.player), "random civic requires player, zero count succeeds");
    check(tech.Initialize({.amount_q8 = -1}) && tech.count == -1 && !tech.SupportsRemove()
        && !tech.Apply(nullptr) && tech.Apply(&f.player), "nonpositive technology grant");
    f.rng(0, 3);
    f.culture.queue = {1, 2, 0};
    f.culture.progress_q8[1] = 1;
    check(civic.Initialize({.amount_q8 = 767}) && civic.Apply(&f.player)
        && f.completed_civics == std::vector<Id>{1, 2} && f.culture.queue == std::vector<Id>{0}
        && f.culture.lifetime_culture_q8 == 100 * 256 - 1, "free civic order, queue and lifetime");
    f.rng(2, 0x1bc3e5b9);

    check(tech.Initialize({.amount_q8 = 5 * 256}), "technology grant amount");
    auto binding = BindSubject(tech, f.resolve);
    check(!binding.apply(f.other, 9), "unresolved subject rejected");
    f.rng(2, 0x1bc3e5b9);
    check(binding.apply(f.owner, 9) && f.completed_techs == std::vector<Id>{2, 1, 0}
        && !f.techs.acquired[3] && f.techs.CanResearch(f.technologies, 3),
        "pool fixed before prerequisite is acquired");
    f.rng(5, 0xd08e6fac);
    check(!binding.remove(f.owner, 9) && f.techs.acquired[0] && tech.Apply(&f.player)
        && f.techs.acquired[3] && tech.Apply(&f.player), "single remaining draw and exhaustion");
    f.rng(6, 0x3db42475);
}

void random_recheck() {
    Fixture f;
    f.technologies.iteration = {-1, 3, 1, 0, 2, 99};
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
    GrantPlayerSpecificTechnology grant;
    check(grant.Initialize({}) && grant.tech == -1 && !grant.Apply(f.player)
        && !grant.SupportsRemove(), "missing technology default");
    f.techs.queue = {3, 1};
    f.techs.progress_q8[3] = 7;
    f.technologies.definitions[3].repeatable = true;
    std::vector<Id> acquired;
    f.effects.dispatch = [&](research::ResearchStep step, Id id) {
        if (step == research::ResearchStep::game_acquired) acquired.push_back(id);
    };
    check(!f.techs.CanResearch(f.technologies, 3) && grant.Initialize({.tech_type = 3})
        && !grant.Apply(f.player) && f.techs.acquired[3], "direct grant bypasses prerequisites");
    check(!grant.Apply(f.player) && !grant.Remove(f.player) && f.techs.acquired[3]
        && !f.techs.repeated && acquired == std::vector<Id>{3} && f.completed_techs.empty()
        && f.techs.queue == std::vector<Id>{3, 1} && f.techs.progress_q8[3] == 7,
        "direct ownership preserves progress and queue, no repeat grant");
    f.rng(0, 3);
}

void great_person() {
    Fixture f;
    GrantPlayerSpecificTechBoostGreatPerson grant;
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
    GrantAllTechnologyBoostByEra all;
    GrantRandomTechnologyBoostByEra tech;
    GrantRandomCivicBoostByEra civic;
    check(all.Initialize({}) && all.first == -1 && all.last == -1 && !all.Apply(f.player)
        && tech.Initialize({.amount_q8 = 256}) && !tech.Apply(f.player)
        && civic.Initialize({.amount_q8 = 256}) && !civic.Apply(f.player)
        && f.eurekas.empty() && f.inspirations.empty(), "unresolved era range");
    f.rng(0, 3);

    const Arguments range{.amount_q8 = 640, .start_era_type = 1, .end_era_type = 0};
    check(tech.Initialize(range) && !tech.SupportsRemove() && !tech.Apply(f.player)
        && !tech.Remove(f.player) && f.eurekas == decltype(f.eurekas){{1, 3}, {0, 3}}
        && f.techs.boost_triggered[1] && f.techs.boost_triggered[0], "random era eurekas");
    f.rng(2, 0x1bc3e5b9);
    check(civic.Initialize(range) && !civic.SupportsRemove() && !civic.Apply(f.player)
        && !civic.Remove(f.player) && f.inspirations == decltype(f.inspirations){{0, 2}, {1, 2}}
        && f.culture.boost_triggered[0] && f.culture.boost_triggered[1], "random era inspirations");
    f.rng(4, 0xa078995f);
    check(all.Initialize(range) && !all.SupportsRemove() && !all.Apply(f.player)
        && !all.Remove(f.player) && f.eurekas == decltype(f.eurekas){{1, 3}, {0, 3}, {2, 2}}
        && f.techs.boost_triggered[2] && !f.techs.boost_triggered[3],
        "all-era grant fills remaining eligible technologies without drawing");
    f.rng(4, 0xa078995f);
}

void new_era() {
    Fixture f;
    GrantRandomCivicBoostsOnNewEra civic;
    GrantRandomTechnologyBoostsOnNewEra tech;
    const Arguments deferred{.amount_q8 = 511};
    check(civic.Initialize(deferred) && civic.Apply(f.player) && f.culture.free_boosts_on_new_era == 1
        && tech.Initialize(deferred) && tech.Apply(f.player) && f.techs.free_boosts_on_new_era == 1,
        "new era amounts default to deferred");
    f.rng(0, 3);
    const Arguments immediate{.amount_q8 = 256, .apply_immediately = true};
    check(civic.Initialize(immediate) && civic.Apply(f.player) && f.culture.free_boosts_on_new_era == 2
        && f.inspirations == decltype(f.inspirations){{2, 2}} && civic.Remove(f.player)
        && f.culture.free_boosts_on_new_era == 1 && f.culture.boost_triggered[2],
        "remove count while retaining immediate inspiration");
    f.rng(1, 0xc5531b80);
    check(tech.Initialize(immediate) && tech.Apply(f.player) && f.techs.free_boosts_on_new_era == 2
        && f.eurekas == decltype(f.eurekas){{0, 3}} && tech.Remove(f.player)
        && f.techs.free_boosts_on_new_era == 1 && f.techs.boost_triggered[0],
        "remove count while retaining immediate eureka");
    f.rng(2, 0x1bc3e5b9);

    const Arguments negative{.amount_q8 = -1, .apply_immediately = true};
    check(civic.Initialize(negative) && civic.Apply(f.player) && civic.Remove(f.player)
        && tech.Initialize(negative) && tech.Apply(f.player) && tech.Remove(f.player)
        && f.culture.free_boosts_on_new_era == 1 && f.techs.free_boosts_on_new_era == 1,
        "positive change on removal never grants a boost");
    f.player.era = -1;
    check(tech.Initialize(immediate) && tech.Apply(f.player)
        && civic.Initialize(immediate) && civic.Apply(f.player)
        && f.culture.free_boosts_on_new_era == 2 && f.techs.free_boosts_on_new_era == 2,
        "missing player era still updates counts");
    f.rng(2, 0x1bc3e5b9);
}

void modifier_lifetime() {
    Fixture f;
    GrantRandomTechnologyBoostsOnNewEra tech;
    check(tech.Initialize({.amount_q8 = 256, .apply_immediately = true}), "bind subject grant");
    auto def = std::make_shared<mod::SimpleModifierDefinition>();
    def->id = "era boost";
    mod::DynamicModifier dynamic(f.owner, def, BindSubject(tech, f.resolve));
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

// XP2 test 0x23499d0 AdjustCivicBoost::GetTypeName
// XP2 test 0x23499e0 AdjustCivicBoost::GetTypeInfo
// XP2 test 0x2349b80 AdjustCivicBoost::PushTextArguments
// XP2 test 0x2349b90 AdjustCivicBoost::GetMetaDataValue
// XP2 test 0x2349ba0 AdjustCivicBoost::GetMetaDataValue
// XP2 test 0x2431790 AdjustCivicBoost::~AdjustCivicBoost
// XP2 test 0x24317b0 AdjustCivicBoost::~AdjustCivicBoost
// XP2 test 0x247f840 AdjustCivicBoost::AdjustCivicBoost

// XP2 test 0x234c6e0 AdjustFreeCivicBoostWonderEra::GetTypeName
// XP2 test 0x234c6f0 AdjustFreeCivicBoostWonderEra::GetTypeInfo
// XP2 test 0x2431ce0 AdjustFreeCivicBoostWonderEra::~AdjustFreeCivicBoostWonderEra
// XP2 test 0x248b520 AdjustFreeCivicBoostWonderEra::AdjustFreeCivicBoostWonderEra

// XP2 test 0x234c8c0 AdjustFreeTechBoostWonderEra::GetTypeName
// XP2 test 0x234c8d0 AdjustFreeTechBoostWonderEra::GetTypeInfo
// XP2 test 0x2431d20 AdjustFreeTechBoostWonderEra::~AdjustFreeTechBoostWonderEra
// XP2 test 0x248bfe0 AdjustFreeTechBoostWonderEra::AdjustFreeTechBoostWonderEra

// XP2 test 0x23545e0 AdjustTechnologyBoost::GetTypeName
// XP2 test 0x23545f0 AdjustTechnologyBoost::GetTypeInfo
// XP2 test 0x23547a0 AdjustTechnologyBoost::PushTextArguments
// XP2 test 0x23547b0 AdjustTechnologyBoost::GetMetaDataValue
// XP2 test 0x23547c0 AdjustTechnologyBoost::GetMetaDataValue
// XP2 test 0x2432a30 AdjustTechnologyBoost::~AdjustTechnologyBoost
// XP2 test 0x2432a50 AdjustTechnologyBoost::~AdjustTechnologyBoost
// XP2 test 0x24acf60 AdjustTechnologyBoost::AdjustTechnologyBoost

// XP2 test 0x2369ac0 GrantAllTechnologyBoostByEra::GetTypeName
// XP2 test 0x2369ad0 GrantAllTechnologyBoostByEra::GetTypeInfo
// XP2 test 0x2434370 GrantAllTechnologyBoostByEra::~GrantAllTechnologyBoostByEra
// XP2 test 0x24e2460 GrantAllTechnologyBoostByEra::GrantAllTechnologyBoostByEra

// XP2 test 0x23adf90 GrantBoostWithGreatPerson::GetTypeName
// XP2 test 0x23adfa0 GrantBoostWithGreatPerson::GetTypeInfo
// XP2 test 0x2436d10 GrantBoostWithGreatPerson::~GrantBoostWithGreatPerson
// XP2 test 0x25a09b0 GrantBoostWithGreatPerson::GrantBoostWithGreatPerson

// XP2 test 0x236bcd0 GrantPlayerRandomCivic::GetTypeName
// XP2 test 0x236bce0 GrantPlayerRandomCivic::GetTypeInfo
// XP2 test 0x24346b0 GrantPlayerRandomCivic::~GrantPlayerRandomCivic
// XP2 test 0x24ea1d0 GrantPlayerRandomCivic::GrantPlayerRandomCivic

// XP2 test 0x236bdc0 GrantPlayerRandomTechnology::GetTypeName
// XP2 test 0x236bdd0 GrantPlayerRandomTechnology::GetTypeInfo
// XP2 test 0x24346d0 GrantPlayerRandomTechnology::~GrantPlayerRandomTechnology
// XP2 test 0x24ea730 GrantPlayerRandomTechnology::GrantPlayerRandomTechnology

// XP2 test 0x236bf90 GrantPlayerSpecificTechBoostGreatPerson::GetTypeName
// XP2 test 0x236bfa0 GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo
// XP2 test 0x236c1c0 GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments
// XP2 test 0x236c1d0 GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue
// XP2 test 0x236c1e0 GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue
// XP2 test 0x24eb1f0 GrantPlayerSpecificTechBoostGreatPerson::GrantPlayerSpecificTechBoostGreatPerson
// XP2 test 0x24eb240 GrantPlayerSpecificTechBoostGreatPerson::~GrantPlayerSpecificTechBoostGreatPerson

// XP2 test 0x236c1f0 GrantPlayerSpecificTechnology::GetTypeName
// XP2 test 0x236c200 GrantPlayerSpecificTechnology::GetTypeInfo
// XP2 test 0x2434710 GrantPlayerSpecificTechnology::~GrantPlayerSpecificTechnology
// XP2 test 0x24eb770 GrantPlayerSpecificTechnology::GrantPlayerSpecificTechnology

// XP2 test 0x236c920 GrantRandomCivicBoostByEra::GetTypeName
// XP2 test 0x236c930 GrantRandomCivicBoostByEra::GetTypeInfo
// XP2 test 0x24347e0 GrantRandomCivicBoostByEra::~GrantRandomCivicBoostByEra
// XP2 test 0x24ed460 GrantRandomCivicBoostByEra::GrantRandomCivicBoostByEra

// XP2 test 0x236cb10 GrantRandomCivicBoostsOnNewEra::GetTypeName
// XP2 test 0x236cb20 GrantRandomCivicBoostsOnNewEra::GetTypeInfo
// XP2 test 0x2434800 GrantRandomCivicBoostsOnNewEra::~GrantRandomCivicBoostsOnNewEra
// XP2 test 0x24ed9c0 GrantRandomCivicBoostsOnNewEra::GrantRandomCivicBoostsOnNewEra

// XP2 test 0x236cc20 GrantRandomTechnologyBoostByEra::GetTypeName
// XP2 test 0x236cc30 GrantRandomTechnologyBoostByEra::GetTypeInfo
// XP2 test 0x2434820 GrantRandomTechnologyBoostByEra::~GrantRandomTechnologyBoostByEra
// XP2 test 0x24edf20 GrantRandomTechnologyBoostByEra::GrantRandomTechnologyBoostByEra

// XP2 test 0x236ce10 GrantRandomTechnologyBoostsOnNewEra::GetTypeName
// XP2 test 0x236ce20 GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo
// XP2 test 0x2434840 GrantRandomTechnologyBoostsOnNewEra::~GrantRandomTechnologyBoostsOnNewEra
// XP2 test 0x24ee480 GrantRandomTechnologyBoostsOnNewEra::GrantRandomTechnologyBoostsOnNewEra
