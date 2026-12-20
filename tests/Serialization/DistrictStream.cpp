#include "Serialization/DistrictStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/City/Manager.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/PropertyStream.hpp"
#include "Serialization/StringStream.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::DistrictStream;
using init::Hash;
using init::Id;
using Ids = std::vector<Id>;
using MessageStream::Write;
constexpr Hash types[]{0x90001234, 0x80004321};
constexpr Hash yield_keys[]{101, 102, 103, 104, 105, 106};
constexpr Hash classes[]{201, 202}, features[]{301, 302, 303};
constexpr Hash improvements[]{401}, abilities[]{501}, promotions[]{601}, tech_keys[]{701}, civic_keys[]{801};

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class... T>
void put(std::ostream& out, T... values) {
    (Write(out, values), ...);
}

template<class F>
void reject(F operation) {
    try { operation(); }
    catch (const std::invalid_argument&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("expected district stream rejection");
}

struct Fixture : Test::ConstructionFixture {
    std::array<ZoningDefinition, 2> definitions{};
    init::DistrictManager manager;
    DistrictConstruction::World sites{world, definitions};
    GameCore::City::Districts production{manager, yields, {}, yields.cities.front().center};
    DistrictConstruction::Construction build{sites, city};
    DistrictStream stream{manager, sites, {types}, yield_keys, classes, features,
                          improvements, abilities, promotions, tech_keys, civic_keys};

    Fixture() {
        game.InitializePlayerManager();
        auto* player = game.AllocateInstance(0);
        player->game = &game;
        definitions[0] = {.hash = types[0], .cost = 31, .hit_points = 100};
        definitions[1] = {.hash = types[1], .cost = 49};
        manager.definitions = definitions;
        manager.Initialize(*player, {}, std::size(features));
        sites.person_unit_hashes = classes;
        sites.city_defenses = [](const auto&) { return CityDefenses{.urban_defenses = 80}; };
        build.Bind(production);
        check(city.districts.parent == &city && city.districts.world == &cities, "bind attaches the district world");
        yields.plots.at(production.center).owner = 0;
        yields.plots.at(production.center).city_id = 42;
        gameplay.Initialize(551);
    }

    void fill() {
        auto* d = build.Create(p->location, 1, false, false);
        check(d && d->id == 0x10000, "first district");
        d->cost = 78;
        d->SetPillaged(true);
        d->combat->garrison_damage = 17;
        d->combat->outer_damage = 23;
        d->combat->last_turn_damaged = -12;
        d->defenses->attacks_remaining = 4;
        d->combat->besieged = true;
        d->native->ChangeYieldChange(GameCore::YieldTypes(1), 9);
        d->native->ChangeBaseYieldChange(GameCore::YieldTypes(2), 10);
        d->native->ChangeAdjacencyYieldModifier(GameCore::YieldTypes(3), 11);
        d->yields->appeal.push_back({1, 2, 3});
        for (int i = 0; i < 3; ++i)
            d->native->AddYieldAdjacencyBonusMirror(GameCore::YieldTypes(1), GameCore::YieldTypes(2));
        d->native->ChangeExtraRegionalYield(GameCore::YieldTypes(4), -8);
        d->native->ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes(5), 39);
        d->native->ChangeTourismChange(-20);
        d->native->ChangeExtraRegionalRange(3);
        d->native->ChangeExtraRegionalEntertainment(-2);
        d->native->ChangeExtraEntertainment(9);
        d->native->SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(0), GameCore::FixedPoint::FromRaw(257));
        d->native->SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(1), GameCore::FixedPoint::FromRaw(-1));
        d->native->ChangeGreatPersonPointMultiplier(GameCore::FixedPoint(11));
        d->native->ChangeGreatPersonPointAdjuster(GameCore::FixedPoint(-4));
        d->native->ChangeAirSlotsModifier(2);
        d->native->ChangeWithinOneHexEspionageDefenseBonus(3);
        d->marked_for_delete = true;
        sites.placed.at(p->index).work.EditDynamicProperties()[505].Set(-17);
        auto* center = build.Create(city.GetLocation(), 0, false, false);
        check(center && center->id == 0x20001, "city center");
        center->state.complete = true;
        manager.free_buildings = -3;
        manager.non_specialty_envoys = 7;
        manager.costs.clear();
        manager.costs.push_back(55);
        manager.costs.push_back(35);
        manager.free_building_exceptions.clear();
        manager.free_building_exceptions.push_back(1);
        manager.free_building_exceptions.push_back(2);
        manager.district_envoys.clear();
        manager.district_envoys.push_back(3);
        manager.district_envoys.push_back(4);
        manager.no_adjacent_city.clear();
        manager.no_adjacent_city.push_back(5);
        manager.no_adjacent_city.push_back(6);
        manager.required_features.clear();
        manager.required_features.push_back(-2);
        manager.required_features.push_back(1);
        manager.required_features.push_back(0);
        manager.AddDistrictCreateYield(GameCore::YieldTypes(3), GameCore::DistrictTypes(1), 15, true, false,
            GameCore::ImprovementTypes(0));
        auto& unit = manager.StreamValue(manager.m_aCreationUnits).emplace_back();
        unit.m_eDistrict = GameCore::DistrictTypes{1};
        unit.m_eUnitTypeHash = 0xf0123456;
        manager.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
            GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(0));
        manager.SetDistrictUnlockTech(GameCore::DistrictTypes(0), GameCore::TechTypes(0));
        manager.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(0));
    }
};

void entries() {
    Fixture f;
    const auto& s = f.stream;
    std::stringstream wire, expected;
    s.WriteMirror(wire, {GameCore::YieldTypes(4), GameCore::YieldTypes(2), -7});
    GameCore::Player::Districts grants;
    grants.AddDistrictCreateYield(GameCore::YieldTypes(5), GameCore::DistrictTypes(1), -30, true, false,
        GameCore::ImprovementTypes(0));
    grants.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(0));
    grants.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(0));
    grants.SetDistrictUnlockCivic(GameCore::DistrictTypes(0), GameCore::CivicTypes(0));
    GameCore::Player::DistrictCreateUnit source;
    source.m_eDistrict = GameCore::DistrictTypes{0};
    source.m_eUnitTypeHash = 0xeffeeffa;
    s.WriteYield(wire, grants.CreationYields().front());
    s.WriteUnit(wire, source);
    s.WriteAbility(wire, grants.AbilityGrants().front());
    s.WriteTech(wire, grants.UnlockTechs().front());
    s.WriteCivic(wire, grants.UnlockCivics().front());
    put(expected, 15, 105, 103, -7, 1, types[1], 106, -30, true, false, 401,
        1, types[0], 0xeffeeffa, 1, 501, types[1], 601, 1, types[1], 701, 1, types[0], 801);
    check(wire.str() == expected.str(), "record versions, hash order and packed flags");
    GameCore::District::AdjacencyBonusMirror mirror{};
    GameCore::Player::DistrictCreateYield award;
    GameCore::Player::DistrictCreateUnit unit;
    GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass ability;
    GameCore::Player::DistrictUnlockTech tech;
    GameCore::Player::DistrictUnlockCivic civic;
    s.ReadMirror(wire, mirror);
    s.ReadYield(wire, award);
    s.ReadUnit(wire, unit);
    s.ReadAbility(wire, ability);
    s.ReadTech(wire, tech);
    s.ReadCivic(wire, civic);
    check(int(mirror.m_eYieldToMirror) == 4 && int(mirror.m_eYieldToGrant) == 2 && mirror.m_iMirrorCount == -7 &&
          int(award.m_eDistrict) == 1 && int(award.m_eYield) == 5 && award.m_iAmount == -30 &&
          award.m_bYieldBasedOnAppeal && !award.m_bMustReplaceImprovement && int(award.m_eImprovement) == 0 &&
          int(unit.m_eDistrict) == 0 && unit.m_eUnitTypeHash == 0xeffeeffa && int(ability.m_eDistrict) == 1 &&
          int(ability.m_eAbility) == 0 && int(ability.m_ePromotionClass) == 0 &&
          int(tech.m_eDistrict) == 1 && int(tech.m_eTechnology) == 0 &&
          int(civic.m_eDistrict) == 0 && int(civic.m_eCivic) == 0,
          "district grant rows");
    put(wire, 9, 998, 0, 75);
    s.ReadMirror(wire, mirror);
    check(int(mirror.m_eYieldToMirror) == -1 && int(mirror.m_eYieldToGrant) == 0 && mirror.m_iMirrorCount == 75, "unknown and direct indices");
}

void district_archive() {
    using Manager = GameCore::City::Manager;
    using Globals = GameCore::Context::Globals;
    struct ReleaseObserver : ArchiveSync {
        GameCore::Player::Districts* roster{};
        unsigned remaining = 29;
        bool detached = false;
        void Release(FAutoArchive& archive, const FAutoArchive::Variable& field) noexcept override {
            if (!remaining || archive.variables.size() != remaining || &archive.variables.back() != &field ||
                !field.value) remaining = UINT32_MAX;
            else --remaining;
        }
        void Detach(FAutoArchive& value) noexcept override {
            detached = !remaining && value.variables.empty() && roster->GetCount() == 1;
        }
    } release;
    Fixture f;
    struct RestoreContext {
        GameCore::Context::Instance* previous = Globals::GetContext();
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    Test::DefinitionContext context(f.game);
    check(&Globals::EditPlayer(GameCore::PlayerTypes(0)) == f.manager.owner.get(), "live archive player");
    const ComponentID key{PlayerTypes(0), 0x5000a, ComponentID::DISTRICT};
    FAutoArchiveHeader header{key.GetBits(), "District::Instance"};
    f.city.districts.ids = {key.GetID()};
    std::stringstream bytes;
    Serialization::IStream input{bytes, f.defs, yield_keys};
    check(!Manager::DestroyDistrict(header), "absent district slot");
    auto identity = key;
    auto location = f.p->location;
    const auto prefix = [&](std::ostream& out) {
        put(out, identity, std::uint8_t{7});
        MessageStream::WriteString(out, "District::Instance");
        put(out, identity.GetID(), location, 42u);
    };
    const auto emit = [&](int cost) {
        prefix(bytes);
        put(bytes, types[1]);
        for (Id i = 0; i < 3; ++i) put(bytes, 1u, yield_keys[i], i + 8);
        put(bytes, 1u, 15, yield_keys[4], yield_keys[3], 7);
        put(bytes, 1u, 15, yield_keys[2], -1, 17);
        put(bytes, 2u, -513, 257, 11, -4, 20, 3, -2, 9);
        put(bytes, 1u, yield_keys[4], -8, 1u, yield_keys[5], 39);
        put(bytes, 17, 23, -12, 4);
        PlotYield::PropertyMap properties;
        properties[505].Set(-17);
        MessageStream::WriteProperties(bytes, properties, MessageStream::PropertyKeys::empty_names);
        put(bytes, cost, true, 2, -3, true, true);
    };
    emit(78);
    auto* archive = Manager::CreateDistrict(header, input);
    auto* d = f.sites.EditDistrict(key);
    check(archive && d && archive == &d->native->GetAutoArchive() && archive->GetID() == key.GetBits() &&
          archive->owner == d->native && archive->getHeader().m_priority == 7 &&
          f.manager.district_serial == 0 && f.manager.slot_capacity == 16 &&
          f.production.districts == std::vector{d} && f.plot.district == &d->state &&
          f.city.plot_state.districts.at(0) == &d->state && f.yields.cities.front().districts.at(0) == &d->state,
          "archive publishes one stable placement in the requested recycled slot");
    auto& instance = *d->native;
    using Yield = GameCore::YieldTypes;
    check(d->GetType() == 1 && d->GetCityID() == 42 && d->GetCost() == 78 && d->IsComplete() &&
          d->IsPillaged() && d->combat->pillaged && d->combat->besieged && d->combat->last_turn_damaged == -12 &&
          d->defenses->damage == 17 && d->defenses->outer_damage == 23 && d->defenses->attacks_remaining == 4 &&
          instance.GetDynamicProperties().at(505).AsInt() == -17, "archive damage, properties and completion");
    const auto& appeal = d->yields->appeal.at(0);
    check(instance.GetYieldChange(Yield(0)) == 8 && instance.GetBaseYieldChange(Yield(1)) == 9 &&
          instance.GetAdjacencyYieldModifier(Yield(2)) == 10 && instance.AdjacencyMirrors().at(0).m_iMirrorCount == 7 &&
          appeal.yield == 2 && appeal.minimum == -1 && appeal.amount == 17 &&
          instance.PointChanges().at(0).GetRaw() == -513 && instance.PointChanges().at(1).GetRaw() == 257 &&
          d->native->GetGreatPersonPointMultiplier() == 11 && d->native->GetGreatPersonPointAdjuster() == -4 && instance.GetTourismChange() == 20 &&
          instance.GetExtraRegionalRange() == 3 && instance.GetExtraRegionalEntertainment() == -2 &&
          instance.GetExtraEntertainment() == 9 && instance.GetExtraRegionalYield(Yield(4)) == -8 &&
          instance.GetTourismAdjacencyYieldModifier(Yield(5)) == 39 && instance.GetAirSlotsModifier() == 2 &&
          instance.GetWithinOneHexEspionageDefenseBonus() == -3, "archive field order and signed yield data");
    emit(91);
    check(Manager::CreateDistrict(header, input) == archive && d->cost == 91 &&
          f.manager.GetCount() == 1 && f.production.districts.size() == 1, "refresh retains address");
    identity.SetID(identity.GetID() + 0x10000);
    location = f.neighbor(0)->location;
    f.other(0).owner = 0;
    f.other(0).city_id = 42;
    emit(95);
    FAutoArchiveHeader replacement{identity.GetBits(), "District::Instance"};
    check(Manager::CreateDistrict(replacement, input) == archive && archive->GetID() == identity.GetBits() &&
          d->id == identity.GetID() && f.manager.districts.at(identity.GetID()) == d && f.sites.EditDistrict(key) == d &&
          archive->variables.size() == 29 && archive->variables[0].value == &d->id &&
          archive->variables[8].value == &d->yields->appeal && d->yields->appeal.at(0).amount == 17 &&
          archive->variables[23].value == &d->cost && d->cost == 95 &&
          d->yields->plot.location == location && !f.plot.district && f.other(0).district == &d->state &&
          f.production.districts.at(0) == d && f.manager.GetCount() == 1, "reuse occupied slot and move placement");
    release.roster = &f.manager;
    archive->sync = &release;
    check(Manager::DestroyDistrict(header) && release.detached && !Manager::DestroyDistrict(header) &&
          f.manager.free_slots.front() == 10 && f.sites.placed.empty() && !f.other(0).district &&
          f.production.districts.empty() && f.city.plot_state.districts.empty() &&
          f.yields.cities.front().districts.empty() && f.city.districts.ids == std::vector{key.GetID()},
          "archive release drops borrowed views without editing the city ID list");
    location = f.p->location;
    identity = key;
    emit(45);
    f.plot.owner = 1;
    reject([&] { Manager::CreateDistrict(header, input); });
    check(!f.manager.GetCount() && f.sites.placed.empty(), "foreign plot rejected before allocation");
    f.plot.owner = 0;
    std::stringstream truncated;
    prefix(truncated);
    Serialization::IStream partial{truncated, f.defs, yield_keys};
    reject([&] { Manager::CreateDistrict(header, partial); });
    auto* retained = f.sites.EditDistrict(key);
    check(f.manager.GetCount() == 1 && retained && retained->GetCityID() == 42 &&
          !f.plot.district && Manager::DestroyDistrict(header) && f.sites.placed.empty() &&
          f.manager.free_slots.front() == 10, "short archive retains the allocated slot until destruction");
}

void instance() {
    Fixture f;
    f.fill();
    std::stringstream wire;
    const auto& site = f.sites.placed.at(f.p->index);
    f.stream.WriteInstance(wire, site);
    DistrictStream::Storage loaded;
    const auto& work = f.stream.ReadInstance(wire, loaded);
    check(work.id == 0x10000 && work.city_id == 42 && work.GetType() == 1 && work.cost == 78 &&
          work.native->GetAutoArchive().GetID() == ComponentID{PlayerTypes(0), 0x10000, ComponentID::DISTRICT}.GetBits() &&
          work.combat->id == work.id && work.defenses->parent == work.native &&
          work.defenses->damage == 17 && work.defenses->outer_damage == 23 &&
          work.defenses->attacks_remaining == 4 && work.combat->last_turn_damaged == -12 &&
          work.combat->besieged && work.combat->pillaged && work.IsPillaged() && !work.IsComplete(),
          "district identity and shared combat state");
    check(work.native->GetYieldChange(GameCore::YieldTypes(1)) == 9 && work.native->GetBaseYieldChange(GameCore::YieldTypes(2)) == 10 &&
          work.native->GetAdjacencyYieldModifier(GameCore::YieldTypes(3)) == 11 && work.native->GetExtraRegionalYield(GameCore::YieldTypes(4)) == -8 &&
          work.native->GetTourismAdjacencyYieldModifier(GameCore::YieldTypes(5)) == 39 && work.native->AdjacencyMirrors().at(0).m_iMirrorCount == 3 &&
          work.native->GetTourismChange() == -20 && work.native->GetExtraRegionalRange() == 3 && work.native->GetExtraRegionalEntertainment() == -2 &&
          work.native->GetExtraEntertainment() == 9 && work.native->PointChanges()[0].GetRaw() == 257 &&
          work.native->PointChanges()[1].GetRaw() == -1 && work.native->GetGreatPersonPointMultiplier() == 11 &&
          work.native->GetGreatPersonPointAdjuster() == -4 && work.native->GetAirSlotsModifier() == 2 && work.native->GetWithinOneHexEspionageDefenseBonus() == 3,
          "yield, person and district modifiers");
    check(work.GetDynamicProperties().at(505).AsInt() == -17 && !work.marked_for_delete &&
          work.yields->appeal.empty(), "property map and omitted transient fields");
    std::ostringstream saved;
    f.stream.WriteInstance(saved, loaded.at(work.plot));
    check(saved.str() == wire.str(), "instance re-encoding");
    std::istringstream repeated(saved.str());
    reject([&] { f.stream.ReadInstance(repeated, loaded); });
}

void instance_versions() {
    Fixture f;
    for (Id v = 1; v <= 15; ++v) {
        std::stringstream wire;
        put(wire, v, 0x20001, 6, 6, 42, types[0], 1, 2, -14, 4, 12, true, 0);
        auto array = [&](Id value) { put(wire, 2, 101, value, 9999, -1); };
        array(7);
        if (v >= 9) array(9);
        array(8);
        if (v >= 2) put(wire, 2, 4);
        if (v >= 10) put(wire, 10);
        if (v >= 2) array(12);
        if (v >= 14) array(14);
        if (v >= 3) put(wire, -3);
        if (v >= 4) put(wire, 1, 4, 102, 103, 5);
        if (v >= 5) put(wire, 1, 202, -515);
        if (v >= 11) put(wire, 11);
        if (v >= 12) put(wire, -12);
        if (v >= 6) put(wire, -6);
        if (v >= 15) put(wire, 15);
        if (v >= 7) put(wire, true);
        if (v >= 13) put(wire, true);
        wire.put('!');
        DistrictStream::Storage rows;
        auto& d = f.stream.ReadInstance(wire, rows);
        check(wire.get() == '!' && d.IsComplete() && d.native->GetYieldChange(GameCore::YieldTypes(0)) == 7 &&
              d.native->GetBaseYieldChange(GameCore::YieldTypes(0)) == (v >= 9 ? 9 : 0) &&
              d.native->GetAdjacencyYieldModifier(GameCore::YieldTypes(0)) == 8 && d.native->GetExtraRegionalRange() == (v >= 2 ? 2 : 0) &&
              d.native->GetExtraRegionalEntertainment() == (v >= 2 ? 4 : 0) && d.native->GetExtraEntertainment() == (v >= 10 ? 10 : 0) &&
              d.native->GetExtraRegionalYield(GameCore::YieldTypes(0)) == (v >= 2 ? 12 : 0) && d.native->GetTourismAdjacencyYieldModifier(GameCore::YieldTypes(0)) == (v >= 14 ? 14 : 0) &&
              d.native->GetTourismChange() == (v >= 3 ? -3 : 0) && d.native->AdjacencyMirrors().size() == std::size_t(v >= 4) &&
              d.native->PointChanges()[1].GetRaw() == (v >= 5 ? -515 : 0) && d.native->GetGreatPersonPointMultiplier() == (v >= 11 ? 11 : 0) &&
              d.native->GetGreatPersonPointAdjuster() == (v >= 12 ? -12 : 0) && d.native->GetAirSlotsModifier() == (v >= 6 ? -6 : 0) &&
              d.native->GetWithinOneHexEspionageDefenseBonus() == (v >= 15 ? 15 : 0) && d.combat->besieged == (v >= 7) &&
              d.IsPillaged() == (v >= 13), "district instance version gates");
    }
}

void slots() {
    Fixture f;
    f.fill();
    auto& manager = f.manager;
    manager.Reserve(10);
    std::swap(manager.free_slots.front(), manager.free_slots.at(9));
    std::stringstream wire;
    f.stream.WriteContainer(wire);
    GameCore::Player::Districts roster{};
    DistrictStream::Storage storage;
    f.stream.ReadContainer(wire, roster, storage);
    check(roster.GetCount() == 2 && roster.free_slots == manager.free_slots && roster.slot_capacity == 16 &&
          roster.peak_slot == 1 && roster.district_serial == 0x20000, "native slot metadata");
    PlotYield::DistrictState state{};
    DistrictWork next{state, -1};
    check(roster.Add(next) && next.id == 0x3000b, "restored head and generation");
    DistrictStream::DestroyContainer(roster);
    check(!roster.slot_capacity && !roster.district_serial && !roster.peak_slot && !roster.GetCount() &&
          roster.free_slots.empty(), "release allocated blocks");
    for (bool versioned : {false, true}) {
        std::stringstream old;
        if (versioned) put(old, 0x10000, 16);
        put(old, 1, 0);
        f.stream.WriteInstance(old, f.sites.placed.at(f.p->index));
        if (versioned) put(old, 0x50000);
        old.put('!');
        DistrictStream::Storage nodes;
        GameCore::Player::Districts legacy{};
        f.stream.ReadContainer(old, legacy, nodes);
        check(old.get() == '!' && legacy.free_slots.front() == 1 && legacy.slot_capacity == 8 &&
              legacy.district_serial == (versioned ? 0x50000u : 0u), "legacy slot format");
    }
    manager.free_slots.front() = 1;
    reject([&] { f.stream.WriteContainer(wire); });
    for (auto data : {Ids{0x10002}, Ids{0x10001, 15}, Ids{0x10001, 16, 7, 0},
                      Ids{0x10001, 16, 8, 0, 0, 8, 0, 7, 0, 0},
                      Ids{0x10001, 16, 8, 0, 0, 8, 1, 7, 0}}) {
        std::stringstream bad;
        for (auto word : data) Write(bad, word);
        DistrictStream::Storage nodes;
        GameCore::Player::Districts blank{};
        reject([&] { f.stream.ReadContainer(bad, blank, nodes); });
    }
}

void manager_versions() {
    for (Id version = 1; version <= 8; ++version) {
        Fixture f;
        std::stringstream wire;
        put(wire, version, 0); // Legacy container with no entries.
        if (version >= 6) put(wire, -1, 2);
        if (version == 1) put(wire, 1, 53);
        else put(wire, 2, 0xaaaa5555, -19, types[0], 53);
        if (version >= 6) put(wire, 1, types[0], 6, 1, types[1], -6);
        if (version >= 7) put(wire, 1, types[1], 7);
        if (version >= 8) put(wire, 1, features[1], 8);
        put(wire, 0);
        if (version >= 3) put(wire, 1, 1, types[0], 512);
        if (version >= 5) put(wire, 1, 1, 501, types[0], 601);
        if (version >= 4) put(wire, 1, 1, types[1], 701, 1, 1, types[0], 801);
        wire.put('!');
        f.stream.ReadDistricts(wire);
        const auto& m = f.manager;
        check(wire.get() == '!' && std::ranges::equal(m.costs, Ids{53, 49}) && m.free_buildings == (version >= 6 ? -1 : 0) &&
              m.non_specialty_envoys == (version >= 6 ? 2 : 0) && m.free_building_exceptions[0] == (version >= 6 ? 6 : 0) &&
              m.district_envoys[1] == (version >= 6 ? -6 : 0) && m.no_adjacent_city[1] == (version >= 7 ? 7 : 0) &&
              m.required_features[1] == (version >= 8 ? 8 : 0) && m.CreationUnits().size() == std::size_t(version >= 3) &&
              m.AbilityGrants().size() == std::size_t(version >= 5) && m.UnlockTechs().size() == std::size_t(version >= 4) &&
              m.UnlockCivics().size() == std::size_t(version >= 4), "district manager version gates");
    }
}

void districts() {
    Fixture src, dest;
    src.fill();
    std::stringstream wire;
    src.stream.WriteDistricts(wire);
    const auto bytes = wire.str();
    auto& m = dest.manager;
    dest.city.districts.ids = {0x20001, 0x10000};
    auto& rng = dest.gameplay;
    rng.Get(17);
    const auto seed = rng.seed, calls = rng.calls, resets = rng.resets;
    dest.sites.game_completed = [](auto&, bool) { throw std::logic_error("completion during district load"); };
    for (auto data : {bytes.substr(0, bytes.size() - 1), bytes.substr(0, 74),
                      std::string(bytes).replace(20, 1, 1, char(1))}) {
        std::istringstream bad(data);
        reject([&] { dest.stream.ReadDistricts(bad); });
        check(m.districts.empty() && dest.sites.placed.empty() && !dest.plot.district &&
              std::ranges::equal(m.costs, Ids{31, 49}), "failed load published a partial district");
    }
    m.sites = nullptr;
    dest.stream.ReadDistricts(wire);
    check(m.sites == &dest.sites, "district queries use the restored placement");
    auto* center = dest.sites.EditDistrict(0, 1);
    auto* district = dest.sites.EditDistrictAt(dest.p->location);
    check(center && district && center->IsComplete() && center->combat->city_center &&
          center->combat->outer_max == 80 && center->combat->garrison_max == 100 &&
          dest.city.districts.GetDistrictByIndex(0) == center && dest.production.districts.at(1) == district &&
          dest.city.plot_state.districts.at(0) == &center->state &&
          dest.yields.cities.front().districts.at(1) == dest.plot.district &&
          dest.plot.district == &district->state && district->GetCity(dest.sites) == &dest.city,
          "live player slots, map nodes, defenses and city order");
    check(std::ranges::equal(m.costs, Ids{55, 35}) && std::ranges::equal(m.no_adjacent_city, Ids{5, 6}) && std::ranges::equal(m.required_features, Ids{-2, 1, 0}) &&
          m.CreationYields().at(0).m_iAmount == 15 && m.CreationUnits().at(0).m_eUnitTypeHash == 0xf0123456 &&
          int(m.UnlockTechs().at(0).m_eDistrict) == 0 && int(m.UnlockCivics().at(0).m_eDistrict) == 1 &&
          int(m.AbilityGrants().at(0).m_eDistrict) == 1 && m.non_specialty_envoys == 7 && m.free_buildings == -3,
          "district effects restored");
    std::ostringstream result;
    dest.stream.WriteDistricts(result);
    check(bytes == result.str(), "re-encode district manager");
    std::istringstream duplicate(bytes);
    district->cost = 1;
    district->marked_for_delete = true;
    district->yields->appeal.push_back({2, 3, 4});
    dest.stream.ReadDistricts(duplicate);
    check(duplicate.peek() == EOF && m.GetCount() == 2 && dest.sites.EditDistrict(0, 0) == district &&
          district->cost == 78 && district->marked_for_delete && district->yields->appeal.size() == 1 &&
          dest.sites.EditDistrict(0, 1) == center && dest.production.districts.at(0) == center &&
          rng.seed == seed && rng.calls == calls && rng.resets == resets && !src.gameplay.calls,
          "occupied roster preserves unsaved state, live bindings and RNG");
    district->SetPillaged(false);
    check(!dest.plot.district->pillaged && !dest.production.districts.at(1)->combat->pillaged, "live district repair");
}

void move_districts() {
    Fixture source, target;
    source.fill();
    target.fill();
    auto& storage = target.sites.placed;
    auto& roster = target.manager;
    auto* first = target.sites.EditDistrict(0, 0);
    auto* center = target.sites.EditDistrict(0, 1);
    auto* rates = first->yields;
    const auto origin = target.p->index, home = center->plot;
    const auto* next = target.map.GetPlot(7, 6);
    target.yields.plots.at(next->index).owner = 0;
    target.city.districts.ids = {first->id, center->id};
    std::ostringstream original, child;
    source.stream.WriteContainer(original);
    source.stream.WriteInstance(child, source.sites.placed.at(origin));
    const auto wire = [&](Id a, Id b) {
        auto bytes = original.str();
        std::ostringstream one, two;
        Write(one, target.map.GetPlot(a)->location);
        Write(two, target.map.GetPlot(b)->location);
        bytes.replace(28, 8, one.str());
        bytes.replace(32 + child.str().size(), 8, two.str());
        return bytes;
    };
    auto damaged = wire(home, origin);
    damaged.back() = 1;
    for (auto bytes : {wire(home, home), wire(0, home), damaged}) {
        std::istringstream bad(bytes);
        reject([&] { target.stream.ReadContainer(bad, roster, storage); });
        check(&storage.at(origin).work == first && &storage.at(home).work == center &&
              first->plot == origin && &rates->plot == target.p, "invalid relocation left stable plot keys");
    }
    std::istringstream exchange(wire(home, origin));
    target.stream.ReadContainer(exchange, roster, storage);
    check(&storage.at(home).work == first && &storage.at(origin).work == center &&
          target.sites.EditDistrictAt(target.p->location) == center && first->yields == rates &&
          &rates->plot == target.map.GetPlot(home) && rates->appeal.size() == 1 && first->marked_for_delete &&
          target.plot.district == &center->state && target.cities.plots.at(origin).district_id == center->id &&
          target.production.districts.front() == first && target.city.plot_state.districts.back() == &center->state,
          "exchanging occupied plots preserves slot identity, yield state and live references");
    std::istringstream relocate(wire(next->index, home));
    target.stream.ReadContainer(relocate, roster, storage);
    std::ostringstream repeated;
    target.stream.WriteContainer(repeated);
    check(repeated.str() == wire(next->index, home) && &rates->plot == next &&
          !storage.contains(origin) && !target.plot.district &&
          target.cities.plots.at(origin).district_id == init::none && target.cities.plots.at(origin).district == -1 &&
          target.yields.plots.at(next->index).district == &first->state &&
          !target.gameplay.calls && !target.map_rng.calls, "relocation unlinks old tile and rewrites exactly");
}

void reload_districts() {
    Fixture src, dest;
    src.fill();
    auto& m = dest.manager;
    auto* existing = dest.build.Create(dest.p->location, 1, false, false);
    m.peak_slot = 7;
    dest.city.districts.ids = {0x20001, 0x60000};
    auto& storage = dest.sites.placed;
    const auto* other = dest.map.GetPlot(0, 0);
    auto& foreign = storage.try_emplace(other->index, dest.yields, *other, 2).first->second;
    dest.yields.plots.at(other->index).owner = 1;
    dest.yields.plots.at(other->index).district = &foreign.state;
    auto source = src.manager.districts.extract(0x10000);
    source.key() = source.mapped()->id = 0x60000;
    src.manager.districts.insert(std::move(source));
    src.manager.district_serial = 0x60000;
    std::stringstream wire;
    src.stream.WriteContainer(wire);
    dest.stream.ReadContainer(wire, m, storage);
    check(m.GetCount() == 2 && m.districts.at(0x60000) == existing && !m.districts.contains(0x10000) &&
          m.peak_slot == 7 && m.district_serial == 0x60000 && existing->combat->id == 0x60000 &&
          existing->native->GetAutoArchive().GetID() == ComponentID{PlayerTypes(0), 0x60000, ComponentID::DISTRICT}.GetBits() &&
          dest.cities.plots[dest.p->index].district_id == 0x60000 && dest.production.districts[1] == existing &&
          dest.city.plot_state.districts[1] == &existing->state && dest.sites.EditDistrict(0, 1),
          "rekey live district, add center and rebuild ordered references");
    std::stringstream legacy;
    put(legacy, 0);
    dest.stream.ReadContainer(legacy, m, storage);
    check(m.GetCount() == 2 && m.district_serial == 0x60000 && m.districts.at(0x60000) == existing,
          "legacy omission retains live slots and generation");
    std::stringstream overlap;
    put(overlap, 0x10001, 16, 8, 0);
    reject([&] { dest.stream.ReadContainer(overlap, m, storage); });
    std::stringstream moved;
    put(moved, 1, 0, 15, 0x60000, 7, 6);
    reject([&] { dest.stream.ReadContainer(moved, m, storage); });
    check(dest.sites.EditDistrict(0, 0) == existing && storage.size() == 3,
          "unsafe overlap and truncated move reject without removing placement");

    std::vector<Hash> released;
    dest.sites.unregister_district = [&](Id owner, auto& work) {
        check(!owner && dest.sites.EditDistrict(0, work.id) == &work, "release still-live placement");
        released.push_back(work.id);
    };
    auto& city = dest.city;
    auto& yields = city.yields.emplace(CityYields{city.city, city.citizens, city.queue, dest.yields, city.plot_state});
    yields.buildings.resize(2);
    yields.buildings[0].prerequisite = &existing->state;
    yields.buildings[1].prerequisite = &foreign.state;
    src.manager.Reserve(9);
    std::stringstream larger;
    src.stream.WriteDistricts(larger);
    dest.stream.ReadDistricts(larger);
    check(!yields.buildings[0].prerequisite && yields.buildings[1].prerequisite == &foreign.state,
          "replacing the district pool retires only its own borrowed yield prerequisites");
    check(released == std::vector<Hash>{0x60000, 0x20001} && m.slot_capacity == 16 && m.peak_slot == 1 &&
          m.GetCount() == 2 && dest.plot.district == &dest.production.districts[1]->state &&
          dest.sites.EditDistrict(0, 1) == dest.production.districts[0], "capacity replacement relinks views");
    Fixture empty;
    std::stringstream clear;
    empty.stream.WriteDistricts(clear);
    dest.stream.ReadDistricts(clear);
    check(!m.slot_capacity && m.districts.empty() && !dest.plot.district &&
          dest.cities.plots[dest.p->index].district_id == init::none && dest.production.districts.empty() &&
          dest.city.plot_state.districts.empty() && dest.yields.cities[0].districts.empty() &&
          storage.size() == 1 && &storage.at(other->index) == &foreign &&
          dest.yields.plots.at(other->index).district == &foreign.state && released.size() == 4,
          "destroy releases only the current owner's placements and views");
    check(!dest.gameplay.calls && dest.gameplay.seed == 551 && !dest.map_rng.calls &&
          !src.gameplay.calls && !empty.gameplay.calls, "district reload uses no RNG");
}

void player_body() {
    Fixture f;
    auto& p = *f.game.GetPlayer(0);
    init::PlayerStream stream{f.config, {types}};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.district_stream = &f.stream;
    std::stringstream wire;
    using Part = init::PlayerPart;
    auto write = [](Part part, std::ostream& out, const auto&) {
        check(part != Part::districts, "district writer delegated to callback");
        Write(out, part);
        return true;
    };
    f.manager.free_buildings = 9;
    stream.WritePlayer(wire, p, records, write);
    f.manager.free_buildings = -5;
    stream.ReadPlayer(wire, p, records, [](Part part, std::istream& in, auto&) {
        Part actual;
        MessageStream::Read(in, actual);
        return part == actual && part != Part::districts;
    });
    check(f.manager.free_buildings == 9 && wire.peek() == EOF, "embedded district component");
    p.districts = nullptr;
    reject([&] { stream.WritePlayer(wire, p, records, write); });
}

// These two archives share the same rule catalog. Use one Granary record to
// recover the definition order, then compare complete district components.
void archived(const std::filesystem::path& root) {
    const auto granary = root / "linux-granary-growth/native-1/action";
    const auto campus = root / "linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action";
    std::ifstream sample(granary / "before-player-0-0.bin", std::ios::binary);
    const auto catalog = [&](int offset, Hash count) {
        sample.seekg(28073 + offset);
        Hash size;
        MessageStream::Read(sample, size);
        check(size == count, "archived district catalog size");
        std::vector<Hash> keys(count);
        for (auto& key : keys) {
            MessageStream::Read(sample, key);
            sample.ignore(4);
        }
        return keys;
    };
    const auto y = catalog(73, 6), people = catalog(353, 9), d = catalog(499, 28), ft = catalog(1411, 31);
    int total = 0, size = 0;
    const auto compare = [&](const auto& path, int owner, int count, bool complete) {
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("cannot load " + path.string());
        const std::string bytes(std::istreambuf_iterator<char>(file), {});
        std::ostringstream header;
        put(header, 8, 0x10001, 16, count ? 8 : 0, count);
        const auto start = bytes.find(header.str());
        check(start != std::string::npos && bytes.find(header.str(), start + 1) == std::string::npos,
              "unique district header");
        const auto body = bytes.substr(start, count == 0 ? 1228 : count == 1 ? 1683 : 2106);
        Test::ConstructionFixture f;
        Simulation::Map::LiveCityMap map{44, 26, true, false};
        GameCore::Map::Improvement::Yields rules{map, f.defs};
        f.cities.plots.resize(map.GetPlotCount());
        GameCore::Map::Improvement::Builder builder{f.cities, rules};
        Wonders::World terrain{builder};
        std::vector<ZoningDefinition> definitions(d.size());
        for (std::size_t i = 0; i < d.size(); ++i) definitions[i].hash = d[i];
        DistrictConstruction::World sites{terrain, definitions};
        GameCore::Player::Instance player;
        player.id = owner;
        init::DistrictManager manager;
        manager.definitions = definitions;
        manager.Initialize(player, {}, ft.size());
        for (int i = 0; i < count; ++i) rules.plots.at(map.GetPlotIndex(18 + i, 11)).owner = owner;
        DistrictStream stream{manager, sites, {d}, y, people, ft};
        std::istringstream input(body);
        stream.ReadDistricts(input);
        std::ostringstream output;
        stream.WriteDistricts(output);
        check(input.peek() == EOF && output.str() == body, "archived district bytes");
        std::istringstream replay(body);
        stream.ReadDistricts(replay);
        std::ostringstream repeated;
        stream.WriteDistricts(repeated);
        check(replay.peek() == EOF && repeated.str() == body, "archived district reload bytes");
        if (count) {
            const auto& center = *manager.districts.at(0x10000);
            check(center.GetType() == 0 && center.IsComplete() && center.city_id == 0x10000 &&
                  center.GetLocation(map) == PlotCoord{18, 11}, "archived city center");
        }
        if (count == 2) {
            const auto& second = *manager.districts.at(0x20001);
            check(second.GetType() == 2 && second.city_id == 0x10000 && second.GetLocation(map) == PlotCoord{19, 11} &&
                  second.IsComplete() == complete && second.cost == 63, "archived Campus state");
        }
        ++total;
        size += int(body.size());
    };
    for (int player : {0, 1, 62, 63}) {
        const auto suffix = "-player-" + std::to_string(player) + "-0.bin";
        for (const auto* label : {"before", "granary-round-1/after", "after"})
            compare(granary / (label + suffix), player, !player, false);
        for (const auto* label : {"before", "after", "city-campus-before"})
            compare(campus / (label + suffix), player, !player && std::string_view(label) != "before", false);
        compare(campus / ("city-campus-selected" + suffix), player, player ? 0 : 2, false);
        compare(campus / ("city-campus-completed" + suffix), player, player ? 0 : 2, true);
    }
    std::cout << "Matched " << total << " archived district components (" << size << " bytes)\n";
}

} // namespace

int main(int argc, char** argv) try {
    entries();
    district_archive();
    instance();
    instance_versions();
    slots();
    manager_versions();
    districts();
    reload_districts();
    move_districts();
    player_body();
    if (argc == 2) archived(argv[1]);
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
