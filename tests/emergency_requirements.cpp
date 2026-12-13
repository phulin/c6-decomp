#include "c6/emergency_requirements.hpp"

#include "c6/dismissal_commands.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/found_city.hpp"
#include "c6/healing.hpp"
#include "c6/relations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::requirements;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    c6::congress::Manager session;
    c6::diplomacy::Manager diplomacy;
    c6::emergency::Events events;
    c6::emergency::Manager manager{session, diplomacy};
    c6::combat::ProposedCombat combat;
    Parameters p{std::make_shared<Definition>(), std::make_shared<ModifierObject>(1),
                 std::make_shared<ModifierObject>(0)};
    EmergencyQueries q{manager, events,
        [](const Object& o) -> std::optional<c6::congress::EmergencyStore::Key> {
            if (!o) return {};
            return c6::congress::EmergencyStore::Key{4, 7, 5};
        },
        [](const Object& o) -> std::optional<int> {
            if (!o) return {};
            return o->instance_id;
        },
        [this](const Object& o) { return o ? &combat : nullptr; }};
    c6::congress::Emergency& e = manager.add(4, 7);
    Fixture() {
        e.start = 5;
        e.end = 19;
        e.members = {0, 1, 2, 3};
        e.scores[0] = 4;
        e.scores[1] = 3;
        e.scores[2] = 2;
        e.scores[3] = 1;
    }
};

void constants() {
    Fixture f;
    f.e.complete = f.e.expired = true;
    PlayerGotFirstPlaceInEmergency best(f.q);
    PlayerGotHighTierScoreInEmergency high(f.q);
    PlayerGotLowTierScoreInEmergency low(f.q);
    check(best.Initialize(f.p) && best.IsMet() && high.Initialize(f.p) && high.IsMet() &&
          low.Initialize(f.p) && !low.IsMet(), "explicit historical start and overlapping ranks");
    f.p.subject = std::make_shared<ModifierObject>(2);
    check(low.OnInitialize(f.p) && low.IsMet() && high.OnInitialize(f.p) && !high.IsMet() &&
          best.OnInitialize(f.p) && !best.IsMet(), "low bracket");
    f.e.scores[2] = 0;
    check(low.IsMet(), "constant leaves retain their result");
    PlayerIsEmergencyMemberWithScore member(f.q);
    check(member.Initialize(f.p) && !member.IsMet(), "zero score");
    f.p.subject = std::make_shared<ModifierObject>(4);
    f.e.scores[4] = -1;
    check(member.OnInitialize(f.p) && member.IsMet(), "player leaf includes target and negative score");
    c6::combat::MeleeUnit a;
    a.owner = 4;
    f.combat = {&a, 0, nullptr, 2};
    CombatAttackerIsEmergencyMember attack(f.q);
    CombatDefenderIsEmergencyMember defend(f.q);
    CombatAttackerIsEmergencyMemberWithScore scored_attack(f.q);
    CombatDefenderIsEmergencyMemberWithScore scored_defend(f.q);
    check(attack.Initialize(f.p) && !attack.IsMet() && defend.Initialize(f.p) && defend.IsMet() &&
          scored_attack.Initialize(f.p) && !scored_attack.IsMet() && scored_defend.Initialize(f.p) &&
          !scored_defend.IsMet(), "unit wins over district, combat excludes target");
    f.combat.attacker = nullptr;
    f.e.scores[2] = -1;
    check(attack.OnInitialize(f.p) && attack.IsMet() && scored_attack.OnInitialize(f.p) &&
          scored_attack.IsMet() && scored_defend.OnInitialize(f.p) && scored_defend.IsMet(), "district owners");
    f.combat.defending_district_owner.reset();
    check(defend.OnInitialize(f.p) && !defend.IsMet(), "missing defender");
    f.p.context.reset();
    check(attack.OnInitialize(f.p) && !attack.IsMet() && member.OnInitialize(f.p) &&
          !member.IsMet(), "no emergency interface");
}

void joint() {
    Fixture f;
    {
        PlayerInJointEmergency both(f.q), hostile(f.q, true);
        check(both.Initialize(f.p) && hostile.Initialize(f.p) && both.Test() == NotMet,
              "no event during initialization");
        check(both.OnInitialize(f.p), "reinitialize subscriptions");
        f.manager.definitions[7].hostile = false;
        both.OnEmergencyStartOrEnd(4, 7, 99);
        hostile.OnEmergencySignal(4, 7, 99);
        check(both.IsMet() && !hostile.IsMet() && both.Test() == NotMet, "start ignored, event consumed");
        f.manager.definitions[7].hostile.reset();
        f.events.ended.Emit(4, 7, 5);
        check(hostile.IsMet(), "absent extension succeeds");
        f.events.started.Emit(0, 8, 5);
        check(hostile.IsMet(), "target event skipped");
        f.manager.definitions.erase(7);
        f.events.started.Emit(4, 7, 5);
        check(!hostile.IsMet() && both.IsMet(), "missing definition blocks hostile only");
        f.e.members = {0};
        f.events.ended.Emit(4, 7, 5);
        check(!both.IsMet(), "missing other member");

        f.manager.events = &f.events;
        f.manager.definitions[7].hostile = true;
        f.e.members = {0, 1};
        f.manager.ApplyEmergency(&f.e);
        check(both.IsMet() && hostile.IsMet(), "manager start dispatch");
        f.e.members.pop_back();
        f.manager.RemoveEmergency(&f.e, true, 20);
        check(f.e.complete && !both.IsMet() && !hostile.IsMet(), "manager completion dispatch");
    }
    check(f.events.started.Empty() && f.events.ended.Empty(), "joint unsubscription");
}

void turn() {
    Fixture f;
    c6::diplomacy::DiplomaticRelations game(6);
    c6::diplomacy::PlayerDiplomacy diplomacy;
    f.manager.relations[0] = &diplomacy;
    c6::influence::EnvoyOrders orders(game);
    c6::influence::PlayerInfluence influence;
    c6::dismissal_commands::Player levy;
    orders.players.emplace(5, c6::influence::EnvoyPlayer{influence, levy, c6::influence::Kind::minor});
    f.q.envoys = &orders;
    c6::religion::PlayerReligion religion{4};
    c6::found_city::Record city{{4, 2}, religion};
    city.identity.original_owner = 5;
    f.manager.minors.insert(5);
    f.manager.city_at = [&](unsigned plot) { return plot == 3 ? &city : nullptr; };
    f.e.data_type = 0;
    f.e.data = {2, 3};
    diplomacy.at_war[4] = true;
    {
        PlayerAtWarWithEmergencyPlayer war(f.q);
        PlayerHasEnvoyWithEmergencyPlayer envoy(f.q);
        check(war.Initialize(f.p) && envoy.Initialize(f.p) && war.Test() == NotMet &&
              envoy.Test() == NotMet, "target excluded, no historical tokens");
        check(war.OnInitialize(f.p) && envoy.OnInitialize(f.p), "replace turn subscriptions");
        diplomacy.at_war[3] = true;
        orders.players.at(5).maximum[0] = 2;
        war.OnPlayerTurnStart(1);
        envoy.OnPlayerTurnStart(1);
        check(!war.IsMet() && !envoy.IsMet(), "unrelated turn ignored");
        war.OnTurnSignal(0);
        envoy.OnTurnSignal(0);
        check(war.IsMet() && envoy.IsMet(), "member war and maximum envoys with original owner");
        diplomacy.at_war[3] = false;
        f.e.data_type = 1;
        f.events.player_turn.Emit(0);
        check(!war.IsMet() && !envoy.IsMet(), "bound turn rechecks both");
    }
    check(f.events.player_turn.Empty(), "turn unsubscription");
}
} // namespace

int main() {
    try {
        constants();
        joint();
        turn();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMember
// XP2 test 0x2436fb0
void test_0x2436fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436fb0";
}
// XP2 test 0x25aee10
void test_0x25aee10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25aee10";
}
// XP2 test 0x23b4580
void test_0x23b4580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore
// XP2 test 0x2438d20
void test_0x2438d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438d20";
}
// XP2 test 0x262d4d0
void test_0x262d4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x262d4d0";
}
// XP2 test 0x23f2330
void test_0x23f2330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMember
// XP2 test 0x2436ff0
void test_0x2436ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436ff0";
}
// XP2 test 0x25afdd0
void test_0x25afdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25afdd0";
}
// XP2 test 0x23b4740
void test_0x23b4740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore
// XP2 test 0x2438d40
void test_0x2438d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438d40";
}
// XP2 test 0x262dcb0
void test_0x262dcb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x262dcb0";
}
// XP2 test 0x23f2430
void test_0x23f2430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer
// XP2 test 0x25ba350
void test_0x25ba350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ba350";
}
// XP2 test 0x23b78c0
void test_0x23b78c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b78c0";
}
// XP2 test 0x23b7920
void test_0x23b7920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7920";
}
// XP2 test 0x23b7940
void test_0x23b7940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7940";
}
// XP2 test 0x23b7950
void test_0x23b7950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotFirstPlaceInEmergency
// XP2 test 0x2438d60
void test_0x2438d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438d60";
}
// XP2 test 0x262fcc0
void test_0x262fcc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x262fcc0";
}
// XP2 test 0x23f2e50
void test_0x23f2e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2e50";
}
// XP2 test 0x23f2e60
void test_0x23f2e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotHighTierScoreInEmergency
// XP2 test 0x2438d80
void test_0x2438d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438d80";
}
// XP2 test 0x26304a0
void test_0x26304a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26304a0";
}
// XP2 test 0x23f2f10
void test_0x23f2f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2f10";
}
// XP2 test 0x23f2f20
void test_0x23f2f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotLowTierScoreInEmergency
// XP2 test 0x2438da0
void test_0x2438da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438da0";
}
// XP2 test 0x2630c80
void test_0x2630c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2630c80";
}
// XP2 test 0x23f2fd0
void test_0x23f2fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2fd0";
}
// XP2 test 0x23f2fe0
void test_0x23f2fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer
// XP2 test 0x25c41d0
void test_0x25c41d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c41d0";
}
// XP2 test 0x23bcfc0
void test_0x23bcfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcfc0";
}
// XP2 test 0x23bd020
void test_0x23bd020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd020";
}
// XP2 test 0x23bd040
void test_0x23bd040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd040";
}
// XP2 test 0x23bd050
void test_0x23bd050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerInJointEmergency
// XP2 test 0x26324a0
void test_0x26324a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26324a0";
}
// XP2 test 0x23f38a0
void test_0x23f38a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f38a0";
}
// XP2 test 0x23f3920
void test_0x23f3920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3920";
}
// XP2 test 0x23f3710
void test_0x23f3710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3710";
}
// XP2 test 0x23f3720
void test_0x23f3720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyMemberWithScore
// XP2 test 0x2438dc0
void test_0x2438dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438dc0";
}
// XP2 test 0x2632cc0
void test_0x2632cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2632cc0";
}
// XP2 test 0x23f3b40
void test_0x23f3b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3b40";
}
// XP2 test 0x23f3b50
void test_0x23f3b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3b50";
}
#endif // XP2 scaffold
