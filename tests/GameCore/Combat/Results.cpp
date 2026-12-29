#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include <cassert>
#include <cstring>

using namespace GameCore;
using namespace GameCore::Combat;

int main() {
    Results results;
    assert(results.GetDefenderRetaliates());
    assert(!results.GetLocation().IsValid());
    assert(!results.EditCombatMember(MEMBER_COUNT));
    assert(!results.GetCombatMember(MEMBER_COUNT));
    assert(!results.GetLocation(MEMBER_COUNT).IsValid());
    assert(results.GetVersusType() == CombatVersusTypes::COMBAT_VS_UNKNOWN);
    assert(!std::strcmp(results.GetCombatVsName(), "COMBAT_VS_UNKNOWN"));
    assert(!std::strcmp(results.GetDefenseName(), "NO_DEFENSE"));
    results.SetType(CombatTypes::COMBAT_RANGED);
    assert(results.GetAttackIsRanged() && !results.GetAttackIsBombard());
    results.SetType(CombatTypes::COMBAT_BOMBARD);
    assert(!results.GetAttackIsRanged() && results.GetAttackIsBombard());
    assert(!std::strcmp(results.GetCombatName(), "COMBAT_BOMBARD"));
    const PlotCoord plot(7, 11);
    results.SetLocation(plot);
    results.SetLocation(nullptr);
    results.SetAltSourceLocation(&plot);
    results.SetAltSourceLocation(nullptr);
    assert(results.GetLocation().x == 7 && results.GetAltSourceLocation().y == 11);

    auto& member = *results.EditCombatMember(MEMBER_DEFENDER);
    assert(!member.IsValid() && !member.FindPreviewText(Member::TERRAIN));
    const Player::ComponentID unit(PlayerTypes{2}, 45, Player::ComponentID::UNIT);
    const Player::ComponentID district(PlayerTypes{5}, 67, Player::ComponentID::DISTRICT);
    member.SetID(&unit);
    member.SetID(nullptr);
    assert(member.IsUnit() && member.GetUnitID() == unit && member.GetDistrictID().IsInvalid());
    member.SetID(district);
    assert(member.IsDistrict() && member.GetDistrictID() == district && member.GetUnitID().IsInvalid());
    assert(member.GetPlayer() == PlayerTypes{5});
    member.SetLocation(&plot);
    member.SetLocation(nullptr);
    assert(results.GetLocation(MEMBER_DEFENDER).y == 11);
    member.SetFlag(Member::FLAG_WOULD_HAVE_DIED, true);
    member.SetFlag(Member::MAX_FLAGS, true);
    assert(member.GetFlag(Member::FLAG_WOULD_HAVE_DIED) && !member.GetFlag(Member::MAX_FLAGS));
    results.SetDamageFrom(MEMBER_DEFENDER, -5);
    assert(results.GetDamageFrom(MEMBER_DEFENDER) == -5);
    results.SetDamageTo(MEMBER_DEFENDER, 65535);
    assert(results.GetDamageTo(MEMBER_DEFENDER) == -1);
    results.SetFinalDamageTo(MEMBER_DEFENDER, 72);
    assert(results.GetFinalDamageTo(MEMBER_DEFENDER) == 72);
    results.SetDefenseDamageTo(MEMBER_DEFENDER, 30);
    assert(results.GetDefenseDamageTo(MEMBER_DEFENDER) == 30);
    results.SetFinalDefenseDamageTo(MEMBER_DEFENDER, 45);
    assert(member.GetFinalDefenseDamageTo() == 45);
    results.SetExperience(MEMBER_DEFENDER, 9);
    assert(results.GetExperience(MEMBER_DEFENDER) == 9);
    results.SetCombatStrength(MEMBER_DEFENDER, 31);
    assert(results.GetCombatStrength(MEMBER_DEFENDER) == 31);
    results.SetStrengthModifier(MEMBER_DEFENDER, -6);
    assert(results.GetStrengthModifier(MEMBER_DEFENDER) == -6);
    results.SetMaxHitPoints(MEMBER_DEFENDER, 100);
    assert(member.GetMaxHitPoints() == 100);
    results.SetMaxDefenseHitPoints(MEMBER_DEFENDER, 150);
    assert(member.GetMaxDefenseHitPoints() == 150);
    results.SetEra(MEMBER_DEFENDER, EraTypes::HASH_ERA_ANCIENT);
    assert(member.GetEra() == EraTypes::HASH_ERA_ANCIENT);
    assert(results.GetDamageTo(MEMBER_ATTACKER) == 0);
    results.Clear();
    assert(!results.GetDefenderRetaliates() && !member.IsValid());
    assert(!member.GetFlag(Member::FLAG_WOULD_HAVE_DIED));
    assert(!member.GetLocation().IsValid() && !results.GetLocation().IsValid());
    assert(member.GetCombatStrength() == 0 && member.GetStrengthModifier() == 0);
    assert(member.GetExperience() == 0 && member.GetEra() == EraTypes::NO_ERA);
}
