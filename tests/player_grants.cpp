#include "c6/player_grants.hpp"
#include "c6/harvest.hpp"
#include "c6/unit_pillage.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::player_effects;
using List = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void queue_removal() {
    Player player;
    Grants grants{player};
    CityBuildQueue q;
    const BuildQueueNode project{{ProductionKind::project, 1}}, unit{{ProductionKind::unit, 1}};
    q.entries = {project, unit, project, project};
    q.projects_q8 = {17, 44};
    List trace;
    q.effects.new_front[0] = [&] { trace.push_back(8); return true; };
    q.effects.report_removed = [&](Id index) { trace.push_back(index); };
    q.effects.report = [&](QueueChange change) { trace.push_back(change == QueueChange::cleared ? 5 : 6); };
    q.effects.choose_production = [&] { trace.push_back(7); };
    grants.report_order = [&](CityBuildQueue& source, Id order, Id item) {
        check(&source == &q && order == 3 && item == -1, "removed project report");
        trace.push_back(9);
    };
    check(grants.JustRemoveProject(q, 1) && q.entries == std::vector{unit} &&
          q.projects_q8 == List{17, 0} && q.pending_front && trace == List{9,0,9,1,9,1},
          "restart after removal, discard project progress and defer next front");
    check(!grants.RemoveProject(q, 0) && q.projects_q8[0] == 0 && q.pending_front,
          "no order match leaves pending front alone");
    q.entries.insert(q.entries.begin(), project);
    check(grants.RemoveProject(q, 1) && !q.pending_front && trace == List{9,0,9,1,9,1,9,0,8,6},
          "new front after all matches removed");
    trace.clear();
    q.entries = {project};
    check(grants.RemoveProject(q, 1) && q.entries.empty() && trace == List{9,5,7},
          "cleared and production choice order");
    q.entries = {project};
    q.effects.delayed_death = true;
    trace.clear();
    check(grants.JustRemoveProject(q, 1) && trace.empty() &&
          !grants.JustRemoveProject(q, -1), "delayed death suppresses all removal reports");
}

void projects() {
    Player player;
    player.city_order = {8, 3};
    player.allowed_projects.resize(2);
    Grants grants{player};
    CityBuildQueue a, b;
    List calls;
    grants.city = [&](Id city) -> CityBuildQueue& {
        calls.push_back(city);
        return city == 8 ? a : b;
    };
    std::vector<ProjectDefinition> types(2);
    types[1].unlocks_from_effect = true;
    ProjectStats stats{{0, 0}};
    ProjectProduction work{types, stats};
    grants.Bind(work);
    a.effects.projects = &work;
    a.projects_q8 = {0, 25};
    b.projects_q8 = {0, 36};
    a.entries = {{{ProductionKind::project, 1}}};
    AddPlayerProjectAvailability effect;
    check(effect.Initialize({.project = 1}) && effect.SupportsRemove() &&
          !a.CanAdvance(1, false, false, nullptr) && effect.Apply(grants) &&
          a.CanAdvance(1, false, false, nullptr), "grant feeds project eligibility");
    grants.AddSpecialAllowedProject(1);
    grants.RemoveSpecialAllowedProject(1);
    check(grants.GetSpecialAllowedProject(1) && calls.empty() && a.entries.size() == 1,
          "stacked grant remains");
    check(effect.Remove(grants) && !grants.GetSpecialAllowedProject(1) && calls == List{8,3} &&
          a.entries.empty() && !a.projects_q8[1] && !b.projects_q8[1], "last grant clears all cities");
    grants.RemoveSpecialAllowedProject(1);
    check(!grants.GetSpecialAllowedProject(1) && player.allowed_projects[1] == -1 && calls.size() == 2,
          "negative count does not repeat cleanup");
    Id lookups = 0;
    grants.project_index = [&](Id raw) { check(raw == 45, "raw key"); ++lookups; return 0; };
    grants.AddSpecialAllowedProject(45);
    check(grants.GetSpecialAllowedProject(45), "index lookup");
    grants.RemoveSpecialAllowedProject(45);
    check(lookups == 4 && calls == List{8,3,8,3}, "decrement and zero check resolve separately");
}

void improvements() {
    Player player;
    Grants grants{player};
    AdjustPlayerValidImprovement effect;
    grants.AddSpecialAllowedImprovement(3);
    check(effect.Initialize({.improvements = {2,3,4,3}}) && effect.Apply(grants) &&
          grants.GetSpecialAllowedImprovement(3), "ordered duplicate grants");
    grants.RemoveSpecialAllowedImprovement(3);
    check(player.allowed_improvements == List{2,3,4,3}, "first matching entry removed");
    check(effect.Remove(grants) && !grants.GetSpecialAllowedImprovement(3) &&
          player.allowed_improvements.empty() && effect.Initialize({}) && effect.Apply(grants) &&
          player.allowed_improvements.empty(), "reset grant list");
    player.hut_replacements.resize(4, -1);
    grants.SetModifiedGoody(1, 2);
    AdjustImprovementGoodyHut change;
    check(change.Initialize({.improvement = 1, .hut = 3}) && change.Apply(grants) &&
          player.hut_replacements[1] == 3 && change.Remove(grants) &&
          player.hut_replacements[1] == -1, "replacement clears without restoring overwritten entry");
    grants.RemoveModifiedGoody(1);
    check(player.hut_replacements == List(4, -1), "removal idempotent");
}

void chopping() {
    Player player;
    Grants grants{player};
    harvest::Player view;
    view.live = &player;
    AdjustPlayerAddChopYield bonus;
    AdjustPlayerBanChop ban;
    check(bonus.Initialize({.feature = 2, .yield = 3, .amount_q8 = 1025}) && bonus.SupportsRemove() &&
          bonus.Apply(grants) && view.GetChopExtraYield(2, 3) == 4 && ban.Initialize({.feature = 2}) &&
          ban.SupportsRemove() && ban.Apply(grants) && view.IsChopBanned(2), "live harvest bonuses");
    grants.AddChopFeatureBehavior(2, false, 6, 14);
    grants.AddChopFeatureBehavior(2, true, 3, 22);
    grants.AddChopFeatureBehavior(0, false, 3, 18);
    check(bonus.Remove(grants) && player.chop_behaviors.size() == 2 && view.IsChopBanned(2) &&
          view.GetChopExtraYield(2, 3) == 0 && view.GetChopExtraYield(2, 6) == 0,
          "equal feature and either matching ban or matching yield");
    check(ban.Remove(grants) && !view.IsChopBanned(2) && view.GetChopExtraYield(0, 3) == 18,
          "other feature preserved");
    grants.RemoveChopFeatureBehavior(0, true, 3);
    check(player.chop_behaviors.empty(), "yield match alone on same feature");
}

void pillage_grants() {
    using unit_pillage::Plunder;
    Player player;
    Grants grants{player};
    unit_pillage::Player view;
    view.live = &player;
    AdjustAdditionalPillaging bonus;
    check(bonus.Initialize({.improvement = 4, .amount_q8 = -1, .district = 3,
                            .plunder_type = "PLUNDER_GOLD"}) && bonus.Apply(grants), "plunder name");
    grants.AddAdditionalPillaging(1, 4, 3, 5);
    grants.AddAdditionalPillaging(2, 4, 7, 8);
    grants.AddAdditionalPillaging(1, 4, 3, -1);
    check(grants.GetAdditionalPillagingPlunderTypesDistrict(3) == List{1,1,1} &&
          grants.GetAdditionalPillagingPlunderTypesImprovement(4) == List{1,1,2,1},
          "preserve plunder type order and duplicates");
    check(bonus.Remove(grants) && view.GetAdditionalPillagingAmountImprovement(4, Plunder::gold)
          == List{5,-1}, "remove only first exact match");
    grants.RemoveAdditionalPillaging(1, 4, 3, 5);
    check(view.GetAdditionalPillagingAmountDistrict(3, Plunder::gold) == List{-1} &&
          bonus.Initialize({}) && bonus.plunder == -1, "district query and unknown plunder");
}
} // namespace

int main() try {
    queue_removal();
    projects();
    improvements();
    chopping();
    pillage_grants();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AddPlayerProjectAvailability
// XP2 test 0x2430ed0
void test_0x2430ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430ed0";
}
// XP2 test 0x246a560
void test_0x246a560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246a560";
}
// XP2 test 0x2344080
void test_0x2344080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344080";
}
// XP2 test 0x2344090
void test_0x2344090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdditionalPillaging
// XP2 test 0x2437300
void test_0x2437300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437300";
}
// XP2 test 0x25e2900
void test_0x25e2900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e2900";
}
// XP2 test 0x23cccc0
void test_0x23cccc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cccc0";
}
// XP2 test 0x23cccd0
void test_0x23cccd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cccd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementGoodyHut
// XP2 test 0x2431ea0
void test_0x2431ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431ea0";
}
// XP2 test 0x24900c0
void test_0x24900c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24900c0";
}
// XP2 test 0x234d620
void test_0x234d620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d620";
}
// XP2 test 0x234d630
void test_0x234d630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAddChopYield
// XP2 test 0x2437c00
void test_0x2437c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437c00";
}
// XP2 test 0x25f9ed0
void test_0x25f9ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f9ed0";
}
// XP2 test 0x23d2440
void test_0x23d2440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2440";
}
// XP2 test 0x23d2450
void test_0x23d2450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanChop
// XP2 test 0x2437c60
void test_0x2437c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437c60";
}
// XP2 test 0x25faed0
void test_0x25faed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25faed0";
}
// XP2 test 0x23d2720
void test_0x23d2720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2720";
}
// XP2 test 0x23d2730
void test_0x23d2730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidImprovement
// XP2 test 0x2432630
void test_0x2432630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432630";
}
// XP2 test 0x2432660
void test_0x2432660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432660";
}
// XP2 test 0x24a37e0
void test_0x24a37e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a37e0";
}
// XP2 test 0x2352150
void test_0x2352150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352150";
}
// XP2 test 0x2352160
void test_0x2352160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352160";
}
#endif // XP2 scaffold
