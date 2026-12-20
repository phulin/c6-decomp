#include "Data/TypedVariant.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Combat/Results.hpp"

#include "GameCore/City/Districts.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Repository.hpp"

#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ProposedCombat.hpp"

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

void weapons() {
    using GameCore::WMDTypes;
    using GameCore::Context::Globals;
    struct RulesProbe : Combat::StrengthRules {
        using Instance::CanWMDStrikePlayer;
    } rules;
    check(rules.IsKindOf(0) && !rules.IsFinalKindOf(0) && rules.IsFinalKindOf(rules.GetID()) &&
          !rules.IsKindOf(1) && !rules.state, "combat rule identity and construction");
    GameCore::Combat::Results result;
    check(result.GetWMDType() == WMDTypes(-1) &&
          result.GetWMDStatus() == GameCore::WMDStatus(WMDStatus::none), "default WMD fields");
    result.SetWMDType(WMDTypes(-2));
    result.SetWMDStrikeRange(-8);
    result.SetWMDStatus(GameCore::WMDStatus(42));
    check(result.GetWMDStatus() == GameCore::WMDStatus(42) && result.GetWMDType() == WMDTypes(-2) &&
          result.wmd_strike_range == -8, "independent WMD words");
    check(!rules.CanDeployWMD(nullptr, 0, &result) &&
          result.GetWMDStatus() == GameCore::WMDStatus(WMDStatus::no_attacker) &&
          !rules.CanDeployWMD(nullptr, 0, nullptr), "missing attacker");
    GameCore::Game::GlobalParameters parameters;
    Globals::ms_pkParameters = &parameters;
    PlotYield::DistrictState state{0};
    DistrictWork work{state, 0};
    GameCore::District::Instance site{work, nullptr};
    check(!rules.CanDeployWMD(&site, 51, &result) &&
          result.GetWMDStatus() == GameCore::WMDStatus(WMDStatus::intercepted) &&
          rules.CanDeployWMD(&site, 50, &result) &&
          result.GetWMDStatus() == GameCore::WMDStatus(WMDStatus::deployed) &&
          rules.CanDeployWMD(&site, 0, nullptr), "district deployment health boundary");
    Globals::ms_pkParameters = nullptr;

    Test::ConstructionFixture f;
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Map::Instance map{f.map, f.world};
    f.game.map_instance = &map;
    auto& rows = const_cast<GameCore::Definition::WMDCollection&>(GameCore::Definitions::GetWMDDefinitions());
    auto row = std::make_unique<GameCore::Definition::WMD>();
    row->SetWeaponType("WMD_TEST");
    row->SetBlastRadius(2);
    rows.push_back(std::move(row));
    const auto center = map.View(f.p->index);
    const PlayerTypes a{0}, b{1}, invalid{-1};
    const WMDTypes weapon{0};
    check(!rules.CanWMDStrikePlayer(a, invalid) && !rules.CanWMDStrikePlayer(invalid, b) &&
          !rules.CanWMDStrikePlot(a, weapon, nullptr) && !rules.CanWMDStrikePlot(invalid, weapon, &center),
          "invalid players and missing target");
    GameCore::Diplomacy::Manager sessions;
    GameCore::Player::Diplomacy diplomacy[2];
    GameCore::Game::DiplomaticRelations relations{2};
    const int alive[]{0, 1};
    Deals::Treaties treaties{relations, {}, {}, alive};
    auto& game = context.deal_context;
    game.treaties = &treaties;
    game.turn = 20;
    TreasuryInputs inputs;
    GameCore::Player::Resources stock{Economic{100}, {}};
    for (int id : alive) {
        f.game.AllocateInstance(id);
        diplomacy[id].player = id;
        diplomacy[id].manager = &sessions;
        relations.players[id] = &diplomacy[id];
        game.players.emplace(id, Deals::Player{f.grants.State(id).treasury, inputs, stock});
    }
    Diplomacy::WarContext wars{game};
    wars.Bind(sessions);
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState stateBindings{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &stateBindings;
    wars.rules[0x1b4d9d8f].index = 0;
    check(rules.CanWMDStrikePlayer(a, b), "legal war declaration");
    diplomacy[0].EditBans() = {1};
    check(!rules.CanWMDStrikePlayer(a, b), "attacker action ban");
    diplomacy[0].EditBans().clear();
    diplomacy[1].EditBans() = {1};
    f.plot.owner = 1;
    check(!rules.CanWMDStrikePlot(a, weapon, &center), "center owner veto");
    f.plot.owner = 0;
    f.other(0).owner = 1;
    check(rules.CanWMDStrikePlot(a, weapon, &center), "radius two excludes inner ring");
    auto& outer = f.yields.plots.at(f.map.GetPlot(8, 6)->index);
    outer.owner = 1;
    check(!rules.CanWMDStrikePlot(a, weapon, &center) && rules.CanWMDStrikePlot(a, WMDTypes(1), &center),
          "outer owner veto and absent definition");
    outer.owner = -1;
    f.grants.layer_zero_counts[f.p->index] = 1;
    f.grants.occupants.AddUnit({b, 7, ComponentID::UNIT}, f.p->location, 0, f.map);
    check(rules.CanWMDStrikePlot(a, weapon, &center), "stale unit ignored");
    f.grants.State(1).units.try_emplace(7, 1, 0, 7);
    check(!rules.CanWMDStrikePlot(a, weapon, &center), "foreign unit veto");
    treaties.SetAtWar(game, 0, 1, int(Diplomacy::War::surprise));
    check(rules.CanWMDStrikePlot(a, weapon, &center), "existing war precedes declaration bans");
    f.game.player_lifecycle.diplomacy = nullptr;
    Globals::ms_pkCurrentContext = nullptr;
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

void archive() {
    using GameCore::Combat::Member;
    using Data::VariantValueType;
    GameCore::Combat::Results r;
    auto& m = r.attack;
    m.SetID(ComponentID{PlayerTypes(3), 0x12345678, ComponentID::UNIT});
    m.SetLocation(PlotCoord{70000, -5});
    m.SetDamageTo(65535);
    m.SetDamageFrom(2);
    m.SetFinalDamageTo(3);
    m.SetDefenseDamageTo(4);
    m.SetFinalDefenseDamageTo(5);
    m.SetCombatStrength(6);
    m.SetStrengthModifier(-7);
    m.SetMaxHitPoints(8);
    m.SetMaxDefenseHitPoints(9);
    m.SetExperience(10);
    m.SetCombatSubType(0xffffffff);
    m.SetEra(12);
    m.SetFlag(0, true);
    m.AddPreviewText(Member::MODIFIER, {});
    check(!m.FindPreviewText(Member::MODIFIER), "empty preview rejected");
    m.AddPreviewText(Member::MODIFIER, Localization::Lookup("first"));
    m.AddPreviewText(Member::TERRAIN, Localization::Lookup("hill"));
    r.AddPreviewText(GameCore::Combat::CombatMemberTypes(0), Member::MODIFIER, Localization::Lookup("second"));
    check(m.preview_text.size() == 2 && m.FindPreviewText(Member::MODIFIER) == &m.preview_text.front(),
          "group by first occurrence");
    Data::TypedVariantMap member;
    member.SetVariant(0x240b41bc, 1);
    m.Write(member);
    const auto& id = member.at(0x57c6ed30);
    const auto& location = member.at(0x95f2cf6e);
    check(member.size() == 16 && id.GetType() == VariantValueType::dvt_UserType &&
          id.bytes == std::string("\x03\0\x01\0\x78\x56\x34\x12", 8) &&
          location.GetType() == VariantValueType::dvt_Coord2DInt32 &&
          location.bytes == std::string("\x70\x11\x01\0\xfb\xff\xff\xff", 8),
          "member has owned little-endian identity and 32-bit coordinates");
    const std::pair<unsigned, int> stats[]{
        {0x730c22a7, -1}, {0xa544d916, 2}, {0xc6d9cb06, 3}, {0x6d8dcc3e, 4},
        {0x0786c210, 5}, {0xb223c62d, 6}, {0x4292e3cf, -7}, {0xd385cd83, 8},
        {0xb4b611cf, 9}, {0xaf6eeeff, 10}, {0x0e13c019, -1}, {0x32d7cbf4, 12}};
    for (auto [key, value] : stats)
        check(member.at(key).GetType() == VariantValueType::dvt_Int32 && member.at(key).AsInt() == value,
              "signed member report values");
    const auto& strings = member.at(0x3c8e1717);
    check(member.at(0x240b41bc).AsInt() == 1 && strings.GetType() == VariantValueType::dvt_TypedVariantVector &&
          strings.entries->size() == 2 && std::string_view(strings.entries->at(0).AsString()) == "first" &&
          std::string_view(strings.entries->at(1).AsString()) == "second", "append strings and preserve wrong type");

    r.SetLocation(PlotCoord{3, 4});
    r.SetAltSourceLocation(PlotCoord{7, 8});
    r.SetType(Type::ranged);
    r.SetDefenderCaptured(true);
    r.SetVisualizeCombat(true);
    r.SetAttackerAdvancedVisualization(false);
    check(!r.GetAttackerAdvancedVisualization() && r.visualize, "independent visualization flags");
    r.SetAttackerAdvancedVisualization(true);
    r.SetVisualizeCombat(false);
    r.SetDamageMemberCount(2);
    r.SetDefenseType(57);
    r.SetWMDType(GameCore::WMDTypes(3));
    r.SetWMDStrikeRange(7);
    r.SetWMDStatus(GameCore::WMDStatus(WMDStatus::deployed));
    r.defense.SetDamageTo(31);
    r.interceptor.hit.SetDamageTo(32);
    r.anti_air.hit.SetDamageTo(33);
    struct Report : Data::TypedVariantMap {
        std::vector<unsigned> keys;
        void SignalKeyValueChanged(Data::VariantKey key, const Data::TypedVariant*) override {
            keys.push_back(key);
        }
    } out;
    r.Write(out);
    check(out.keys == std::vector<unsigned>{
              0x95f2cf6e, 0xfb690aab, 0x82a7e998, 0x3399a202, 0x23adddf8, 0x38e3f060,
              0xef680bed, 0x19cc5583, 0xffa71056, 0xf142173d, 0xa7c79e07, 0x1bf8bff0,
              0x2a10b898, 0x55592f25, 0x9eb82c8b, 0x2eea931f, 0x1d6a8599, 0x19d2b3f6},
          "native result insertion order");
    r.Clear();
    check(out.size() == 18 && out.at(0x95f2cf6e).bytes == std::string("\3\0\0\0\4\0\0\0", 8) &&
          out.at(0xfb690aab).bytes == std::string("\7\0\0\0\10\0\0\0", 8) &&
          out.at(0x82a7e998).AsInt() == int(Type::ranged) && out.at(0x38e3f060) &&
          !out.at(0x19cc5583) && out.at(0xffa71056) && out.at(0x19d2b3f6).AsInt() == 0 &&
          out.at(0xf142173d).AsInt() == 57 && out.at(0xa7c79e07).AsInt() == 3 &&
          out.at(0x1bf8bff0).AsInt() == 7 && out.at(0x2a10b898).AsInt() == int(WMDStatus::deployed),
          "result report snapshots both coordinates and booleans and forces zero damage count");
    for (auto [key, damage] : std::array<std::pair<unsigned,int>,4>{{
             {0x55592f25, -1}, {0x9eb82c8b, 31}, {0x2eea931f, 32}, {0x1d6a8599, 33}}}) {
        const auto* slot = out.at(key).AsMap();
        check(slot && slot->at(0x730c22a7).AsInt() == damage, "independent nested member snapshots");
    }
}

void lifetimes() {
    GameCore::Combat::Member member;
    const ComponentID unit_id{PlayerTypes(1), 42, ComponentID::UNIT};
    const PlotCoord loc{12, -3};
    member.SetID(&unit_id);
    member.SetID(static_cast<const ComponentID*>(nullptr));
    member.SetLocation(&loc);
    member.SetLocation(static_cast<const PlotCoord*>(nullptr));
    check(member.GetID() == unit_id && member.GetLocation() == loc,
          "pointer SetID and SetLocation copy non-null inputs and ignore null");

    GameCore::Combat::Member::PreviewText preview(GameCore::Combat::Member::TERRAIN);
    preview.aTextStrings.push_back(Localization::Lookup("LOC_TEST_TERRAIN"));
    GameCore::Combat::Member::PreviewText preview_copy(preview);
    check(preview_copy.eType == GameCore::Combat::Member::TERRAIN &&
          preview_copy.aTextStrings.size() == 1,
          "PreviewText copy constructor duplicates type and strings");
    GameCore::Combat::Member::PreviewText preview_assigned(GameCore::Combat::Member::MODIFIER);
    preview_assigned = preview_copy;
    check(preview_assigned.eType == GameCore::Combat::Member::TERRAIN &&
          preview_assigned.aTextStrings.size() == 1,
          "PreviewText copy assignment copies type and strings");
    preview_copy.aTextStrings.clear();
    check(preview_assigned.aTextStrings.size() == 1,
          "PreviewText owns independent string vector");

    member.preview_text.push_back(preview_assigned);
    member.SetDamageTo(15);
    GameCore::Combat::Member member_assigned;
    member_assigned = member;
    check(member_assigned.GetID() == unit_id && member_assigned.GetLocation() == loc &&
          member_assigned.GetDamageTo() == 15 && member_assigned.preview_text.size() == 1 &&
          member_assigned.preview_text.front().eType == GameCore::Combat::Member::TERRAIN &&
          member_assigned.preview_text.front().aTextStrings.size() == 1,
          "Member copy assignment copies scalars and preview text list");
    member.preview_text.clear();
    check(member_assigned.preview_text.size() == 1,
          "Member owns independent preview text list");

    GameCore::Combat::Results src;
    src.SetLocation(PlotCoord{3, 4});
    src.SetAltSourceLocation(PlotCoord{1, 2});
    src.SetType(Type::ranged);
    src.SetDefenseType(0x11223344);
    src.SetAttackerAdvances(true);
    src.SetDefenderRetaliates(false);
    src.SetDefenderCaptured(true);
    src.SetLocationIsPillaged(true);
    src.wmd = 0x55667788;
    src.wmd_strike_range = 2;
    src.wmd_status = WMDStatus::deployed;
    src.visualize = true;
    src.attacker_advanced_vis = true;
    src.attack = member_assigned;
    src.damage_members[0].SetDamageTo(25);
    src.damage_members[1].SetDamageTo(35);
    src.damage_members[2].SetDamageTo(99);
    src.SetDamageMemberCount(2);

    GameCore::Combat::Results dst;
    dst.damage_members[2].SetDamageTo(77);
    dst = src;
    check(dst.GetLocation() == PlotCoord{3, 4} && dst.GetAltSourceLocation() == PlotCoord{1, 2} &&
          dst.GetType() == Type::ranged && dst.GetDefenseType() == 0x11223344 &&
          dst.GetAttackerAdvances() && !dst.GetDefenderRetaliates() && dst.captured &&
          dst.GetLocationIsPillaged() && dst.wmd == 0x55667788 && dst.wmd_strike_range == 2 &&
          dst.wmd_status == WMDStatus::deployed && dst.visualize && dst.attacker_advanced_vis &&
          dst.attack.GetID() == unit_id && dst.attack.preview_text.size() == 1 &&
          dst.damage_member_count == 2 && dst.damage_members[0].GetDamageTo() == 25 &&
          dst.damage_members[1].GetDamageTo() == 35 && dst.damage_members[2].GetDamageTo() == 77,
          "Results operator= copies active damage members and preserves inactive slots");

    GameCore::Combat::Results moved(std::move(dst));
    check(moved.attack.GetID() == unit_id && moved.damage_member_count == 2 &&
          moved.damage_members[1].GetDamageTo() == 35,
          "Results move construction transfers state");
}
} // namespace

int main() {
    try {
        ::identity();
        statistics();
        slots();
        outcome();
        weapons();
        member_names();
        archive();
        lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x28e2cd0 Member::Read

// XP2 test 0x28e3660 Results::Read
