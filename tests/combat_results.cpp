#include "c6/combat_results.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::ranged_operations;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void identity() {
    Member m;
    constexpr NotificationTarget empty{-1, 0, UINT32_MAX};
    check(!m.IsValid() && !m.IsUnit() && !m.IsDistrict() && m.GetPlayer() == -1 &&
          m.GetID() == empty && m.GetUnitID() == empty && m.GetDistrictID() == empty &&
          m.GetLocation() == PlotCoord::Default() && m.GetCombatSubType() == UINT32_MAX &&
          m.GetEra() == -1, "new member has an empty component and invalid coordinates");
    NotificationTarget id{-2, 1, 0xabcdefff};
    PlotCoord location{70000, -5};
    m.SetLocation(location);
    m.SetID(id);
    m.SetCombatSubType(0xff123456);
    id.type = 3;
    location.x = 0;
    check(m.GetPlayer() == -2 && m.IsValid() && m.IsUnit() && !m.IsDistrict() &&
          m.GetUnitID() == NotificationTarget{-2, 1, 0xabcdefff} && m.GetDistrictID() == empty &&
          m.GetLocation() == PlotCoord{70000, -5} && m.GetCombatSubType() == 0xff123456,
          "signed owner, full instance ID, copied position and subtype");
    m.SetID(id);
    check(m.IsDistrict() && m.GetDistrictID() == id && !m.IsUnit() && m.GetUnitID() == empty,
          "district ID is distinct from a unit ID");
    m.SetID({2, 0, 7});
    check(m.IsValid() && !m.IsUnit() && !m.IsDistrict(), "component validity ignores kind");
    m.SetID({2, 1, UINT32_MAX});
    check(!m.IsUnit() && !m.IsValid() && m.GetUnitID() == empty && m.GetPlayer() == 2,
          "invalid id preserves owner");
    m.SetID({-1, 3, 0});
    check(!m.IsDistrict() && !m.IsValid() && m.GetDistrictID() == empty, "invalid owner");

    check(!m.GetFlag(0) && !m.GetFlag(15), "flags start clear");
    m.SetFlag(0, true);
    m.SetFlag(15, true);
    m.SetFlag(16, true);
    m.SetFlag(UINT32_MAX, true);
    m.SetFlag(32, false);
    check(m.GetFlag(0) && m.GetFlag(15) && !m.GetFlag(16) && !m.GetFlag(UINT32_MAX),
          "valid endpoint bits and ignored out-of-range indices");
    m.SetFlag(0, false);
    check(!m.GetFlag(0) && m.GetFlag(15), "clear a single flag");
}

void statistics() {
    Member m;
    check(!m.GetDamageFrom() && !m.GetDamageTo() && !m.GetFinalDamageTo() &&
          !m.GetDefenseDamageTo() && !m.GetFinalDefenseDamageTo() &&
          !m.GetMaxHitPoints() && !m.GetMaxDefenseHitPoints() && !m.GetExperience(),
          "new member has zero accounting fields");
    m.SetDamageFrom(0x18000);
    m.SetDamageTo(0x1ffff);
    m.SetFinalDamageTo(-65534);
    m.SetDefenseDamageTo(-32769);
    m.SetFinalDefenseDamageTo(32769);
    m.SetMaxHitPoints(65540);
    m.SetMaxDefenseHitPoints(-65531);
    m.SetExperience(-65539);
    m.SetCombatStrength(0x28000);
    m.SetStrengthModifier(-32774);
    m.SetEra(0x12348000);
    check(m.GetDamageFrom() == -32768 && m.GetDamageTo() == -1 && m.GetFinalDamageTo() == 2 &&
          m.GetDefenseDamageTo() == 32767 && m.GetFinalDefenseDamageTo() == -32767,
          "independent signed damage words");
    check(m.GetMaxHitPoints() == 4 && m.GetMaxDefenseHitPoints() == 5 && m.GetExperience() == -3 &&
          m.GetCombatStrength() == -32768 && m.GetStrengthModifier() == 32762 &&
          m.strength.base_q8 == -32768 * 256 && m.strength.modifier_q8 == 32762 * 256 &&
          m.GetEra() == 0x12348000, "signed statistics, Q8 calculation view and full-width era");
}

void slots() {
    Results r;
    check(!r.GetCombatMember(Slot(4)) && !r.EditCombatMember(Slot(UINT32_MAX)) &&
          r.GetLocation(Slot(4)) == PlotCoord::Default(), "checked lookup and default position");
    const std::array expected{&r.attack, &r.defense, &r.interceptor.hit, &r.anti_air.hit};
    for (Id i = 0; i < 4; ++i) {
        const auto slot = Slot(i);
        auto* m = r.EditCombatMember(slot);
        check(m == expected[i] && r.GetCombatMember(slot) == m && !m->IsValid() &&
              !r.GetUnit(slot) && !r.GetDistrict(slot), "member order and empty bindings");
        m->SetLocation({15, i});
        r.SetDamageTo(slot, 65536 + i);
        r.SetFinalDamageTo(slot, 32768 + i);
        r.SetDamageFrom(slot, -65535 + i);
        r.SetDefenseDamageTo(slot, -65537 - i);
        r.SetFinalDefenseDamageTo(slot, 65543 + i);
        r.SetMaxHitPoints(slot, 65636 + i);
        r.SetMaxDefenseHitPoints(slot, 65736 + i);
        r.SetCombatStrength(slot, 65566 + i);
        r.SetStrengthModifier(slot, -65544 - i);
        r.SetExperience(slot, 65541 + i);
        r.SetEra(slot, 123456 + i);
    }
    for (Id i = 0; i < 4; ++i) {
        const auto slot = Slot(i);
        const auto& m = *expected[i];
        check(r.GetLocation(slot) == PlotCoord{15, i} && r.GetDamageTo(slot) == i &&
              r.GetFinalDamageTo(slot) == -32768 + i && r.GetDamageFrom(slot) == 1 + i &&
              r.GetDefenseDamageTo(slot) == -1 - i && m.GetFinalDefenseDamageTo() == 7 + i &&
              m.GetMaxHitPoints() == 100 + i && m.GetMaxDefenseHitPoints() == 200 + i,
              "primary and outer values stay in their slots");
        check(r.GetCombatStrength(slot) == 30 + i && r.GetStrengthModifier(slot) == -8 - i &&
              r.GetExperience(slot) == 5 + i && m.GetEra() == 123456 + i, "member accounting");
    }
    check(!r.damage_member_count && r.damage_members.size() == 50 &&
          !r.damage_members.back().IsValid(), "separate damage member list");
    r.SetDamageMemberCount(51);
    check(r.damage_member_count == 50, "upper count clamp");
    r.SetDamageMemberCount(-2);
    check(r.damage_member_count == -2, "no lower count clamp");
}

void outcome() {
    Results r;
    check(r.GetLocation() == PlotCoord::Default() && r.GetAltSourceLocation() == PlotCoord::Default() &&
          r.GetType() == Type::none && r.GetDefenseType() == UINT32_MAX && r.GetDefenderRetaliates() &&
          !r.GetAttackerAdvances() && !r.GetLocationIsPillaged() && !r.captured &&
          !r.GetAttackIsRanged() && !r.GetAttackIsBombard(), "initial outcome");
    PlotCoord location{44, 77};
    r.SetLocation(location);
    location.y = -7;
    r.SetAltSourceLocation(location);
    location.x = 0;
    check(r.GetLocation() == PlotCoord{44, 77} && r.GetAltSourceLocation() == PlotCoord{44, -7},
          "independent coordinate copies");
    r.SetType(Type::ranged);
    r.SetDefenseType(0xabcde123);
    check(r.GetType() == Type::ranged && r.GetAttackIsRanged() && !r.GetAttackIsBombard(),
          "ranged type only");
    r.SetType(Type::bombard);
    check(!r.GetAttackIsRanged() && r.GetAttackIsBombard() && r.GetDefenseType() == 0xabcde123,
          "bombard type only");
    r.SetType(Type(0xabcde123));
    check(!r.GetAttackIsRanged() && !r.GetAttackIsBombard() && Hash(r.GetType()) == 0xabcde123,
          "unknown combat type preserved");
    r.SetAttackerAdvances(true);
    r.SetDefenderRetaliates(false);
    r.SetDefenderCaptured(true);
    r.SetLocationIsPillaged(true);
    check(r.GetAttackerAdvances() && !r.GetDefenderRetaliates() && r.captured && r.GetLocationIsPillaged(),
          "independent outcome flags");
}
} // namespace

int main() {
    try {
        identity();
        statistics();
        slots();
        outcome();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Combat::Member
// XP2 test 0x2168350
void test_0x2168350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2168350";
}
// XP2 test 0x28e3da0
void test_0x28e3da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3da0";
}
// XP2 test 0x28e27b0
void test_0x28e27b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e27b0";
}
// XP2 test 0x28e3d10
void test_0x28e3d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3d10";
}
// XP2 test 0x28e3d20
void test_0x28e3d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3d20";
}
// XP2 test 0x26acdf0
void test_0x26acdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26acdf0";
}
// XP2 test 0x26acd50
void test_0x26acd50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26acd50";
}
// XP2 test 0x28e27e0
void test_0x28e27e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e27e0";
}
// XP2 test 0x28e2cd0
void test_0x28e2cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e2cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Combat::Member::PreviewText
// XP2 test 0x21683e0
void test_0x21683e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21683e0";
}
// XP2 test 0x26ad350
void test_0x26ad350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ad350";
}
// XP2 test 0x28e40a0
void test_0x28e40a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e40a0";
}
// XP2 test 0x26aceb0
void test_0x26aceb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26aceb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Combat::Results
// XP2 test 0x21678e0
void test_0x21678e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21678e0";
}
// XP2 test 0x28e3000
void test_0x28e3000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3000";
}
// XP2 test 0x28e3df0
void test_0x28e3df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3df0";
}
// XP2 test 0x28e3e00
void test_0x28e3e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3e00";
}
// XP2 test 0x28e0510
void test_0x28e0510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e0510";
}
// XP2 test 0x28e0480
void test_0x28e0480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e0480";
}
// XP2 test 0x28e3e20
void test_0x28e3e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3e20";
}
// XP2 test 0x28e0a30
void test_0x28e0a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e0a30";
}
// XP2 test 0x28e3e30
void test_0x28e3e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3e30";
}
// XP2 test 0x26acd10
void test_0x26acd10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26acd10";
}
// XP2 test 0x28e07e0
void test_0x28e07e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e07e0";
}
// XP2 test 0x28e09c0
void test_0x28e09c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e09c0";
}
// XP2 test 0x28e07f0
void test_0x28e07f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e07f0";
}
// XP2 test 0x28e3120
void test_0x28e3120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3120";
}
// XP2 test 0x28e3350
void test_0x28e3350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3350";
}
// XP2 test 0x28e3660
void test_0x28e3660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3660";
}
// XP2 test 0x28e39c0
void test_0x28e39c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e39c0";
}
// XP2 test 0x28e3ab0
void test_0x28e3ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3ab0";
}
// XP2 test 0x28e3ac0
void test_0x28e3ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3ac0";
}
// XP2 test 0x28e3ba0
void test_0x28e3ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3ba0";
}
// XP2 test 0x28e3bb0
void test_0x28e3bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3bb0";
}
// XP2 test 0x28e3b50
void test_0x28e3b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3b50";
}
// XP2 test 0x28e3b60
void test_0x28e3b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e3b60";
}
#endif // XP2 scaffold
