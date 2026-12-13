#include "c6/relations.hpp"

#include "c6/city_transfer.hpp"
#include "c6/congress_effects.hpp"
#include "c6/governors.hpp"
#include "c6/tourism.hpp"
#include "c6/trade.hpp"
#include "c6/treaty_terms.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6::diplomacy;
using enum RelationSignal;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    DiplomaticRelations game{4};
    PlayerDiplomacy p[4];
    std::vector<std::tuple<RelationSignal, Int, Int, Int>> signals;
    std::vector<std::tuple<Id, Int, Int, Int>> reports;
    std::vector<std::tuple<Id, Int, Int>> notices;
    std::vector<std::tuple<Int, Int, bool>> visibility;
    Fixture() {
        for (Int i = 0; i < 4; ++i) {
            p[i].player = i;
            game.players[i] = &p[i];
        }
        game.level_two = 10;
        game.level_three = 25;
        game.effects.signal = [&](RelationSignal s, Int a, Int b, Int value) {
            signals.emplace_back(s, a, b, value);
        };
        game.effects.report = [&](Id id, Int a, Int b, Int value) {
            reports.emplace_back(id, a, b, value);
        };
        game.effects.notify = [&](Id id, Int recipient, Int other) {
            notices.emplace_back(id, recipient, other);
        };
        game.effects.visibility = [&](Int a, Int b, bool value) { visibility.emplace_back(a, b, value); };
    }
};

void TestRelationComponent() {
    namespace component = c6::components;
    component::Context context;
    component::XP2Game world{context, [](auto, auto) -> component::Factory {
        return [] { return std::make_unique<component::Component>(); };
    }};
    world.RegisterComponents();
    check(world.relations_index == 14 &&
          world.relations_hash == c6::initialization::MakeHash("DiplomaticRelations") &&
          !DiplomaticRelations::Get(world) && !DiplomaticRelations::Edit(world),
          "XP2 registers the relations position and hash before creation");
    DiplomaticRelations::RegisterComponent(world, "DiplomaticRelations", DiplomaticRelations::CreateComponent);
    check(world.relations_index == 14 && world.factories.size() == 34, "replace relation factory in place");
    world.CreateComponents();
    auto* live = DiplomaticRelations::Edit(world);
    check(live && DiplomaticRelations::Get(world) == live && world.GetComponentByIndex(14) == live &&
          !live->player_count && live->pairs.empty(), "factory defers table initialization");
    DiplomaticRelations empty{DiplomaticRelations::Uninitialized{}};
    check(!empty.player_count && empty.grievance_log.empty() && empty.permanent.empty() &&
          !empty.GetAlliesShareVisFlag(), "blank relation store");
    auto fresh = DiplomaticRelations::CreateComponent();
    check(fresh && fresh.get() != live && fresh->pairs.empty(), "factory creates independent storage");
    world.rules->Register("DIPLOMACY", [] { return std::make_unique<DiplomacyRules>(); });
    c6::test::ConstructionFixture f;
    f.game.components = &world;
    check(f.game.InitializeGame() && live->archive_id == 0x6ffff && live->pairs.size() == 2016 &&
          live->rules && live->rules == world.rules->GetRules(c6::initialization::MakeHash("DIPLOMACY")),
          "startup connects registered game and rule components");
    live->EditWarChangedTurn(3, 1) = 12;
    live->Uninitialize();
    check(live->archive_id == UINT32_MAX && DiplomaticRelations::Get(world)->GetWarChangedTurn(1, 3) == 12,
          "detach archive without clearing pair data");
}

void TestRelationSetup() {
    check(AllianceRelationship{}.alliance_turn == -1, "alliance constructor stamps no turn");
    Fixture f;
    auto& game = f.game;
    auto& pair = game.pairs.at(game.index(1, 2));
    pair.friendship = pair.defensive_pact = pair.shares_suzerain = true;
    pair.alliance_turn = pair.grievance = pair.tension = pair.joint_target = 4;
    game.war_types.front() = game.alliance_types.front() = 3;
    game.permanent.front() = true;
    game.grievance_log.push_back({0, 1, 2, 3, "", ""});
    game.SetAlliesShareVisFlag(false);
    game.EditWarChangedTurn(2, 1) = 19;
    game.Reset();
    check(game.GetWarChangedTurn(1, 2) == 19 && &game.EditWarChangedTurn(1, 2) == &pair.war_turn &&
          pair.friendship && !game.GetAlliesShareVisFlag() && game.grievance_log.size() == 1,
          "war stamp is symmetric and Reset leaves state alone");
    game.Initialize();
    check(game.player_count == 64 && game.pairs.size() == 2016 && game.war_types.size() == 2016 &&
          game.alliance_types.size() == 2016 && game.permanent.size() == 2016 &&
          game.index(63, 0) == 0 && game.index(1, 0) == 2015 && game.grievance_log.empty() &&
          game.GetAlliesShareVisFlag() && &game.player(0) == &f.p[0], "all slots initialized, preserve bindings");
    for (std::size_t i = 0; i < game.pairs.size(); ++i) {
        const auto& p = game.pairs[i];
        check(!p.friendship && !p.defensive_pact && !p.shares_suzerain && !game.permanent[i] &&
              p.met_turn == -1 && p.friendship_turn == -1 && p.pact_turn == -1 && p.permanent_turn == -1 &&
              p.alliance_turn == -1 && p.shared_turn == -1 && p.war_turn == -1 && p.research_turn == -1 &&
              p.joint_turn == -1 && p.aggressor_turn == -1 && p.aggressor == -1 && p.joint_target == -1 &&
              game.war_types[i] == -1 && game.alliance_types[i] == -1 && p.research_tech == -1 &&
              p.modifier_type == -1 && !p.modifier_amount && !p.grievance && !p.tension && p.holder == -1 &&
              p.grievance_turn == -1 && p.tension_turn == -1, "initial pair values and stamps");
    }

    f.p[1].SetLastTurnOfferedDeal(2, 15);
    f.p[0].SetLastTurnOfferedDeal(2, 7);
    const Int living[]{1, 2, 0};
    check(!game.GetLastTurnPlayerWasOfferedDeal(2, living) && !game.GetLastTurnPlayerWasOfferedDeal(2, {}),
          "deal query discards each turn stamp");
    DiplomacyRules rules;
    check(!rules.last_read_version, "rule constructor clears version");
    rules.last_read_version = 8;
    rules.Initialize();
    check(!rules.last_read_version, "initial rule version");
    rules.last_read_version = 9;
    rules.InitializePostLoad();
    check(rules.last_read_version == 9, "post-load leaves version intact");
    game.rules = &rules;
    bool enabled = false;
    rules.game_value = [&](Id option) {
        check(option == 0x4c8f8e79, "allied visibility configuration key");
        return enabled;
    };
    check(!rules.AlliesShareVisibility(), "configured disabled despite component flag");
    game.SetPermanentAlliance(0, 1, 3);
    check(f.visibility.empty(), "permanent alliance reads configuration");
    enabled = true;
    game.allies_share_vis_flag = false;
    game.SetPermanentAlliance(1, 0, 4);
    check(f.visibility == decltype(f.visibility){{1, 0, true}, {0, 1, true}},
          "live game option independent of pair effect flag");

    rules.max_time_between_meetings = 24;
    rules.speed.cost_percent = 150;
    check(rules.GetWorldCongressTurnsBetweenSessions() == 36, "speed fallback");
    rules.speed.scaling = {{0xafc894aa, 50, {{24, 15}}}};
    c6::world::Congress world;
    c6::congress::Manager manager;
    world.diplomacy_rules = &rules;
    world.elapsed = 11;
    check(rules.GetWorldCongressTurnsBetweenSessions() == 15 && manager.GetTurnsUntilNextNormalSession(world) == 4,
          "duration override feeds Congress forecast");
    rules.min_time_between_special_sessions = 8;
    check(rules.GetWorldCongressTurnsBetweenSpecialSessions() == 4, "special session query uses minimum time");
    rules.max_time_between_meetings = 20;
    check(!manager.GetTurnsUntilNextNormalSession(world), "updated interval clamps the forecast");
}

void TestDiplomaticFavor() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    c6::congress::Manager m;
    m.alive_majors = {2, 0, 1};
    m.relations = &g;
    m.rules.alliance = 1;
    m.rules.grievances = {10, -10, 10};
    auto& owner = m.players[0];
    owner.id = 0;
    owner.alliances = owner.embassy = owner.delegation = -1;
    g.ChangeGrievanceScore(1, 0, 29, 5);
    g.ChangeGrievanceScore(0, 2, 9, 5);
    g.ChangeGrievanceScore(3, 0, 100, 5);
    check(m.CalculateGrievancesFavor(0) == -2, "other living majors' signed grievances");

    // Self, outgoing and absent players do not supply missions.
    a.embassy[0] = a.delegation[0] = a.embassy[2] = true;
    f.p[1].delegation[0] = f.p[2].delegation[0] = f.p[1].embassy[0] = true;
    f.p[3].delegation[0] = f.p[3].embassy[0] = true;
    a.ChangeFavorPerDelegation(-1);
    a.ChangeFavorPerEmbassy(-2);
    const Int missing[]{5};
    check(a.GetFavorPerDelegation() == -1 && a.GetFavorPerEmbassy() == -2 &&
          !a.CalculateFavorPerDelegation(g, missing) && !a.CalculateFavorPerEmbassy(g, missing),
          "nonpositive rates skip traversal");
    PlayerAdjustFavorFromDelegations delegation;
    PlayerAdjustFavorFromEmbassies embassy;
    check(delegation.Initialize(4 * 256 + 255) && delegation.Apply(a) && a.GetFavorPerDelegation() == 3 &&
          a.CalculateFavorPerDelegation(g, m.alive_majors) == 6, "only incoming delegations");
    check(embassy.Initialize(7 * 256 + 1) && embassy.Apply(a) && a.GetFavorPerEmbassy() == 5 &&
          a.CalculateFavorPerEmbassy(g, m.alive_majors) == 5, "only incoming embassies");

    g.SetIsAllied(0, 1, 0, 4);
    g.SetIsAllied(0, 2, 1, 5);
    g.SetIsAllied(0, 3, 2, 6);
    a.ChangeAlliancePointsWithPlayer(2, 25);
    owner.ChangeAllianceFavorMultiplier(10);
    c6::congress::AdjustPlayerAllianceFavorMultiplier alliance;
    check(alliance.Initialize(40 * 256 + 100) && alliance.SupportsRemove() && alliance.Apply(owner) &&
          owner.GetAllianceFavorMultiplier() == 50 &&
          a.CalcFavorPerTurnFromAlliances(g, m.alive_majors, owner, 1) == 6,
          "sum levels one and three before rounding");
    const auto rate = owner.GetDiplomaticFavorPerTurn(m, true);
    using c6::congress::Source;
    check(rate.value_q8 == 15 * 256 && rate.steps_q8.at(10) == std::pair{Source::alliances, 6 * 256} &&
          rate.steps_q8.at(11) == std::pair{Source::delegation, 6 * 256} &&
          rate.steps_q8.at(12) == std::pair{Source::embassy, 5 * 256}, "live diplomacy in favor order");
    check(alliance.Remove(owner) && owner.GetAllianceFavorMultiplier() == 10 &&
          delegation.Remove(a) && a.GetFavorPerDelegation() == -1 &&
          embassy.Remove(a) && a.GetFavorPerEmbassy() == -2, "restore original modifiers");
    g.SetIsAllied(0, 2, -1, 7);
    m.rules.alliance = 3;
    check(owner.GetDiplomaticFavorPerTurn(m, false).value_q8 == 256, "refresh live treaties and rates");
    check(a.CalcFavorPerTurnFromAlliances(g, m.alive_majors, owner, -1) == 42949671,
          "alliance division uses unsigned low product");
    a.ChangeFavorPerEmbassy(INT32_MAX);
    check(a.CalculateFavorPerEmbassy(g, m.alive_majors) == INT32_MAX - 2, "single mission at high rate");
    f.p[2].embassy[0] = true;
    check(a.CalculateFavorPerEmbassy(g, m.alive_majors) == -6, "mission product wraps at 32 bits");
}

void TestWearinessDistribution() {
    Fixture f;
    auto& player = f.p[0];
    auto& source = f.game.sources[0];
    c6::found_city::Player cities;
    c6::religion::PlayerReligion religion{0};
    source.cities = &cities;
    const auto city = [&](Id id, Int original, Int population) {
        auto& record = cities.cities.try_emplace(id, c6::WorkerCityID{0, id}, religion).first->second;
        record.identity.original_owner = original;
        record.city.population = population;
    };
    city(10, 0, 5);
    city(11, 2, 2);
    city(12, 2, 6);
    city(13, 1, 1);
    city(14, 3, 30);
    city(15, 4, 3);
    city(16, 5, 0);
    city(17, 0, 5);
    player.alive_majors = {0, 1, 2, 3};
    player.at_war[2] = true;
    player.weariness[0] = 10000;
    player.weariness[1] = 89;
    player.weariness[2] = 109;
    player.weariness[3] = 9;
    WearinessDistribution distribution;
    for (auto higher : {distribution.HigherEnemyWeariness, distribution.HigherPeacefulWeariness}) {
        check(higher(player, 2, 1) && !higher(player, 1, 2) && !higher(player, 1, 1),
              "strict descending player scores");
        player.weariness[2] = -10;
        check(!higher(player, 2, 1), "signed live points");
        player.weariness[2] = 109;
    }
    for (auto larger : {distribution.LargerEnemyCity, distribution.LargerPeacefulCity,
                        distribution.LargerForeignCity, distribution.LargerFoundedCity}) {
        check(larger(source, 12, 11) && !larger(source, 11, 12) && !larger(source, 10, 17),
              "strict descending population, no ID tiebreak");
        cities.cities.at(11).city.population = 8;
        check(larger(source, 11, 12), "lookup uses live population");
        cities.cities.at(11).city.population = 2;
    }
    auto& rows = distribution.losses.entries;
    rows.push_back({99, 4});
    distribution.ApplyWarWeariness(player, source);
    check(rows.empty(), "nonpositive conversion clears old assignments");
    distribution.points_per_loss = 10;
    distribution.extra_at_war = 2;
    distribution.extra_nonfounded = 1;
    distribution.extra_founded = 0;
    distribution.ApplyWarWeariness(player, source);
    const auto matches = [&](Id i, Id city, Int amount) {
        return rows.at(i).city == city && rows.at(i).amount == amount;
    };
    check(rows.size() == 6 && matches(0, 12, 5) && matches(1, 11, 3) && matches(2, 13, 2) &&
          matches(3, 15, 3) && matches(4, 10, 3) && matches(5, 17, 2),
          "enemy, peaceful, unrelated foreign, founded. Larger cities first, then roster order");
    check(!distribution.losses.GetCityWarWeariness(14) && !distribution.losses.GetCityWarWeariness(16) &&
          player.weariness[2] == 109, "subthreshold founder excluded from pool, no cost for zero population");
    c6::AmenitySources amenities;
    amenities.city_id = 12;
    amenities.diplomacy = &distribution.losses;
    check(c6::CityGrowth::GetAmenitiesLostFromWarWeariness(amenities) == 5, "growth reads the distribution");

    player.at_war[1] = true;
    player.met[1] = player.met[2] = true;
    player.decay_war = 70;
    player.apply_weariness = [&] { distribution.ApplyWarWeariness(player, source); };
    player.DoTurn(1);
    check(rows.size() == 2 && matches(0, 12, 3) && matches(1, 13, 1) &&
          c6::CityGrowth::GetAmenitiesLostFromWarWeariness(amenities) == 3,
          "upkeep decays before descending opponent order and clears the previous rows");
    distribution.economic = c6::Economic{100, false};
    distribution.ApplyWarWeariness(player, source);
    check(rows.empty(), "disabled amenities skip all cities");
}

void TestWarModifiers() {
    PlayerDiplomacy p;
    AdjustPlayerWarmongerMultiplier scale;
    check(!scale.amount_q8 && scale.Initialize() && scale.amount_q8 == 256 && scale.Initialize(-257) && scale.Apply(p) &&
          !scale.SupportsRemove() && !scale.Remove(p) && p.warmonger_scaling_q8 == -257,
          "warmonger multiplier keeps fraction and rejects removal");
    check(scale.Initialize(0x1000001) && scale.Apply(p) && p.warmonger_scaling_q8 == 0x1000000 &&
          scale.Initialize(INT32_MAX) && scale.amount_q8 == INT32_MIN, "binary32 rounding and low word");
    c6::civics::GameCulture game;
    c6::civics::PlayerCulture culture{game};
    AdjustPlayerOtherGovernmentIntolerance intolerance;
    check(intolerance.Initialize() && intolerance.multiplier == 1 && !intolerance.flat_bonus &&
          intolerance.Apply(culture) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512,
          "default intolerance adds one");
    check(intolerance.Initialize(-257, 511) && intolerance.Apply(culture) &&
          !culture.GetOtherGovernmentIntoleranceMultiplier() && culture.other_government_intolerance_modifier == 1 &&
          intolerance.Remove(culture) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512 &&
          !culture.other_government_intolerance_modifier, "signed floor before applying and undoing culture changes");
    p.ChangeAlliedWarWarmongerDiscount(INT32_MAX);
    p.ChangeJointWarExperienceRange(-1);
    p.ChangeJointWarPlunderMultiplier(2);
    AdjustPlayerAlliedWarWarmongerDiscount discount;
    AdjustPlayerJointWarExperience experience;
    AdjustPlayerJointWarPlunder plunder;
    check(discount.Initialize(511) && discount.discount == 1 && discount.Apply(p) &&
          p.allied_war_discount == INT32_MIN && discount.Remove(p) && p.allied_war_discount == INT32_MAX,
          "allied war discount wraps and removes");
    check(experience.Initialize(1025) && experience.range == 4 && experience.Apply(p) &&
          p.GetJointWarExperienceRange() == 3 && experience.Remove(p) && p.GetJointWarExperienceRange() == -1,
          "joint war range stacks");
    check(plunder.Initialize(-257) && plunder.multiplier == -2 && plunder.Apply(p) &&
          p.GetJointWarPlunderMultiplier() == 0 && plunder.Remove(p) && p.GetJointWarPlunderMultiplier() == 2,
          "negative Q8 rounds down");
    AdjustPlayerMaxWarmongerPercent cap;
    check(p.GetMaxWarmongerPercent() == INT32_MAX, "initial warmonger cap");
    p.SetMaxWarmongerPercent(80);
    check(cap.Initialize(45 * 256 + 1) && cap.max_percent == 45 && cap.Apply(p) &&
          p.GetMaxWarmongerPercent() == 45 && cap.Remove(p) && !p.GetMaxWarmongerPercent(),
          "cap removal writes zero even after a previous cap");

    p.ChangeEnemyWarWearinessMultiplier(1);
    p.ChangeDomesticWarWearinessMultiplier(2);
    p.ChangeOverallWarWearinessMultiplier(3);
    const auto unchanged = [&] {
        return p.GetEnemyWarWearinessMultiplier() == 1 && p.GetDomesticWarWearinessMultiplier() == 2 &&
               p.GetOverallWarWearinessMultiplier() == 3;
    };
    AdjustWarWeariness wear;
    check(wear.Initialize(-1, true, true, true) && wear.amount == -1 && wear.Apply(p) &&
          !p.GetEnemyWarWearinessMultiplier() && p.GetDomesticWarWearinessMultiplier() == 2 &&
          p.GetOverallWarWearinessMultiplier() == 3 && wear.Remove(p) && unchanged(), "enemy takes priority");
    check(wear.Initialize(257, false, true, true) && wear.Apply(p) && p.GetDomesticWarWearinessMultiplier() == 3 &&
          p.GetOverallWarWearinessMultiplier() == 3 && wear.Remove(p) && unchanged(), "domestic before overall");
    check(wear.Initialize(-512, false, false, true) && wear.Apply(p) && p.GetOverallWarWearinessMultiplier() == 1 &&
          wear.Remove(p) && unchanged(), "overall change");
    check(wear.Initialize(768) && wear.Apply(p) && unchanged() && wear.Remove(p) && unchanged() &&
          wear.Initialize() && !wear.amount, "all flags absent succeeds without change");

    p.ChangeNumTilesCultureBombed(63, 7);
    p.ChangeNumTilesCultureBombed(63, -9);
    p.ChangeNumTilesCultureBombed(0, INT32_MAX);
    p.ChangeNumTilesCultureBombed(0, 1);
    check(p.GetNumTilesCultureBombed(0) == INT32_MIN && p.GetNumTilesCultureBombed(1) == 0 &&
          p.GetNumTilesCultureBombed(63) == -2, "culture bomb counts are signed, separate and unclamped");
}

void TestAllianceModifiers() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.SetAlliancesProvideSharedVis(true);
    g.SetIsAllied(0, 1, 2, 5);
    check(a.IsAlliancesProvideSharedVis() && !b.IsAlliancesProvideSharedVis() && f.visibility.size() == 2,
          "either player grants visibility");
    a.ChangeAlliancePointsModifier(2);
    b.ChangeAlliancePointsForCommonEnemyModifier(-3);
    b.ChangeAlliancePointsForTradeModifier(5);
    AdjustPlayerAlliancePointsForModifier flat;
    AdjustPlayerAlliancePointsForCommonEnemyModifier enemy;
    AdjustPlayerAlliancePointsForTradeModifier trade;
    check(flat.Initialize(257) && flat.amount == 1 && flat.Apply(a) && a.GetAlliancePointsModifier() == 3 &&
          enemy.Initialize(1024) && enemy.amount == 4 && enemy.Apply(b) &&
          b.GetAlliancePointsForCommonEnemyModifier() == 1 && trade.Initialize(-1) && trade.amount == -1 &&
          trade.Apply(b) && b.GetAlliancePointsForTradeModifier() == 4, "three separate effect amounts");
    g.war_types.at(g.index(0, 2)) = g.war_types.at(g.index(1, 2)) = 1;
    const Int living[]{0, 1, 2};
    check(g.GetAlliancePointsPerTurn(0, 1, living) == 4 && flat.Remove(a) && enemy.Remove(b) &&
          trade.Remove(b) && g.GetAlliancePointsPerTurn(0, 1, living) == -1 &&
          b.GetAlliancePointsForTradeModifier() == 5, "effect removal feeds turn calculation");

    check(g.GetAllianceModifierType(0, 1) == -1 && g.GetAllianceModifierAmount(1, 0) == 0, "pair defaults");
    g.SetAllianceModifierAmount(1, 0, 3, -8);
    check(g.GetAllianceModifierType(0, 1) == 3 && g.GetAllianceModifierAmount(0, 1) == -8 &&
          g.GetAllianceModifierType(0, 0) == -1 && !g.GetAllianceModifierAmount(1, 1) &&
          a.GetAllianceType(1, g) == 2, "symmetric modifier record independent of alliance kind");
    g.alliance_limit = 10;
    g.speed.cost_percent = 150;
    check(b.GetAllianceTurnsUntilEnd(0, g, 21) == -1 && a.GetAllianceTurnsUntilEnd(3, g, 3) == 11,
          "scaled duration without clamping or testing alliance status");
    a.SetPermanentAlliance(3, g, 12);
    check(f.p[3].HasPermanentAlliance(0, g) && a.HasDeclaredFriendship(3, g) &&
          a.GetDeclaredFriendshipTurn(3, g) == 12 && !a.HasPermanentAlliance(1, g), "permanent friend");
    a.SetHasDefensivePact(3, true, g, 13);
    a.SetResearchAgreementTech(3, 6, g, 14);
    check(g.IsInDefensivePact(3, 0) && f.p[3].GetResearchAgreementTech(0, g) == 6 &&
          g.pairs[g.index(3, 0)].research_turn == 14, "pact and research writes");
    a.SetFightingJointWar(2, 3, g, 16);
    a.alive_majors = {0, 1, 2};
    g.war_types[g.index(0, 3)] = 1;
    check(g.GetJointWarTarget(3, 0) == 2 && g.pairs[g.index(0, 3)].joint_turn == 16 &&
          a.NumMajorCivWars(g) == 1, "joint war takes target first and war count uses living majors");
}

void TestGrievanceModifiers() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.ChangeGrievanceGenerationModifier(5);
    b.ChangeGrievanceGenerationModifier(-10);
    AdjustGrievanceGeneration generation;
    check(generation.SupportsRemove() && generation.Initialize(30 * 256 + 15) && generation.amount == 30 &&
          generation.Apply(a) && a.GetGrievanceGenerationModifier() == 35, "generation effect");
    a.ApplyGrievancesFromPlayer(1, 0, g, 3, "ignored");
    check(g.grievance_log.empty() && f.reports.empty(), "zero input returns before applying");
    g.effects.report = [&](Id event, Int first, Int second, Int) {
        check(event == 0x7989583f && first == 0 && second == 1 && g.GetGrievanceScore(0, 1) == 13 &&
              g.GetTensionScore(0, 1) == 13 && g.grievance_log.empty(), "report before log");
    };
    a.ApplyGrievancesFromPlayer(1, 11, g, 4, "promise", "broken", true);
    g.effects.report = {};
    const auto& first = g.grievance_log.at(0);
    check(first.player == 0 && first.other == 1 && first.turn == 4 && first.amount == 13 &&
          first.reason == "promise" && first.detail == "broken" && b.GetWarmongerModifierWith(0, g) == -13,
          "both generation rates contribute before truncation");
    g.grievance_decay_rate = 4;
    a.ChangeGrievanceDecayModifier(5);
    AdjustGrievanceDecay decay;
    DisableGrievanceDecay stop;
    check(decay.SupportsRemove() && decay.Initialize(45 * 256) && decay.amount == 45 && decay.Apply(a) &&
          a.GetGrievanceDecayModifier() == 50 && g.ComputeGrievanceChangePerTurn(0, 1, 5) == -6,
          "holder decay modifier");
    b.SetGrievanceDecayDisabled(false);
    check(stop.SupportsRemove() && stop.Initialize() && stop.Apply(b) && b.IsGrievanceDecayDisabled() &&
          !g.ComputeGrievanceChangePerTurn(0, 1, 5) && stop.Remove(b) && !b.IsGrievanceDecayDisabled() &&
          stop.Initialize(false) && stop.Apply(b) && stop.Remove(b) && b.IsGrievanceDecayDisabled(),
          "disable defaults true and removes by inversion");
    check(decay.Remove(a) && a.GetGrievanceDecayModifier() == 5, "remove decay");
    b.ForgiveGrievancesFromPlayer(0, 100, g, 6, "reverse");
    a.ForgiveGrievancesFromPlayer(1, 4, g, 7, "reduce");
    check(g.grievance_log.size() == 2 && g.grievance_log.back().amount == -5 &&
          g.grievance_log.back().detail.empty() && g.GetGrievanceScore(0, 1) == 8, "forgiveness sign and direction");
    a.ForgiveGrievancesFromPlayer(1, 100, g, 8, "end");
    check(g.GetGrievanceScore(0, 1) == 0 && g.GetTensionScore(0, 1) == 13 &&
          g.grievance_log.back().amount == -8 && generation.Remove(a) && a.GetGrievanceGenerationModifier() == 5,
          "forgiveness limited to held grievances and leaves tension alone");
    a.ApplyGrievancesFromPlayer(1, 1, g, 10, "round");
    check(!g.grievance_log.back().amount && g.pairs.at(g.index(0, 1)).grievance_turn == 10,
          "nonzero input logs even after scaling to zero");
    GrievanceLogItem blank;
    check(blank.reason.empty() && blank.detail.empty(), "empty grievance keys");
    GrievanceLogItem item{1, 3, 11, 8, "test", "value"};
    GrievanceLogItem copy(item);
    copy.reason += " copy";
    GrievanceLogItem moved(std::move(copy));
    check(moved.player == 1 && moved.other == 3 && moved.turn == 11 && moved.amount == 8 &&
          moved.reason == "test copy" && moved.detail == "value" && item.reason == "test" &&
          copy.amount == 8, "copy and move both grievance keys and event fields");
    g.AddGrievanceLogEntry(item, false);
    item.detail.clear();
    check(g.grievance_log.back().detail == "value", "log owns its strings");
    const Int count = g.GetNumGrievanceLogEntries();
    check(count == 5 && g.GetGrievanceLogEntryByIndex(count - 1) == &g.grievance_log.back() &&
          !g.GetGrievanceLogEntryByIndex(count), "live log entry and past-end rejection");
}

void TestAllianceYields() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    auto& c = f.p[2];
    auto& d = f.p[3];
    a.alive_majors = {0, 3, 2, 1};
    const Id types[]{0x40c39831, 0xd22c5d65, 0xd71225de};
    c6::deals::Treaties terms{g, {}, types};
    auto owner = std::make_shared<Int>(34);
    AlliancePlayerResearchAgreement period;
    g.speed.cost_percent = 150;
    a.SetAllianceResearchTurns(3);
    check(period.Initialize(g.speed, 10 * 256 + 255, owner) && period.owner == owner && period.amount == 15 &&
          period.Apply(a, b) && a.GetAllianceResearchTurns() == 15 && b.GetAllianceResearchTurns() == 15 &&
          period.Remove(a, b) && !a.GetAllianceResearchTurns() && !b.GetAllianceResearchTurns(),
          "research period scales after conversion and removes to zero");

    c6::research::GameTechs graph;
    graph.nodes = {{0}, {1}};
    graph.definitions = {{100}, {100}};
    graph.iteration = {0, 1};
    c6::research::PlayerTechs self{graph}, partner{graph};
    g.technologies = &graph;
    g.sources[0].techs = &self;
    g.sources[1].techs = &partner;
    a.SetAllianceScienceMultiplier(1);
    AlliancePlayerScienceForAllyTechs science;
    check(science.Initialize(20 * 256 + 1, owner) && science.owner == owner && science.Apply(a, b) &&
          b.alliance_science == 20 && !a.GetScienceMultiplierFromAlliances(terms), "no research ally");
    g.SetIsAllied(0, 1, 1, 4);
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256, "both queues empty count as equal");
    self.queue = {1};
    partner.queue = {0};
    check(!a.GetScienceMultiplierFromAlliances(terms), "unrelated research");
    self.acquired[0] = true;
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256, "owner knows partner technology");
    self.acquired[0] = false;
    partner.acquired[1] = true;
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256 && science.Remove(a, b) &&
          !a.GetScienceMultiplierFromAlliances(terms) && !b.alliance_science, "ally knows owner technology");

    g.SetIsAllied(0, 2, 0, 4);
    c6::test::ConstructionFixture live;
    auto& ally = live.cities.players[2];
    for (Id id : {5, 6}) ally.cities.try_emplace(id, c6::WorkerCityID{2, id}, live.grants.State(2).religion);
    g.sources[2].cities = &ally;
    std::vector<Id> visits;
    g.sources[2].culture_yield_q8 = [&](Id id) { visits.push_back(id); return 259; };
    AlliancePlayerCultureSharingWithAlly culture;
    a.SetAllianceCultureMultiplier(-1);
    check(culture.Initialize(33 * 256 + 127, owner) && culture.owner == owner && culture.Apply(a, c) &&
          c.alliance_culture == 33 && a.GetCultureFromAlliances(terms) == 168 &&
          visits == std::vector<Id>{5, 6} && culture.Remove(a, c) && !c.alliance_culture &&
          !a.GetCultureFromAlliances(terms), "percentage and each city truncate separately");
    c6::tourism::Player tourist{0}, other{2};
    AlliancePlayerTourismSharingWithAlly tourism;
    check(tourism.Initialize(767, owner) && tourism.owner == owner && tourism.Apply(tourist, other) &&
          tourist.alliance_percent == 2 && other.alliance_percent == 2 && tourism.Remove(tourist, other) &&
          !tourist.alliance_percent && !other.alliance_percent, "tourism writes to existing player components");
    AlliancePlayerEnvoyPointsPerAllyTributary envoys;
    a.SetAllianceEnvoysIncrease(8);
    check(envoys.Initialize(-1, owner) && envoys.owner == owner && envoys.Apply(a, c) &&
          a.alliance_envoys == -1 && c.alliance_envoys == -1 && envoys.Remove(a, c) &&
          !a.alliance_envoys && !c.alliance_envoys, "envoy points use assignment");

    g.SetIsAllied(0, 3, 2, 4);
    g.sources[0].cities = &live.cities.players[0];
    AlliancePlayerFaithIncomeFromAllyReligion faith;
    AlliancePlayerReligiousPressure pressure;
    a.SetAllianceFaithFromCitizens(1);
    a.SetAllianceReligiousPressureIncrease(1);
    check(faith.Initialize(513, owner) && faith.owner == owner && faith.Apply(a, d) && d.alliance_faith == 2 &&
          pressure.Initialize(30 * 256, owner) && pressure.owner == owner && pressure.Apply(a, d) &&
          d.alliance_pressure == 30 && !a.GetFaithBonusFromAlliances(terms, live.religions) &&
          !a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions),
          "no religion founded by partner");
    live.religions.religions.Edit().push_back({7, 3, {}});
    live.city.faith.entries = {{2, 5, 100}};
    check(a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions) == 76,
          "pressure only where there are no followers");
    live.city.faith.entries.push_back({7, 3, 100});
    check(a.GetFaithBonusFromAlliances(terms, live.religions) == 6 * 256 &&
          !a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions) &&
          pressure.Remove(a, d) && faith.Remove(a, d) && !a.alliance_pressure && !d.alliance_pressure &&
          !a.alliance_faith && !d.alliance_faith, "only followers of the ally's faith contribute");
}

void TestRelationships() {
    Fixture f;
    auto& g = f.game;
    check(g.HasMet(0, 0) && !g.HasMet(0, 2) && g.GetMetTurn(1, 1) == -1, "self and new contact");
    g.SetHasMet(2, 0, 7);
    g.SetHasMet(0, 2, 8);
    check(g.GetMetTurn(2, 0) == 8 && g.HasMet(0, 2) && f.p[2].met[0] && f.p[0].met[2],
          "repeat contact writes turn and both player views");
    g.SetHasDeclaredFriendship(3, 1, true, 4);
    g.SetHasDeclaredFriendship(3, 1, true, 5);
    check(g.HasDeclaredFriendship(1, 3) && g.GetDeclaredFriendshipTurn(1, 3) == 5 &&
          !g.HasDeclaredFriendship(3, 3) && g.GetDeclaredFriendshipTurn(1, 4) == -1 &&
          f.signals.size() == 2 && f.reports.back() == std::tuple{0x8654469fu, 3, 1, 1},
          "friendship stamps and signals even a repeated declaration");
    g.SetIsInDefensivePact(3, 0, true, 2);
    check(g.IsInDefensivePact(0, 3) && !g.IsInDefensivePact(0, 0) && g.pairs[0].pact_turn == 2,
          "symmetric defensive pact");
    g.allies_share_visibility = true;
    g.SetPermanentAlliance(2, 3, 9);
    check(g.IsPermanentlyAllied(3, 2) && !g.IsAllied(2, 3) && g.HasDeclaredFriendship(2, 3) &&
          !g.IsInDefensivePact(2, 3) && f.signals.back() == std::tuple{alliance_started, 2, 3, -1} &&
          f.visibility == decltype(f.visibility){{2, 3, true}, {3, 2, true}}, "permanent grants");

    f.visibility.clear();
    f.p[1].shared_visibility = true;
    g.SetIsAllied(1, 3, 0, 6);
    const auto count = f.signals.size();
    g.SetIsAllied(3, 1, 0, 6);
    check(g.GetAllianceType(3, 1) == 0 && g.GetAllianceType(1, 1) == -1 &&
          g.IsInDefensivePact(3, 1) && f.signals.size() == count && f.visibility.size() == 2 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 1, 3, 0}, "enum zero and same-turn duplicate");
    g.SetIsAllied(1, 3, 0, 7);
    g.ResetAllianceDuration(3, 1, 8);
    check(g.GetDeclaredAllianceTurn(1, 3) == 8 && g.GetDeclaredAllianceTurn(-1, 1) == -1 &&
          f.signals.size() == count + 2 && f.visibility.size() == 2, "renew and reset");
    g.SetIsAllied(3, 1, -1, 10);
    g.ResetAllianceDuration(1, 3, 11);
    check(!g.IsInDefensivePact(1, 3) && g.GetDeclaredAllianceTurn(3, 1) == 10 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 3, 1, 1} &&
          f.reports[f.reports.size()-2] == std::tuple{0x068c17efu, 3, 1, 0} &&
          f.visibility.back() == std::tuple{1, 3, false}, "removal effects and ignored reset");
}

void TestPlayerAlliance() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.IndividualSetHasAllied(6, 0, g, 1);
    check(f.signals.empty(), "invalid player");
    c6::religion::PlayerReligion religion{0};
    c6::found_city::Player cities[2];
    for (Int i : {0, 1}) {
        cities[i].cities.try_emplace(3, c6::WorkerCityID{i, 3}, religion);
        g.sources[i].cities = &cities[i];
    }
    c6::initialization::Player roster;
    roster.city_order = {3, 1};
    cities[0].cities.try_emplace(1, c6::WorkerCityID{0, 1}, religion);
    g.sources[0].roster = &roster;
    std::vector<Int> order;
    g.effects.displace_spies = [&](c6::WorkerCityID key, Int other) {
        check(key.owner == 1 - other, "spy visitor");
        order.push_back(key.id == 1 ? 2 : key.owner);
    };
    g.effects.expel = [&](Int owner, Int) { order.push_back(10 + owner); };
    g.effects.recheck_visibility = [&](Int first, Int) { order.push_back(20 + first); };
    a.SetHasOpenBordersFrom(1, true, g, 1);
    a.SetHasAllied(1, 2, g, 2);
    b.IndividualSetHasAllied(0, 2, g, 3);
    check(a.allied[1] && b.allied[0] && a.open_borders_from[1] == 2 && b.open_borders_from[0] == 1 &&
          order == std::vector<Int>{0, 2, 1, 20}, "grant both borders and displace in city order once");
    a.IndividualSetHasAllied(1, 3, g, 4);
    check(a.open_borders_from[1] == 2 && order.size() == 8, "type switch keeps border count");
    order.clear();
    b.SetHasAllied(0, -1, g, 5);
    check(!a.allied[1] && !b.allied[0] && a.open_borders_from[1] == 1 && b.borders_closed_turn[0] == 5 &&
          order == std::vector<Int>{11, 1, 0, 2, 21}, "last border closes before spy checks");
    b.SetHasOpenBordersFrom(0, false, g, 6);
    check(b.open_borders_from[0] == 0 && b.borders_closed_turn[0] == 6 && order.back() == 11 &&
          f.signals.back() == std::tuple{borders, 1, 0, 0}, "already closed still expels");
    g.SetPermanentAlliance(0, 1, 6);
    a.SetHasAllied(1, 2, g, 7);
    check(a.open_borders_from[1] == 1 && !b.open_borders_from[0], "permanent skips border grants");
}

void TestPoints() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    a.alliance_points.resize(2);
    a.ChangeAlliancePointsWithPlayer(2, 8);
    a.ChangeAlliancePointsWithPlayer(-1, 8);
    check(!a.GetAlliancePointsWithPlayer(-1) && !a.GetAlliancePointsWithPlayer(2), "invalid indices");
    a.ChangeAlliancePointsWithPlayer(1, -1);
    check(!a.GetAllianceLevelWithPlayer(1, g), "negative points");
    g.speed.cost_percent = 150;
    a.ChangeAlliancePointsWithPlayer(1, 15);
    check(a.GetAllianceLevelWithPlayer(1, g) == 1 && a.GetAlliancePointsWithPlayer(1) == 14,
          "game speed threshold");
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAllianceLevelWithPlayer(1, g) == 2, "inclusive threshold");
    a.alliance_points[1] = std::numeric_limits<Int>::max();
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAlliancePointsWithPlayer(1) == std::numeric_limits<Int>::min(), "signed wrap");
    g.points_multiplier = 10;
    g.points_trade = 4;
    g.points_society = 7;
    a.trade_modifier = 2;
    f.p[1].trade_modifier = -1;
    a.common_enemy_modifier = 3;
    f.p[1].common_enemy_modifier = 2;
    a.alliance_modifier = -2;
    f.p[1].alliance_modifier = 3;
    g.effects.same_society = [](Int a, Int b) { return a == 0 && b == 1 ? 0 : -1; };
    for (Int enemy : {2, 3}) for (Int owner : {0, 1}) g.war_types[g.index(enemy, owner)] = 0;
    c6::Map map{44, 26, true, false};
    c6::trade::Manager trade{map};
    const c6::WorkerCityID one{0, 1}, two{0, 2}, three{1, 3};
    trade.cities = {{one}, {two}, {three}};
    auto route = [&](auto from, auto to) {
        trade.graph.AddPath(from, to, {1, 2});
        trade.graph.AddRoute(from, to, {});
    };
    route(one, three);
    route(two, three);
    g.trade = &trade;
    check(CountOutgoingRoutesTo(trade, 0, 1) == 2 && !CountOutgoingRoutesTo(trade, 1, 0) &&
          g.GetAlliancePointsPerTurn(0, 1, {}) == 23, "one bonus per direction independent of count");
    route(three, one);
    const Int living[]{3, 1, 2, 0};
    check(g.GetAlliancePointsPerTurn(0, 1, living) == 33, "two directions, one common enemy bonus");
}

void TestScores() {
    Fixture f;
    auto& g = f.game;
    auto& pair = g.pairs.at(g.index(1, 2));
    g.ChangeGrievanceAndTension(1, 2, -12, 4);
    check(g.GetGrievanceScore(2, 1) == 12 && g.GetGrievanceScore(1, 2) == -12 &&
          g.GetTensionScore(1, 2) == 12 && g.GetLastTensionIncreaseTurn(2, 1) == 4,
          "negative grievance assigns other holder and positive tension");
    g.ChangeGrievanceScore(1, 2, 15, 5);
    g.ChangeTensionScore(2, 1, -13, 5);
    check(pair.holder == 1 && pair.grievance == 3 && pair.grievance_turn == 5 &&
          !g.GetTensionScore(2, 1) && g.GetLastTensionIncreaseTurn(1, 2) == 4, "crossover and floor");
    g.ChangeGrievanceScore(2, 1, 3, 6);
    check(!g.GetGrievanceScore(1, 2) && pair.holder == 1, "exact cancellation retains holder");
    g.DecayGrievanceScore(1, 2, 7);
    check(pair.holder == -1 && pair.grievance_turn == 6 && !g.GetGrievanceScore(1, 2) &&
          !g.GetTensionScore(1, 1) && !g.GetGrievanceScore(1, 1) &&
          g.GetLastTensionIncreaseTurn(-1, 2) == -1, "decay clears holder without restamping");
    g.ChangeGrievanceAndTension(1, 2, 19, 7);
    g.grievance_decay_rate = 5;
    f.p[1].grievance_decay_disabled = true;
    f.p[1].grievance_decay_modifier = 50;
    check(g.ComputeGrievanceChangePerTurn(1, 2, 8) == -7 &&
          g.GetGrievanceChangePerTurn(2, 1, 8) == -7, "holder percent truncates toward zero");
    f.p[2].grievance_decay_disabled = true;
    check(!g.ComputeGrievanceChangePerTurn(1, 2, 8), "other player disables decay");
    f.p[2].grievance_decay_disabled = false;
    f.p[1].grievance_decay_modifier = -30;
    g.war_types[g.index(1, 2)] = 0;
    check(!g.ComputeGrievanceChangePerTurn(2, 1, 8), "wartime freeze");
    g.war_types[g.index(1, 2)] = -1;
    g.DecayGrievanceScore(2, 1, 9);
    check(g.GetGrievanceScore(1, 2) == 14 && g.GetTensionScore(2, 1) == 19,
          "negative modifier ignored, tension unaffected");
}

void TestOccupation() {
    Fixture f;
    auto& g = f.game;
    g.grievance_decay_rate = 6;
    g.possess_capital = 12;
    g.possess_city = 3;
    c6::city_transfer::Diplomacy occ[2];
    occ[0].occupying[1] = occ[1].occupying[0] = true;
    g.sources[0].occupation = &occ[0];
    g.sources[1].occupation = &occ[1];
    c6::religion::PlayerReligion religion{1};
    c6::found_city::Player cities;
    auto& city = cities.cities.try_emplace(7, c6::WorkerCityID{1, 7}, religion).first->second;
    city.original_capital = true;
    city.identity.original_owner = 0;
    g.sources[1].cities = &cities;
    check(g.sources[1].IsOccupyingOriginalCapital(0) && !g.sources[1].IsOccupyingOriginalCapital(1),
          "original capital checks original owner");
    g.DecayGrievanceScore(0, 1, 1);
    auto& pair = g.pairs[g.index(0, 1)];
    check(pair.grievance == 9 && pair.holder == -1 && g.GetGrievanceScore(0, 1) == 0,
          "occupation without a holder changes the raw amount only");
    g.ChangeGrievanceScore(0, 1, 1, 2);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 2) == 3 && g.ComputeGrievanceChangePerTurn(1, 0, 2) == 3,
          "occupation signs and capital precedence");
    c6::identity::Player player{.id=1};
    c6::identity::Context world{};
    c6::governors::Rules rules;
    c6::City capital{1, 0};
    c6::identity::CulturalIdentity host{capital, 0, {21, 12}};
    host.capital = true;
    c6::governors::Site site{7, host};
    c6::governors::Governors governors{player, world, rules, {&site, 1}};
    auto& governor = governors.instances[2];
    governor.id = 0x20002;
    governor.assigned = site.key();
    g.sources[1].governors = &governors;
    const c6::governors::AdjustGovernorAlliancePoints points{5};
    const c6::governors::AdjustGovernorGrievenceScore score{7, 2};
    points.Apply(governors, governor);
    score.Apply(governors, governor);
    governor.AddModifiedGrievancePoints(-1, 3);
    check(governor.GetModifiedGrievancePointsCalculated(6) == 6 &&
          !governor.GetModifiedGrievancePointsCalculated(5),
          "governor intervals");
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "assignment alone has no effect");
    governor.established = true;
    check(g.ComputeGrievanceChangePerTurn(1, 0, 6) == -3 && g.GetAlliancePointsPerTurn(0, 1, {}) == 5,
          "established governor at holder capital");
    points.Remove(governors, governor);
    score.Remove(governors, governor);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 4 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "live removal leaves the independent negative score");
    host.capital = false;
    governor.ChangeAlliancePoints(-2);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "non-capital and nonpositive governor points");
}

void TestTurn() {
    Fixture f;
    auto& g = f.game;
    const Int living[]{2, 0, 1};
    g.ever_alive_majors = {3, 1, 2, 0};
    g.points_multiplier = 5;
    g.friendship_limit = 10;
    g.alliance_limit = 20;
    g.speed.scaling = {{0xafc894aa, 100, {{10, 4}, {20, 3}}}};
    g.grievance_decay_rate = 4;
    g.SetHasMet(0, 3, 0);
    g.SetHasMet(1, 3, 0);
    g.war_types[g.index(1, 3)] = 0;
    for (Int i : {0, 1, 2}) g.ChangeGrievanceScore(i, 3, 9, 1);
    f.p[0].SetHasAllied(2, 1, g, 1);
    g.SetHasDeclaredFriendship(0, 2, true, 1);
    g.SetHasDeclaredFriendship(1, 2, true, 1);
    g.SetPermanentAlliance(0, 1, 1);
    f.p[0].SetHasAllied(1, 1, g, 0);
    f.p[2].alliance_points[0] = 9;
    f.signals.clear();
    g.DoTurn(4, living);
    check(f.notices.empty() && f.signals.empty() && g.IsAllied(1, 0) &&
          f.p[2].alliance_points[0] == 14 && f.p[0].alliance_points[2] == 5,
          "cutoff gate, lower ID level drives signal");
    check(g.GetGrievanceScore(0, 3) == 5 && g.GetGrievanceScore(1, 3) == 9 &&
          g.GetGrievanceScore(2, 3) == 9, "ever-alive decay skips wars and unmet");
    g.DoTurn(5, living);
    check(!g.IsAllied(0, 2) && !g.HasDeclaredFriendship(2, 0) && g.HasDeclaredFriendship(1, 2) &&
          g.HasDeclaredFriendship(1, 0) && !g.IsAllied(0, 1) && g.IsPermanentlyAllied(1, 0) &&
          g.GetDeclaredFriendshipTurn(0, 2) == 5 && g.GetGrievanceScore(0, 3) == 1,
          "expiry and permanent friendship exception");
    check(f.signals.at(0) == std::tuple{alliance_level, 0, 2, 2} &&
          f.signals.at(1) == std::tuple{alliance_level, 0, 1, 2} &&
          f.signals.at(2) == std::tuple{alliance_ended, 2, 0, 1},
          "points pass precedes roster-ordered expiration");
    check(f.notices == decltype(f.notices){{0x26f5feecu, 2, 0}, {0x26f5feecu, 0, 2},
          {0x26f5feecu, 1, 0}, {0x26f5feecu, 0, 1}, {0xff0932c7u, 0, 2},
          {0xff0932c7u, 2, 0}, {0xff0932c7u, 1, 0}, {0xff0932c7u, 0, 1}},
          "notifications second party first, once per pair");
    f.notices.clear();
    g.DoTurn(6, living);
    check(!g.HasDeclaredFriendship(1, 2) && !g.GetGrievanceScore(0, 3) &&
          f.notices == decltype(f.notices){{0x8090125au, 1, 2}, {0x8090125au, 2, 1}},
          "strictly older friendship expires");
}

void TestResearch() {
    Fixture f;
    auto& g = f.game;
    c6::research::GameTechs graph;
    for (Int i = 0; i < 5; ++i) {
        graph.nodes.push_back({i});
        graph.definitions.push_back({100});
        graph.boosts.push_back({i, 40});
    }
    graph.definitions[4].repeatable = true;
    graph.iteration = {2, -1, 1, 0, 3, 4};
    c6::research::PlayerTechs a{graph}, b{graph};
    a.acquired[0] = true;
    b.acquired[2] = b.acquired[3] = b.acquired[4] = true;
    b.boost_triggered[1] = true;
    g.technologies = &graph;
    g.sources[0].techs = &a;
    g.sources[1].techs = &b;
    check(g.FindBestTechtoStealFromPlayer(0, -1) == -1 &&
          g.FindBestTechtoStealFromPlayer(0, 1) == 3, "last nonrepeatable technology");
    g.critical_techs = {2, 1, 4};
    check(g.FindBestTechtoStealFromPlayer(0, 1) == 1 && g.FindBestTechtoStealFromPlayer(1, 0) == 0,
          "critical takes priority, partner boost qualifies");
    graph.definitions[1].present = false;
    check(g.FindBestTechtoStealFromPlayer(0, 1) == 2, "skip missing technology rows");
    graph.definitions[1].present = true;
    g.SetIsAllied(0, 1, 3, 2);
    g.research_alliance = 3;
    g.friendship_limit = 4;
    g.alliance_limit = 6;
    f.p[0].alliance_research_turns = 2;
    check(f.p[0].GetAllianceResearchTurns() == 2, "research period");
    std::vector<Int> awards;
    for (Int owner : {0, 1}) {
        g.sources[owner].research_effects.boost = [&, owner](auto type, Int tech, Int, Int source) {
            if (type != c6::research::BoostReport::triggered) return;
            check(source == 5 && (!owner || a.boost_triggered[1]), "ordered boosts with source five");
            awards.push_back(tech);
        };
    }
    const Int living[]{1, 0};
    g.DoTurn(4, living);
    g.DoTurn(5, living);
    check(awards.empty(), "friendship gate and partial period");
    g.DoTurn(6, living);
    check(awards == std::vector<Int>{1, 0} && a.progress_q8[1] > 0 && b.progress_q8[0] > 0 &&
          g.FindBestTechtoStealFromPlayer(1, 0) == -1, "two directed boosts");
    g.DoTurn(8, living);
    check(awards == std::vector<Int>{1, 0, 2} && g.IsAllied(0, 1), "exact alliance cutoff");
    g.DoTurn(10, living);
    check(!g.IsAllied(0, 1) && !a.boost_triggered[3], "expiry occurs before research");
}
} // namespace

int main() {
    try {
        TestRelationComponent();
        TestRelationSetup();
        TestDiplomaticFavor();
        TestWearinessDistribution();
        TestWarModifiers();
        TestAllianceModifiers();
        TestGrievanceModifiers();
        TestAllianceYields();
        TestRelationships();
        TestPlayerAlliance();
        TestPoints();
        TestScores();
        TestOccupation();
        TestTurn();
        TestResearch();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelations
// XP2 test 0x2981860
void test_0x2981860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2981860";
}
// XP2 test 0x29819b0
void test_0x29819b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29819b0";
}
// XP2 test 0x29820f0
void test_0x29820f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29820f0";
}
// XP2 test 0x2982190
void test_0x2982190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2982190";
}
// XP2 test 0x2985c70
void test_0x2985c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985c70";
}
// XP2 test 0x2982250
void test_0x2982250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2982250";
}
// XP2 test 0x2985d10
void test_0x2985d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985d10";
}
// XP2 test 0x2985db0
void test_0x2985db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985db0";
}
// XP2 test 0x2985e40
void test_0x2985e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985e40";
}
// XP2 test 0x2985ee0
void test_0x2985ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985ee0";
}
// XP2 test 0x2985f80
void test_0x2985f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985f80";
}
// XP2 test 0x2986070
void test_0x2986070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2986070";
}
// XP2 test 0x2986160
void test_0x2986160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2986160";
}
// XP2 test 0x2986250
void test_0x2986250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2986250";
}
// XP2 test 0x29863a0
void test_0x29863a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29863a0";
}
// XP2 test 0x2985c20
void test_0x2985c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2985c20";
}
// XP2 test 0x2986500
void test_0x2986500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2986500";
}
// XP2 test 0x2983d30
void test_0x2983d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2983d30";
}
// XP2 test 0x2984c20
void test_0x2984c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2984c20";
}
// XP2 test 0x2988140
void test_0x2988140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988140";
}
// XP2 test 0x2988430
void test_0x2988430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988430";
}
// XP2 test 0x2988530
void test_0x2988530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988530";
}
// XP2 test 0x29885d0
void test_0x29885d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29885d0";
}
// XP2 test 0x2988610
void test_0x2988610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988610";
}
// XP2 test 0x2988810
void test_0x2988810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988810";
}
// XP2 test 0x2988180
void test_0x2988180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988180";
}
// XP2 test 0x2988470
void test_0x2988470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988470";
}
// XP2 test 0x2988650
void test_0x2988650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988650";
}
// XP2 test 0x2988850
void test_0x2988850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988850";
}
// XP2 test 0x29886e0
void test_0x29886e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29886e0";
}
// XP2 test 0x2988110
void test_0x2988110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988110";
}
// XP2 test 0x2988350
void test_0x2988350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988350";
}
// XP2 test 0x2988500
void test_0x2988500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988500";
}
// XP2 test 0x2988570
void test_0x2988570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2988570";
}
// XP2 test 0x29885a0
void test_0x29885a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29885a0";
}
// XP2 test 0x29887e0
void test_0x29887e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29887e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Diplomacy::Instance
// XP2 test 0x2be2b60
void test_0x2be2b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2b60";
}
// XP2 test 0x2be2680
void test_0x2be2680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2680";
}
// XP2 test 0x2be26a0
void test_0x2be26a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be26a0";
}
// XP2 test 0x2be2b80
void test_0x2be2b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2b80";
}
// XP2 test 0x2be2720
void test_0x2be2720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2720";
}
// XP2 test 0x2be26e0
void test_0x2be26e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be26e0";
}
// XP2 test 0x2be26f0
void test_0x2be26f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be26f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBlockEntryUnitType
// XP2 test 0x24374f0
void test_0x24374f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24374f0";
}
// XP2 test 0x25e7480
void test_0x25e7480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e7480";
}
// XP2 test 0x23ce080
void test_0x23ce080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce080";
}
// XP2 test 0x23ce090
void test_0x23ce090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceDecay
// XP2 test 0x2437a80
void test_0x2437a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437a80";
}
// XP2 test 0x25f5dd0
void test_0x25f5dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f5dd0";
}
// XP2 test 0x23d14d0
void test_0x23d14d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d14d0";
}
// XP2 test 0x23d14e0
void test_0x23d14e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d14e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceGeneration
// XP2 test 0x2437aa0
void test_0x2437aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437aa0";
}
// XP2 test 0x25f6330
void test_0x25f6330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f6330";
}
// XP2 test 0x23d15e0
void test_0x23d15e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d15e0";
}
// XP2 test 0x23d15f0
void test_0x23d15f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d15f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier
// XP2 test 0x2435f10
void test_0x2435f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435f10";
}
// XP2 test 0x2584a90
void test_0x2584a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2584a90";
}
// XP2 test 0x23a5700
void test_0x23a5700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5700";
}
// XP2 test 0x23a5710
void test_0x23a5710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForModifier
// XP2 test 0x2435f30
void test_0x2435f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435f30";
}
// XP2 test 0x2584ff0
void test_0x2584ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2584ff0";
}
// XP2 test 0x23a57e0
void test_0x23a57e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a57e0";
}
// XP2 test 0x23a57f0
void test_0x23a57f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a57f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier
// XP2 test 0x2435f50
void test_0x2435f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435f50";
}
// XP2 test 0x2585550
void test_0x2585550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2585550";
}
// XP2 test 0x23a58c0
void test_0x23a58c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a58c0";
}
// XP2 test 0x23a58d0
void test_0x23a58d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a58d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount
// XP2 test 0x2431f80
void test_0x2431f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431f80";
}
// XP2 test 0x24926a0
void test_0x24926a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24926a0";
}
// XP2 test 0x234dfc0
void test_0x234dfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dfc0";
}
// XP2 test 0x234dfd0
void test_0x234dfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEnforceBorders
// XP2 test 0x2432040
void test_0x2432040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432040";
}
// XP2 test 0x24946e0
void test_0x24946e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24946e0";
}
// XP2 test 0x234e5b0
void test_0x234e5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e5b0";
}
// XP2 test 0x234e5c0
void test_0x234e5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarExperience
// XP2 test 0x2432190
void test_0x2432190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432190";
}
// XP2 test 0x2497820
void test_0x2497820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2497820";
}
// XP2 test 0x234f180
void test_0x234f180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f180";
}
// XP2 test 0x234f190
void test_0x234f190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarPlunder
// XP2 test 0x24321b0
void test_0x24321b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24321b0";
}
// XP2 test 0x2497d80
void test_0x2497d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2497d80";
}
// XP2 test 0x234f260
void test_0x234f260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f260";
}
// XP2 test 0x234f270
void test_0x234f270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerMaxWarmongerPercent
// XP2 test 0x24321f0
void test_0x24321f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24321f0";
}
// XP2 test 0x2498840
void test_0x2498840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2498840";
}
// XP2 test 0x234f420
void test_0x234f420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f420";
}
// XP2 test 0x234f430
void test_0x234f430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance
// XP2 test 0x2432250
void test_0x2432250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432250";
}
// XP2 test 0x2499860
void test_0x2499860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2499860";
}
// XP2 test 0x234f670
void test_0x234f670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f670";
}
// XP2 test 0x234f680
void test_0x234f680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWarmongerMultiplier
// XP2 test 0x24363b0
void test_0x24363b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24363b0";
}
// XP2 test 0x23a83c0
void test_0x23a83c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a83c0";
}
// XP2 test 0x23a83d0
void test_0x23a83d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a83d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWarWeariness
// XP2 test 0x2433880
void test_0x2433880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433880";
}
// XP2 test 0x24ccba0
void test_0x24ccba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ccba0";
}
// XP2 test 0x235c440
void test_0x235c440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c440";
}
// XP2 test 0x235c450
void test_0x235c450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerCultureSharingWithAlly
// XP2 test 0x2436700
void test_0x2436700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436700";
}
// XP2 test 0x2436730
void test_0x2436730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436730";
}
// XP2 test 0x2597e90
void test_0x2597e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2597e90";
}
// XP2 test 0x23aa1d0
void test_0x23aa1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa1d0";
}
// XP2 test 0x23aa1e0
void test_0x23aa1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary
// XP2 test 0x2436750
void test_0x2436750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436750";
}
// XP2 test 0x2436780
void test_0x2436780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436780";
}
// XP2 test 0x25983f0
void test_0x25983f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25983f0";
}
// XP2 test 0x23aa340
void test_0x23aa340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa340";
}
// XP2 test 0x23aa350
void test_0x23aa350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion
// XP2 test 0x24368e0
void test_0x24368e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24368e0";
}
// XP2 test 0x2436910
void test_0x2436910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436910";
}
// XP2 test 0x2599ed0
void test_0x2599ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2599ed0";
}
// XP2 test 0x23aaa80
void test_0x23aaa80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aaa80";
}
// XP2 test 0x23aaa90
void test_0x23aaa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aaa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerReligiousPressure
// XP2 test 0x24367a0
void test_0x24367a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24367a0";
}
// XP2 test 0x24367d0
void test_0x24367d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24367d0";
}
// XP2 test 0x2598950
void test_0x2598950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2598950";
}
// XP2 test 0x23aa4b0
void test_0x23aa4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa4b0";
}
// XP2 test 0x23aa4c0
void test_0x23aa4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerResearchAgreement
// XP2 test 0x24367f0
void test_0x24367f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24367f0";
}
// XP2 test 0x2436820
void test_0x2436820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436820";
}
// XP2 test 0x2598eb0
void test_0x2598eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2598eb0";
}
// XP2 test 0x23aa620
void test_0x23aa620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa620";
}
// XP2 test 0x23aa630
void test_0x23aa630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerScienceForAllyTechs
// XP2 test 0x2436840
void test_0x2436840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436840";
}
// XP2 test 0x2436870
void test_0x2436870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436870";
}
// XP2 test 0x2599410
void test_0x2599410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2599410";
}
// XP2 test 0x23aa7a0
void test_0x23aa7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa7a0";
}
// XP2 test 0x23aa7b0
void test_0x23aa7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerTourismSharingWithAlly
// XP2 test 0x2436890
void test_0x2436890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436890";
}
// XP2 test 0x24368c0
void test_0x24368c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24368c0";
}
// XP2 test 0x2599970
void test_0x2599970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2599970";
}
// XP2 test 0x23aa910
void test_0x23aa910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa910";
}
// XP2 test 0x23aa920
void test_0x23aa920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DisableGrievanceDecay
// XP2 test 0x2438ae0
void test_0x2438ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438ae0";
}
// XP2 test 0x261d500
void test_0x261d500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x261d500";
}
// XP2 test 0x23dc710
void test_0x23dc710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dc710";
}
// XP2 test 0x23dc720
void test_0x23dc720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dc720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromDelegations
// XP2 test 0x2438c00
void test_0x2438c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438c00";
}
// XP2 test 0x26206c0
void test_0x26206c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26206c0";
}
// XP2 test 0x23dd4e0
void test_0x23dd4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dd4e0";
}
// XP2 test 0x23dd4f0
void test_0x23dd4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dd4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromEmbassies
// XP2 test 0x2438c20
void test_0x2438c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438c20";
}
// XP2 test 0x2620c20
void test_0x2620c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2620c20";
}
// XP2 test 0x23dd5c0
void test_0x23dd5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dd5c0";
}
// XP2 test 0x23dd5d0
void test_0x23dd5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dd5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
// XP2 test 0x2be2670
void test_0x2be2670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2670";
}
#endif // XP2 scaffold
