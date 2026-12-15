#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Combat/Results.hpp"

#include "GameCore/City/Districts.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Repository.hpp"

#include <string_view>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::RangedOperations;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void identity() {
    GameCore::Combat::Member m;
    const GameCore::Player::ComponentID empty{};
    check(!m.IsValid() && !m.IsUnit() && !m.IsDistrict() && m.GetPlayer() == -1 &&
          m.GetID() == empty && m.GetUnitID() == empty && m.GetDistrictID() == empty &&
          m.GetLocation() == PlotCoord::Default() && m.GetCombatSubType() == UINT32_MAX &&
          m.GetEra() == -1, "new member has an empty component and invalid coordinates");
    ComponentID id{PlayerTypes(-2), 0xabcdefff, ComponentID::UNIT};
    PlotCoord location{70000, -5};
    m.SetLocation(location);
    m.SetID(id);
    m.SetCombatSubType(0xff123456);
    id.SetType(GameCore::Player::ComponentID::DISTRICT);
    location.x = 0;
    check(m.GetPlayer() == -2 && m.IsValid() && m.IsUnit() && !m.IsDistrict() &&
          m.GetUnitID() == ComponentID{PlayerTypes(-2), 0xabcdefff, ComponentID::UNIT} && m.GetDistrictID() == empty &&
          m.GetLocation() == PlotCoord{70000, -5} && m.GetCombatSubType() == 0xff123456,
          "signed owner, full instance ID, copied position and subtype");
    m.SetID(id);
    check(m.IsDistrict() && m.GetDistrictID() == id && !m.IsUnit() && m.GetUnitID() == empty,
          "district ID is distinct from a unit ID");
    m.SetID({PlayerTypes(2), 7, ComponentID::UNDEFINED});
    check(m.IsValid() && !m.IsUnit() && !m.IsDistrict(), "component validity ignores kind");
    m.SetID({PlayerTypes(2), UINT32_MAX, ComponentID::UNIT});
    check(!m.IsUnit() && !m.IsValid() && m.GetUnitID() == empty && m.GetPlayer() == 2,
          "invalid id preserves owner");
    m.SetID({PlayerTypes(-1), 0, ComponentID::DISTRICT});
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
    GameCore::Combat::Member m;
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
    GameCore::Combat::Results r;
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

void member_names() {
    Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Test::ConstructionFixture f;
    DistrictConstruction::World sites{f.world, {}};
    auto& units = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    auto unit = std::make_unique<GameCore::Definition::Unit>();
    unit->m_UnitType = "UNIT_TEST";
    units.push_back(std::move(unit));
    auto& districts = const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    auto district = std::make_unique<GameCore::Definition::District>();
    district->m_DistrictType = "DISTRICT_TEST";
    districts.push_back(std::move(district));
    GameCore::Player::Districts player{};
    sites.players[0] = &player;
    PlotYield::DistrictState state{0};
    DistrictWork work{state, 0};
    player.AddAt(0x10005, work);
    f.grants.State(0).units.try_emplace(0x10004, 0, 0, 0x10004);
    GameCore::Combat::Results r;
    const auto name = [&](Slot slot) { return std::string_view(r.GetMemberTypeName(slot, sites)); };
    check(name(Slot(77)) == "Unknown" && name(Slot::attacker) == "Unknown", "empty combat slots");
    r.attack.SetID({PlayerTypes(0), 4, ComponentID::UNIT});
    r.defense.SetID({PlayerTypes(0), 5, ComponentID::DISTRICT});
    check(name(Slot::attacker) == "UNIT_TEST" && name(Slot::defender) == "DISTRICT_TEST",
          "member names resolve player slots before catalog lookup");
    r.attack.SetID({PlayerTypes(0), 8, ComponentID::UNIT});
    check(name(Slot::attacker) == "Unknown", "missing member slot");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void outcome() {
    using namespace std::string_view_literals;
    GameCore::Combat::Results r;
    check(r.GetLocation() == PlotCoord::Default() && r.GetAltSourceLocation() == PlotCoord::Default() &&
          r.GetType() == Type::none && r.GetDefenseType() == UINT32_MAX && r.GetDefenderRetaliates() &&
          !r.GetAttackerAdvances() && !r.GetLocationIsPillaged() && !r.captured &&
          !r.GetAttackIsRanged() && !r.GetAttackIsBombard(), "initial outcome");
    PlotCoord location{44, 77};
    r.SetLocation(&location);
    r.SetLocation(nullptr);
    location.y = -7;
    r.SetAltSourceLocation(&location);
    r.SetAltSourceLocation(nullptr);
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
    check(r.GetCombatName() == "Unknown"sv && r.GetDefenseName() == "Unknown"sv &&
          r.GetCombatVsName() == "COMBAT_VS_UNKNOWN"sv &&
          GameCore::Combat::Results::GetCombatName(Type::air) == "COMBAT_AIR"sv &&
          GameCore::Combat::Results::GetDefenseName(0x6da56a3d) == "DISTRICT_DEFENSE_OUTER"sv &&
          GameCore::Combat::Results::GetCombatVsName(0xc2f3d823) == "COMBAT_UNIT_VS_DISTRICT"sv &&
          GameCore::Combat::Results::GetCombatVsName(0) == "Unknown"sv, "result keys distinguish unknown versus and missing hash");
    r.SetDefenderRetaliates(true);
    r.attack.SetID({PlayerTypes(2), 7, ComponentID::UNIT});
    r.attack.SetCombatStrength(-12);
    r.attack.SetFlag(1, true);
    r.attack.Clear();
    check(!r.attack.IsValid() && r.attack.GetID().GetType() == 1 && !r.attack.GetCombatStrength() &&
          !r.attack.GetFlag(1), "member reset retains component kind");
    r.defense.SetExperience(20);
    r.anti_air.hit.SetDamageTo(17);
    r.interceptor.hit.SetEra(3);
    r.damage_members[0].SetDamageTo(99);
    r.SetDamageMemberCount(1);
    r.Clear();
    check(r.GetCombatName() == "NO_COMBAT"sv && r.GetDefenseName() == "NO_DEFENSE"sv &&
          !r.retaliates && !r.advances && !r.captured && !r.location_pillaged &&
          !r.location.IsValid() && !r.alt_source.IsValid() && !r.defense.GetExperience() &&
          !r.anti_air.hit.GetDamageTo() && r.interceptor.hit.GetEra() == -1 && !r.damage_member_count &&
          r.damage_members[0].GetDamageTo() == 99, "clear disables retaliation and preserves inactive damage slots");
}
} // namespace

int main() {
    try {
        ::identity();
        statistics();
        slots();
        outcome();
        member_names();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2168350 Member::~Member
// XP2 test 0x26acd50 Member::AddPreviewText
// XP2 test 0x26acdf0 Member::FindPreviewText
// XP2 test 0x28e27e0 Member::Write
// XP2 test 0x28e2cd0 Member::Read
// XP2 test 0x28e3d10 Member::SetID
// XP2 test 0x28e3d20 Member::SetLocation
// XP2 test 0x28e3da0 Member::operator=
// XP2 test 0x21683e0 PreviewText::~PreviewText
// XP2 test 0x26aceb0 PreviewText::PreviewText
// XP2 test 0x26ad350 PreviewText::PreviewText
// XP2 test 0x28e40a0 PreviewText::operator=

// XP2 test 0x21678e0 Results::~Results
// XP2 test 0x26acd10 Results::AddPreviewText
// XP2 test 0x28e0480 Results::SetWMDType
// XP2 test 0x28e0510 Results::GetWMDType
// XP2 test 0x28e07e0 Results::SetVisualizeCombat
// XP2 test 0x28e07f0 Results::SetAttackerAdvancedVisualization
// XP2 test 0x28e09c0 Results::GetAttackerAdvancedVisualization
// XP2 test 0x28e0a30 Results::GetWMDStatus
// XP2 test 0x28e3000 Results::operator=
// XP2 test 0x28e3350 Results::Write
// XP2 test 0x28e3660 Results::Read
// XP2 test 0x28e3e20 Results::SetWMDStrikeRange
// XP2 test 0x28e3e30 Results::SetWMDStatus
