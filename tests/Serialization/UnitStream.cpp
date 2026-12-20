#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Configuration/Player/SlotOrder.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Serialization/UnitStream.hpp"
#include "GameEffects/Validation.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"

#include "GameCore/City/Transfer.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>
#include <sstream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace owner_tests;
using Stream = init::UnitStream;
using namespace Simulation::MessageStream;

template<class T = Id>
T next(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

void put(std::ostream& out, const auto&... values) {
    (Write(out, values), ...);
}

struct Spies {
    SpyOperations::Types types;
    std::map<const Unit*, SpyUnit> owners{};
    std::map<const Unit*, GameCore::Unit::Espionage> components{};

    void Bind(Stream& stream, Fixture& fixture) {
        stream.espionage = [this, &fixture](const Unit& u) -> GameCore::Unit::Espionage& {
            auto& unit = *fixture.grants.players.at(u.owner).FindByID(u.id);
            auto& owner = owners.try_emplace(&unit, SpyUnit{fixture.xp(unit)}).first->second;
            return components.try_emplace(&unit, owner, types).first->second;
        };
    }

    void Discard(Unit& u) {
        components.erase(&u);
        owners.erase(&u);
    }
};

struct World : Fixture {
    init::UnitStreamTypes types{
        .abilities = {0x81000001, 0x81000002}, .terrain = {4001, 4002},
        .features = {5001}, .person_classes = {6001, 6002}, .promotion_classes = {7001, 7002},
        .promotions = {8001, 8002, 8003}, .individuals = {9001}, .religions = {10001},
        .buildings = {11001}, .heroes = {12001}, .citizen_names = {"first", "second"},
        .yields = {13001, 13002}, .districts = {14001, 14002}, .improvements = {15001},
        .technologies = {16001, 16002}};
    UnitOperations::Definitions definitions{{{ops::move_to_hash}, {ops::skip_hash}}};
    UnitOperations::Registry registry{definitions};
    Stream codec{grants, registry, types};
    Spies spies{{definitions, {}}};

    World() {
        grants.operation_definitions = &definitions;
        grants.operation_overrides = {{ops::skip_hash, true}};
        grants.terrain_count = types.terrain.size();
        grants.feature_count = types.features.size();
        grants.person_class_count = types.person_classes.size();
        grants.abilities.resize(types.abilities.size());
        grants.experience = [&](Unit& u) -> GameCore::Unit::Experience& { return xp(u); };
        codec.experience = [&](const Unit& u) -> const GameCore::Unit::Experience& {
            return experience.at(grants.players.at(u.owner).FindByID(u.id));
        };
        spies.Bind(codec, *this);
        check(GameCore::Unit::Operations::MoveTo::Register(registry), "move registration");
        check(registry.Register(std::make_unique<GameCore::Unit::Operations::BaseHandler>(ops::skip_hash)), "skip registration");
    }

    Unit& create() {
        auto& player = grants.State(1);
        auto& unit = *player.CreateAt(0x60001);
        grants.ResetUnit(unit);
        return unit;
    }
};

void combat_stream() {
    World f;
    auto& u = f.create();
    auto& m = f.moving(u);
    auto& h = u.health;
    std::stringstream data;
    put(data, 28, -1, 2, true, false, true, 3, 4, 5, true, 6, true, false, true,
        f.grants.types[warrior].hash, 7, true, -8, 9, 10, true, 11, 12, 13, 14, 15, 16,
        17, 18, false, 19, 20, 21, 22, 23, 24, true, 25, 26, 27, 28, -29);
    check(data.str().size() == 135, "combat record extent");
    f.codec.ReadCombat(data, u, m);
    check(data.peek() == EOF && h.versus_barbarian == -1 && h.friendly_territory == 2 &&
          h.bypass_walls && !h.enable_wall_attack && h.cannot_attack && h.flanking_percent == 3 &&
          h.support_percent == 4 && h.attack_per_luxury == 5 && h.GetAdvancedPillaging() &&
          h.plunder_percent == 6 && m.bypass_combat && !h.no_reduction_for_damage &&
          h.raid.CanCaptureCombatUnits() && h.captured_combat_unit_type == warrior &&
          h.GetBonusAttacks() == 7 && h.raid.CanConductRaid() && h.raid.GetRaidBonus() == -8 &&
          h.reduction_percent == 9 && h.post_combat_heal == 10 && h.force_retreat,
          "combat gates, capture definition, attacks and raid modifiers");
    check(h.higher_visibility == 11 && h.each_visibility == 12 && h.per_adjacent_levy == 13 &&
          h.per_ally == 14 && h.fuel_reduction == 15 && h.per_unused_move == 16 &&
          h.raid.advanced == 17 && h.attack_district == 18 && !h.ignore_district_penalty &&
          h.blast_resistance == 19 && h.fallout_resistance == 20 && h.water_resistance == 21 &&
          h.per_holy_city == 22 && h.per_military_policy == 23 && h.per_neighbor == 24 &&
          m.fight_while_embarked && h.can_fight_embarked && h.anti_air_modifier == 25 &&
          h.GetCombat() == 26 && h.ranged_modifier == 27 && h.bombard_modifier == 28 &&
          h.GetDirectLoyaltyDamage() == -29, "combat strengths, resistance and loyalty");
    std::ostringstream saved;
    f.codec.WriteCombat(saved, u, m);
    check(saved.str() == data.str(), "all combat fields in native order");
    std::swap(f.grants.types[warrior], f.grants.types[apostle]);
    std::istringstream short_body(data.str().substr(0, 134));
    h.direct_loyalty_damage = 99;
    bool rejected = false;
    try { f.codec.ReadCombat(short_body, u, m); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected && h.captured_combat_unit_type == apostle && h.direct_loyalty_damage == 99,
          "capture hash remaps before short combat tail");
    f.unchanged_rng();
}

void espionage_stream() {
    World f;
    auto& u = f.create();
    auto& spy = f.codec.espionage(u);
    spy.AddEspionageBonus(0, true, 5);
    spy.AddEspionageBonus(1, false, -6);
    spy.AddEspionageTimeReduction(1, -7);
    spy.SetOperation(1);
    spy.SetOperationEndTurn(42);
    spy.SetOperationEndDestination({9, 11});
    spy.ChangeEstablishInCityTimeReduction(2);
    spy.ChangeEscapeBoost(3);
    spy.ChangeBoostAllSpies(4);
    spy.ChangeNerfAllEnemySpies(-5);
    spy.visibility_reduction = 6;
    spy.SetCounterSpyEntireCity(true);
    spy.ChangeCounterSpyAdjacentLevelBoost(7);
    spy.SetEscapeRoute(1);
    spy.SetIsEscaping(true);
    spy.SetStolenBoost(0);
    spy.ChangeSiphonedGold(133);
    spy.SetStolenGreatWork(37);
    std::stringstream data, expected;
    f.codec.WriteEspionage(data, spy);
    put(expected, 7, 2u, 7, ops::move_to_hash, true, 5, 7, ops::skip_hash, false, -6,
        1u, 7, ops::skip_hash, -7, ops::skip_hash, 42, 9, 11, 2, 3, 4, -5, 6, true, 7,
        14002u, true, 16001u, 133, 37);
    check(data.str() == expected.str() && data.str().size() == 108, "spy vector versions and definition hashes");
    std::swap(f.types.districts[0], f.types.districts[1]);
    std::swap(f.types.technologies[0], f.types.technologies[1]);
    spy.Reset();
    spy.AddEspionageTimeReduction(0, 90);
    spy.SetOperation(0);
    f.codec.ReadEspionage(data, spy);
    // XP2's time-reduction lookup returns the first nonmatching row.
    check(data.peek() == EOF && spy.bonuses.size() == 2 && spy.GetEspionageBonus(0, true) == 5 &&
          spy.GetEspionageBonus(1, false) == -6 && spy.reductions.size() == 1 &&
          spy.GetEspionageTimeReduction(0) == -7 && spy.m_pUnit.get() == &u &&
          int(spy.m_eOperation) == 1 && u.operations.espionage_operation == 1 &&
          spy.GetEscapeRoute() == 0 && spy.GetStolenBoost() == 1 && spy.GetStolenGreatWork() == 37,
          "replace spy vectors and rebind mission, technology and district indices");
    check(spy.GetOperationEndTurn() == 42 && spy.GetOperationEndDestination() == PlotCoord{9, 11} &&
          spy.GetEstablishInCityTimeReduction() == 2 && spy.GetEscapeBoost() == 3 &&
          spy.GetBoostAllSpies() == 4 && spy.GetNerfAllEnemySpies() == -5 &&
          spy.visibility_reduction == 6 && spy.IsCounterspyEntireCity() &&
          spy.GetCounterSpyAdjacentLevelBoost() == 7 && spy.IsEscapingSpy() &&
          spy.GetSiphonedGold() == 133, "loaded mission, counterspy effects and loot");
    std::ostringstream saved;
    f.codec.WriteEspionage(saved, spy);
    check(saved.str() == expected.str(), "spy reserialization after definition reorder");
    for (const auto cut : {8, 32, 107}) {
        std::istringstream input(data.str().substr(0, cut));
        bool rejected = false;
        try { f.codec.ReadEspionage(input, spy); } catch (const std::runtime_error&) { rejected = true; }
        check(rejected && spy.m_pUnit.get() == &u, "truncated spy record leaves parent bound");
    }
    std::stringstream unknown;
    put(unknown, 7, 0x12345678u, false, 9, 7, 0x87654321u, 7);
    GameCore::Unit::EspionageBonus bonus{};
    GameCore::Unit::EspionageTimeReduction reduction{};
    Stream::ReadEspionageBonus(unknown, f.definitions, bonus);
    Stream::ReadTimeReduction(unknown, f.definitions, reduction);
    check(int(bonus.m_eOperationType) == -1 && bonus.m_iAmount == 9 &&
          int(reduction.m_eOperationType) == -1 && reduction.m_iReductionPercent == 7,
          "absent operation definitions consume both rows");
    f.unchanged_rng();
}

void attribute_stream() {
    World f;
    auto& u = f.create();
    u.attributes[12].Set(-2);
    u.attribute_arrays[12].SetValue(2, 2, std::string("A\0\0\0", 4), 0x01000000);
    std::stringstream data, expected;
    Stream::WriteAttributes(data, u);
    put(expected, 1u, 12u, -2, 1u, 12u, 0x21000002u, 2u, 65u);
    check(data.str() == expected.str(), "unit attributes preserve bare keys and array widths");
    u.attributes[77].Set(5);
    u.attribute_arrays.clear();
    Stream::ReadAttributes(data, u);
    check(data.peek() == EOF && u.attributes.size() == 1 && u.attributes.at(12).AsInt() == -2 &&
          u.attribute_arrays.at(12).bytes == std::string("A\0\0\0", 4), "independent attribute tables");
    std::istringstream short_body(data.str().substr(0, data.str().size() - 1));
    bool rejected = false;
    try { Stream::ReadAttributes(short_body, u); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected && u.attributes.at(12).AsInt() == -2, "short unit attribute array after scalar load");
    f.unchanged_rng();
}

void rock_band() {
    World f;
    auto& source = f.create().EditRockBand();
    source.ChangeMaxLevel(true);
    source.ChangeLevel(2);
    source.ChangeAlbumSales(4);
    source.ChangePostTourismBombForeignLoyalty(-5);
    source.ChangeModifiedRockbandLevelNationalPark(6);
    source.ChangeModifiedTourismBombValueNationalPark(7);
    source.ChangeModifiedRockbandLevelNaturalWonder(8);
    source.ChangeModifiedTourismBombValueNaturalWonder(-9);
    source.ChangeModifiedTourismBombPlayerRange(10);
    source.ChangeModifiedTourismBombValueAtRange(-11);
    source.RemoveTourismBombCityConvertCity();
    source.ChangeModifiedTourismBombValueTargetPeace(12);
    source.ChangeModifiedYieldPerTourismBomb(1, -13);
    source.AddConcertPlot(19);
    source.AddConcertPlot(17);
    source.ChangeModifiedRockbandLevelDistrict(1, 14);
    source.ChangeModifiedRockbandLevelImprovement(0, 15);
    source.ChangeModifiedTourismBombValueDistrict(0, -16);
    source.ChangeModifiedTourismBombValueImprovement(0, 17);

    std::stringstream data, expected;
    f.codec.WriteRockBand(data, source);
    put(expected, 10, true, false, 3, 4, -5, 6, 7, 8, -9, 10, -11, -1, 12,
        2u, 13001u, 0, 13002u, -13, 2u, 19, 17,
        2u, 14001u, 0, 14002u, 14, 1u, 15001u, 15,
        2u, 14001u, -16, 14002u, 0, 1u, 15001u, 17);
    check(data.str() == expected.str(), "Rock Band version, signed fields and dense hash arrays");
    f.types.districts = {14002, 14001};
    f.types.yields = {13002};
    f.types.improvements = {15999};
    GameCore::Unit::RockBand loaded;
    loaded.ChangeModifiedTourismBombValueImprovement(0, 49);
    loaded.AddConcertPlot(42);
    f.codec.ReadRockBand(data, loaded);
    check(data.peek() == EOF && loaded.GetLevel() == 3 && loaded.IsMaxLevel() && !loaded.IsMaxPromotions()
          && loaded.sales == 4 && loaded.GetPostTourismBombForeignLoyalty() == -5
          && loaded.GetModifiedRockbandLevelNationaPark() == 6 && loaded.GetModifiedTourismBombValueNationalPark() == 7
          && loaded.GetModifiedRockbandLevelNaturalWonder() == 8 && loaded.GetModifiedTourismBombValueNaturalWonder() == -9
          && loaded.GetModifiedTourismBombPlayerRange() == 10 && loaded.GetModifiedTourismBombValueAtRange() == -11
          && loaded.convert == -1 && loaded.GetModifiedTourismBombValueTargetPeace() == 12,
          "Rock Band scalar order");
    check(loaded.GetModifiedYieldPerTourismBomb(0) == -13 && loaded.concerts == std::vector<Id>{19, 17}
          && loaded.GetModifiedRockbandLevelDistrict(0) == 14 && loaded.GetModifiedTourismBombValueDistrict(1) == -16
          && !loaded.GetModifiedRockbandLevelImprovement(0) && !loaded.GetModifiedTourismBombValueImprovement(0),
          "Rock Band hash remap, absent definitions and concert order");
    std::stringstream bad;
    put(bad, 11);
    bool rejected = false;
    try { f.codec.ReadRockBand(bad, loaded); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && loaded.GetLevel() == 3, "unsupported Rock Band version leaves component untouched");
    rejected = false;
    try { f.codec.WriteRockBand(bad, source); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "Rock Band writer rejects a missing modified yield");
    f.unchanged_rng();
}

void check_modifiers() {
    Fixture f;
    auto& u = *f.grants.State(0).CreateAt(7);
    auto& v = *f.grants.State(1).CreateAt(8);
    Simulation::Movement::Unit m, n;
    u.health.healing = {-1, 2, 5};
    u.health.religious_healing = {-3, -5, 9};
    m.can_heal_after_action = u.religious_heal_after_action = true;
    m.modifiers.extra_moves = 3;
    m.modifiers.clear_terrain_bonus = -1;
    m.modifiers.friendly_bonus = 4;
    m.modifiers.enemy_bonus = -4;
    m.modifiers.can_paradrop = true;
    m.modifiers.jump_range = 12;
    m.enter_foreign = m.ignore_cliffs = m.escort_mobility = true;
    u.sight = 3;
    u.vision.see_hidden = 5;
    u.range = 6;
    GameCore::Unit::Sight::PlotEntry plot{0xf1234567, -2}, restored{0, 0};
    std::stringstream data;
    Stream::WriteHealth(data, u, m);
    Stream::WriteReligiousHealth(data, u);
    Stream::WriteMovement(data, m);
    Stream::WriteSight(data, u);
    Stream::WriteRange(data, u);
    Stream::WritePlot(data, plot);
    check(data.str().size() == 17 + 17 + 30 + 12 + 8 + 8, "component sizes");
    Stream::ReadHealth(data, v, n);
    Stream::ReadReligiousHealth(data, v);
    Stream::ReadMovement(data, n);
    Stream::ReadSight(data, v);
    Stream::ReadRange(data, v);
    Stream::ReadPlot(data, restored);
    check(v.health.healing == u.health.healing && v.health.religious_healing == u.health.religious_healing &&
          v.religious_heal_after_action && n.can_heal_after_action, "healing modifiers");
    check(n.modifiers.extra_moves == 3 && n.modifiers.clear_terrain_bonus == -1 &&
          n.enter_foreign && n.ignore_cliffs && !n.ignore_rivers && !n.ignore_shores && n.escort_mobility &&
          n.modifiers.friendly_bonus == 4 && n.modifiers.enemy_bonus == -4 &&
          n.modifiers.can_paradrop && n.modifiers.jump_range == 12, "movement modifiers");
    check(v.sight == 3 && v.vision.see_hidden == 5 && v.range == 6 && restored == plot &&
          data.peek() == EOF, "sight and range");

    std::stringstream old;
    put(old, 1, 1, 2, 3, 0, 3, 2, 1, 2, 4, 9, true, false, true);
    Stream::ReadHealth(old, v, n);
    Stream::ReadReligiousHealth(old, v);
    Stream::ReadMovement(old, n);
    check(!n.can_heal_after_action && !v.religious_heal_after_action && !n.enter_foreign &&
          n.ignore_rivers && !n.ignore_cliffs && n.ignore_shores && !n.escort_mobility &&
          !n.modifiers.friendly_bonus && !n.modifiers.enemy_bonus && !n.modifiers.can_paradrop &&
          !n.modifiers.jump_range && old.peek() == EOF, "historical modifier defaults");
}

void progression() {
    World f, g;
    auto& a = f.create();
    auto& b = g.create();
    auto& xp = f.xp(a);
    xp.points = 31;
    xp.level = 3;
    xp.no_finish_moves = 4;
    xp.attacking_q8 = -7;
    xp.can_promote = xp.at_threshold = xp.notify_needed = true;
    a.stored_promotions = 2;
    a.promotions = {0, 2};
    a.citizen_name = 1;
    a.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(1), 7);
    auto& m = f.moving(a);
    m.religious_strength = 34;
    m.religion = 0;
    a.religion.ChangeSpreadCharges(5, f);
    a.religion.ChangeReligiousHealCharges(-3, f);
    a.religion.ChangeNWDeferredCharges(2);
    a.religion.SetInitiationYield(8);
    a.religion.ChangeInitiationYieldPopulation(9, 11);
    a.religion.AddLandVictorySpread();
    a.religion.SetRelicUponDeath(4);
    std::stringstream data;
    f.codec.WriteExperience(data, xp);
    f.codec.WritePerson(data, a);
    Stream::WritePopulation(data, {10, -5});
    f.codec.WriteReligion(data, a, m);
    auto& restored = g.xp(b);
    g.codec.ReadExperience(data, restored);
    const Unit* reported = nullptr;
    g.grants.report_great_person = [&](const Unit& unit) { reported = &unit; };
    g.codec.ReadPerson(data, b);
    ReligiousUnits::InitiationYieldPopulation entry;
    Stream::ReadPopulation(data, entry);
    g.codec.ReadReligion(data, b, g.moving(b));
    check(restored.points == 31 && restored.level == 3 && restored.no_finish_moves == 4 &&
          restored.attacking_q8 == -7 && restored.can_promote && restored.at_threshold &&
          restored.notify_needed && b.promotions == a.promotions && b.stored_promotions == 2 &&
          b.citizen_name == 1 && b.veteran_name == "second", "experience and name");
    const auto& person = b.GetGreatPerson();
    check(!reported && int(person.GetClass()) == 1 && int(person.GetIndividual()) == 0 &&
          person.GetActionCharges() == 7, "restore hashes and charges without reporting");
    b.EditGreatPerson().ChangeActionCharges(-1);
    check(reported == &b && person.GetActionCharges() == 6, "restored component reports its parent");
    check(entry.yield == 10 && entry.amount == -5 && b.religion.GetInitiationYieldPopulation(9) == 11 &&
          b.religion.GetSpreadCharges() == 5 && b.religion.GetReligiousHealCharges() == -3 &&
          b.religion.GetNWDeferredCharges() == 2 && b.religion.GetInitiationYield() == 8 &&
          b.religion.IsLandVictorySpread() && b.religion.IsRelicUponDeath() == 4 &&
          g.moving(b).religion == 0 && g.moving(b).religious_strength == 34 && g.events.empty(),
          "religion restored without charge events");
    b.religion.ChangeSpreadCharges(-1, g);
    check(g.events.size() == 1 && data.peek() == EOF, "religion parent bound");

    std::stringstream legacy;
    put(legacy, 1, false, 9, 1, 200, 3u, 8001u, false, 99999u, true, 8001u, true);
    put(legacy, 1, 42, 11111u, 6, 0, -1, 0, 12, 3, false, true);
    g.codec.ReadExperience(legacy, restored);
    g.codec.ReadReligion(legacy, b, g.moving(b));
    check(restored.points == 9 && !restored.at_threshold && !restored.attacking_q8 &&
          !restored.notify_needed && !restored.no_finish_moves && b.citizen_name == -1 &&
          b.promotions == a.promotions, "legacy defaults, duplicate and absent promotion");
    check(g.moving(b).religion == -1 && b.religion.GetSpreadCharges() == 6 &&
          !b.religion.GetReligiousHealCharges() && b.religion.IsNoForeignSpread() &&
          b.religion.IsRelicUponDeath() == -1 && legacy.peek() == EOF, "old religion");
    f.unchanged_rng();
    g.unchanged_rng();
}

void ownership() {
    World f;
    auto& a = *f.grants.State(0).CreateAt(2);
    auto& b = *f.grants.State(1).CreateAt(3);
    a.trade.origin = {1, 7};
    a.trade.destination = {0, 9};
    a.trade.plunder_immunity = {2, 3, -4, 5, 6};
    a.archaeology = {2, 99, 0, 34, 18, true, true};
    a.hero_class = 0;
    a.hero_origin = {PlayerTypes(1), 0x12345678, ComponentID::CITY};
    std::stringstream data;
    Stream::WriteTrade(data, a.trade);
    f.codec.WriteArchaeology(data, a);
    f.codec.WriteHero(data, a);
    check(data.str().size() == 40 + 22 + 16, "ownership record sizes");
    int subscribed = 0;
    f.codec.subscribe_home = [&](auto& u) {
        check(u.archaeology.home_city == 99 && u.archaeology.choosing, "subscription order");
        ++subscribed;
    };
    Stream::ReadTrade(data, b.trade);
    f.codec.ReadArchaeology(data, b);
    f.codec.ReadHero(data, b);
    check(b.trade.origin == a.trade.origin && b.trade.destination == a.trade.destination &&
          b.trade.plunder_immunity == a.trade.plunder_immunity && b.trade.key.owner == 1,
          "trade retains parent");
    check(b.archaeology.unit == 3 && b.archaeology.home_building == 0 && b.archaeology.work == 18 &&
          b.archaeology.can_extract_sea && b.archaeology.artifact == 34 && subscribed == 1,
          "archaeology restoration");
    check(b.hero_class == 0 && b.hero_origin.GetBits() == a.hero_origin.GetBits() &&
          b.health.hero && data.peek() == EOF, "hero owner and class");

    std::stringstream old;
    put(old, 1, a.hero_origin, a.hero_origin, 3, init::none, init::none, 4, 313, 10, false, false,
        1, init::none, 1, 2, 3, 3, 12001u, 4, 5, a.hero_origin);
    Stream::ReadTrade(old, b.trade);
    f.codec.ReadArchaeology(old, b);
    f.codec.ReadHero(old, b);
    check(b.archaeology.work == 10 && subscribed == 1 && b.hero_class == -1 &&
          b.trade.plunder_immunity[4] == 6, "removed owner and obsolete hero fields");
    f.codec.ReadHero(old, b);
    check(b.hero_class == 0 && old.peek() == EOF, "version three hero origin");

    Simulation::Movement::Unit m;
    b.type = Id(f.grants.types[1].hash);
    f.grants.types[1].domain = 0x5397d46f;
    f.codec.InitializePostLoad(b, m);
    check(b.type == 1 && m.domain == 1, "post-load resolves type before domain");
}

void live_stream() {
    World source, target;
    auto& a = source.create();
    auto& m = source.moving(a);
    auto& b = target.create();
    auto& n = target.moving(b);
    auto& player = target.grants.players.at(1);
    auto& group = *player.movement.formations.CreateAt(0x50004);
    group.id = 0x50004;
    init::AssignFormation(a, m, group.id);
    a.type = warrior;
    a.controller = 0xf0123456;
    a.goal = {3, 6};
    a.operations.location = {4, 8};
    a.operations.delayed_death = a.processed_turn = true;
    a.operations.timer = 7;
    a.operations.automation = -17;
    a.operations.fortify_turns = 4;
    a.operations.needs_movement_completion = true;
    a.build_charges = 2;
    a.park_charges = 3;
    a.action_charges = 4;
    a.disaster_charges = 5;
    a.air_slot_modifier = -6;
    a.health.damage = 11;
    a.health.strength_per_era = -19;
    a.levied = true;
    a.vision.plots = {{7, 0}, {5, 1}};
    a.military_formation = 2;
    a.veteran.abilities = {2, 7};
    a.points_per_strength = {-2, 8};
    a.bypass_classes = {{0x80000000, 2}, {9, 254}};
    a.bypass_order = {0x80000000, 9};
    a.wall_attack_classes = {{5, 3}};
    m.original_owner = 0;
    m.remaining_q8 = 391;
    m.attacks_remaining = 3;
    m.activity = ops::operation;
    m.move_after_attacking = -8;
    m.eligible_to_heal = m.needs_attention = true;
    m.ignore_terrain[1] = m.ignore_feature[0] = true;
    TurnUnit turn{m, a.health, a.operations}, load{n, b.health, b.operations};
    UnitMaintenance upkeep{turn, true, true, true}, restored{load};
    source.codec.maintenance = [&](auto&) { return &upkeep; };
    target.codec.maintenance = [&](auto&) { return &restored; };
    auto params = std::make_shared<GameCore::SharedParameters::SingleLocation>();
    params->target = {7, 8};
    params->modifiers = 13;
    a.operations.queue.emplace_back(ops::Operation{0, -1, params, 77}, 9, ops::awake, -1);
    a.operations.queue.emplace_back(1, 11, ops::hold, 3);
    a.disabled_operations->SetOperationDisabled(1, false);
    a.disabled_operations->SetOperationDisabled(0, true);
    GameCore::AI::Planning::Instance planner;
    b.SetAiPlanner(&planner);
    m.movement_plot = -5;
    a.health.ChangeCombatStrengthModifier(8);
    a.health.ChangeBonusAttacks(3);
    a.health.raid.ChangeRaidBonus(12);
    a.health.raid.ChangeAdvancedCoastalRaid(2);
    m.fight_while_embarked = true;
    auto& mission = source.codec.espionage(a);
    mission.AddEspionageBonus(0, false, 8);
    mission.SetOperation(1);
    mission.SetStolenBoost(1);
    mission.ChangeSiphonedGold(58);
    a.attributes[4].Set(-7);
    a.attribute_arrays[4].SetValue(std::uint64_t(0x8123456789abcdefULL));
    a.EditRockBand().ChangeModifiedYieldPerTourismBomb(1, -33);
    a.EditRockBand().ChangeModifiedTourismBombValueImprovement(0, 17);
    a.EditRockBand().AddConcertPlot(52);
    b.EditRockBand().ChangeModifiedRockbandLevelNationalPark(8);
    bool reset = false, registered = false;
    target.grants.component = [&](auto step, auto& u) {
        check(step == init::UnitComponent::reset && u.type == -1, "reset before ID and type");
        reset = true;
    };
    target.codec.archive_changed = [&](auto& u) {
        check(!u.GetAiPlanner() && u.archive_id == UnitLifetime::GetComponentID(u).GetBits() &&
              n.domain == 0 && u.properties.contains(0xa281ca07), "archive before domain post-load");
        registered = true;
    };
    std::stringstream data;
    source.codec.Write(data, a, m);
    const auto original = data.str();
    put(data, 0x12345678);
    target.codec.Read(data, b, n);
    check(next(data) == 0x12345678 && reset && registered, "load order and alignment");
    auto& loaded = target.codec.espionage(b);
    check(b.health.GetCombatStrengthModifier() == 8 && n.GetMaxNumAttacks() == 4 &&
          b.health.raid.GetRaidBonus() == 12 &&
          b.health.raid.GetAdvancedCoastalRaid() && n.fight_while_embarked && b.health.can_fight_embarked &&
          loaded.GetEspionageBonus(0, false) == 8 && b.operations.espionage_operation == 1 &&
          loaded.GetStolenBoost() == 1 && loaded.GetSiphonedGold() == 58 && b.attributes.at(4).AsInt() == -7 &&
          b.attribute_arrays.at(4).bits == 0x8123456789abcdefULL, "live combat, spy, and attribute state");
    check(!b.GetRockBand().GetModifiedRockbandLevelNationaPark() &&
          b.GetRockBand().GetModifiedYieldPerTourismBomb(1) == -33 &&
          b.GetRockBand().GetModifiedTourismBombValueImprovement(0) == 17 &&
          b.GetRockBand().GetRockBandPlayedAtPlot(52) &&
          b.GetRockBand().parent == UnitLifetime::GetComponentID(b) &&
          &b.EditMovementModifiers() == &n.modifiers && &b.EditExperience() == &target.xp(b),
          "load resets the embedded band and preserves live unit editors");
    check(b.type == warrior && n.type == warrior && n.owner == 1 && n.original_owner == 0 &&
          b.levied && b.health.owner_healing == &player.healing && n.movement_owner == &player && player.movement.GetFormation(b.id) == &group &&
          b.GetLocation() == PlotCoord{4, 8} && b.controller == a.controller && b.goal == a.goal &&
          b.health.formation == Combat::MilitaryFormation::army && n.GetMaxMoves() == 2,
          "owner, definition, formation and location");
    check(b.HasProcessedTurn() && b.operations.IsDelayedDeath() && b.health.delayed_death &&
          b.operations.GetOperationTimer() == 7 && b.operations.fortify_turns == 4 &&
          b.operations.needs_movement_completion && b.health.damage == 11 && n.attacks_remaining == 3 &&
          n.remaining_q8 == 391 && n.move_after_attacking == -8 && n.eligible_to_heal &&
          n.movement_plot == -5 && n.needs_attention && b.health.strength_per_era == -19,
          "turn state and signed movement");
    check(b.build_charges == 2 && b.park_charges == 3 && b.action_charges == 4 &&
          b.disaster_charges == 5 && b.air_slot_modifier == -6 && b.vision.plots == a.vision.plots &&
          restored.ignore && restored.hidden_visibility && restored.hidden_visibility_forfeited &&
          !n.hidden_visibility, "charges, sight and resource maintenance");
    check(b.veteran.abilities == a.veteran.abilities && n.ignore_terrain[1] && n.ignore_feature[0] &&
          b.points_per_strength == a.points_per_strength && b.bypass_order == a.bypass_order &&
          b.bypass_classes == a.bypass_classes && b.wall_attack_classes == a.wall_attack_classes,
          "typed definition arrays and unordered class keys");
    const auto& queue = b.GetOperationQueue();
    check(queue.size() == 2 && queue.front().parameters->target == PlotCoord{7, 8} &&
          queue.front().parameters->modifiers == 13 && queue.front().flags == 77 &&
          queue.back().previous_automation == 3 && b.disabled_operations->IsOperationDisabled(0) &&
          !b.disabled_operations->IsOperationDisabled(1), "queue and overrides");
    std::ostringstream saved;
    target.codec.Write(saved, b, n);
    check(saved.str() == original, "live reserialization");
    b.archive.formation_changed(b, target.grants, 0x90004);
    std::ostringstream delta;
    target.codec.Write(delta, b, n);
    auto stale = original;
    stale[51] = 9;
    check(n.formation == group.id && delta.str() == stale,
          "delta repairs the cached link while retaining the serialized generation");
    init::AssignFormation(b, n, group.id);
    check(!b.unresolved_formation && n.formation == group.id, "explicit assignment replaces both keys");
    source.unchanged_rng();
    target.unchanged_rng();

    auto legacy = original;
    legacy[0] = 27;
    legacy.replace(136, 4, 1, '\1');
    std::istringstream old(legacy);
    World previous;
    auto& u = previous.create();
    auto& mover = previous.moving(u);
    previous.codec.Read(old, u, mover);
    check(old.peek() == EOF && mover.move_after_attacking == 1 && !mover.formation &&
          u.unresolved_formation == group.id, "legacy boolean and absent formation");

    target.grants.component = {};
    auto valid_binding = target.codec.espionage;
    target.codec.espionage = [&](const Unit&) -> GameCore::Unit::Espionage& { return mission; };
    std::istringstream mismatched(original);
    bool wrong_parent = false;
    registered = false;
    try { target.codec.Read(mismatched, b, n); } catch (const std::invalid_argument&) { wrong_parent = true; }
    check(wrong_parent && !registered && mission.GetSiphonedGold() == 58,
          "reject mismatched spy before reading it");
    target.codec.espionage = valid_binding;
    for (auto offset : {4, 40}) {
        auto changed = original;
        changed[offset] ^= 1;
        std::istringstream bad(changed);
        bool failed = false;
        try { target.codec.Read(bad, b, n); } catch (const std::invalid_argument&) { failed = true; }
        check(failed && b.owner == 1 && b.id == 0x60001, "mismatched roster slot");
    }
    std::istringstream truncated(original.substr(0, original.size() - 1));
    registered = false;
    bool failed = false;
    try { target.codec.Read(truncated, b, n); } catch (const std::runtime_error&) { failed = true; }
    check(failed && !registered, "truncated load stops before registration");
}

void old_units() {
    // Exercise both sides of the pre-v13 ability and pre-v21 class conversions
    // independently of the current writer. Nested versions have their own gates.
    for (const Id version : {1, 19}) {
        World f;
        auto& u = f.create();
        auto& m = f.moving(u);
        f.grants.types[warrior].zoc = true;
        std::stringstream data;
        put(data, version, u.id, f.grants.types[warrior].hash, -1, init::none,
            init::invalid, center, -1, u.owner, 0);
        if (version == 19) put(data, false);
        put(data, init::none, 0, -1, ops::awake, 2, 1, 0, 257);
        if (version == 19) put(data, 4);
        put(data, 0, 3);
        if (version == 19) put(data, 5, -6, true);
        put(data, -1);
        if (version == 19) put(data, 63);
        put(data, false, false, false, true, false, false, true);
        if (version == 19) put(data, true);
        put(data, false, true);
        if (version == 19) put(data, false);
        put(data, true);
        if (version == 19) put(data, true);
        put(data, false);
        if (version == 19) put(data, true, true);
        Stream::WriteHealth(data, u, m);
        if (version == 19) Stream::WriteReligiousHealth(data, u);
        f.codec.WriteCombat(data, u, m);
        Stream::WriteMovement(data, m);
        Stream::WriteSight(data, u);
        Stream::WriteRange(data, u);
        if (version == 19) put(data, 0u, 1u, f.types.abilities[1], 3);
        else put(data, 1u, f.types.abilities[0], true);
        put(data, 3u, 4002u, true, 7000u, true, 4002u, false);
        if (version == 19) {
            put(data, 0u, 0u, 0u);
            put(data, 2u, 7001u, 8, 7002u, -1, 1u, 7002u, 5);
        }
        f.codec.WriteExperience(data, f.xp(u));
        f.codec.WritePerson(data, u);
        f.codec.WriteReligion(data, u, m);
        if (version == 19) f.codec.WriteRockBand(data, u.GetRockBand());
        Stream::WriteTrade(data, u.trade);
        if (version == 19) {
            f.codec.WriteArchaeology(data, u);
            f.codec.WriteEspionage(data, f.codec.espionage(u));
        }
        Stream::WriteAttributes(data, u);
        put(data, 1, 0u, 0u);
        f.codec.Read(data, u, m);
        check(data.peek() == EOF && m.remaining_q8 == 257 && u.build_charges == 3 &&
              !m.invalid_terrain[0] && !m.invalid_terrain[1] &&
              u.disabled_operations->IsOperationDisabled(1), "old unit defaults and array handling");
        if (version == 1) {
            check(u.levied && u.zoc && m.attacks_remaining == 1 && m.hidden_visibility &&
                  u.veteran.abilities == std::vector<Id>{1, 0} &&
                  f.spies.components.empty(),
                  "implicit levy, default ZOC, boolean abilities and absent components");
        } else {
            check(!u.levied && !u.zoc && m.attacks_remaining == 4 && !m.hidden_visibility &&
                  u.park_charges == 5 && u.dominant_on_conquer && u.barbarian_target == 63 &&
                  u.veteran.abilities == std::vector<Id>{0, 3} && u.bypass_classes.size() == 1 &&
                  u.bypass_classes.at(7001) == 1 && u.wall_attack_classes.at(7002) == 1,
                  "historical promotion class arrays convert positive counts once");
        }
    }
}

void scalar_properties() {
    World f;
    auto& u = f.create();
    auto& m = f.moving(u);
    m.movement_plot = 16;
    u.properties[0xa281ca07].Set(3);
    u.levy_start = 42;
    u.properties[4] = {3, 0x81234567};
    u.properties[5].Set("Camp");
    std::stringstream data;
    Stream::WriteScalarProperties(data, u, m);
    u.properties.clear();
    Stream::ReadScalarProperties(data, u);
    check(u.properties.at(4).bits == 0x81234567 && u.properties.at(5).bytes == std::string("Camp", 5) &&
          u.properties.at(0xa281ca07).AsInt() == 16 &&
          u.properties.at(0xa61b2d8c).AsInt() == 42 && data.peek() == EOF, "live unit properties");
    std::stringstream named;
    put(named, 0x80000001u, 1, 2, std::uint16_t{1});
    bool failed = false;
    try { Stream::ReadScalarProperties(named, u); } catch (const std::runtime_error&) { failed = true; }
    check(failed, "truncated property key name");
    std::stringstream registered;
    put(registered, 0x80000001u, 1, 2, std::uint16_t{1}, 'k', 2, 0, 0, 1);
    failed = false;
    try { Stream::ReadScalarProperties(registered, u); } catch (const std::invalid_argument&) { failed = true; }
    check(failed, "nonempty key names require the host");
}

struct Roster : World {
    init::GrantPlayer& owner = grants.State(1);
    std::array<TrainingDefinition, 2> rows{};
    PlayerUnitProduction production{};
    UnitTraining training{rows, production, nullptr};
    init::UnitManager manager{owner, training, pool};
    TrainingTraits traits{init::major};
    static constexpr Hash civics[]{0x80000002, 0x30002}, technologies[]{0x70001}, resources[]{0x30001, 0x40001};
    init::PlayerUnitStream list{codec, manager, traits, civics, technologies, resources};
    GameCore::Player::Instance& parent = game.players[1];
    init::PlayerStream player_stream{config};
    GameCore::Player::Bonuses bonuses{parent};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{owner.movement.formations, goodies, bonuses};

    Roster() {
        manager.wall_attack_by_class.resize(2);
        manager.extra_build_by_type.resize(2);
        manager.fuel_demands.resize(2);
        production.entries.resize(2);
        production.build_disabled.resize(2);
        rows[0].can_train = rows[1].can_train = false;
        manager.parent = &parent;
        parent.game = &game;
        parent.id = 1;
        records.unit_stream = &list;
    }
};

void construct_unit() {
    Roster f;
    Unit u{1, warrior, 17};
    Simulation::Movement::Unit m;
    u.archive_id = 77;
    u.operations.location = center;
    u.properties[88].Set(10);
    u.attributes[88].Set(12);
    u.attribute_arrays[88].SetValue(std::uint64_t{13});
    u.processed_turn = true;
    init::ConstructUnitBase(u, m);
    check(!u.archive_id && u.id == init::none && !u.owner && !u.type && !u.direction && !u.ai_type &&
          u.GetLocation() == init::invalid && !u.processed_turn && u.properties.empty() &&
          u.attributes.empty() && u.attribute_arrays.empty() &&
          !m.owner && !m.original_owner && !u.trade.definition, "base archive and zero enum wrappers");

    m.domain = 3;
    m.activity = 8;
    m.immobile = m.embarked = u.operations.delayed_death = true;
    init::ConstructUnitCommon(u, m);
    check(!m.domain && !m.activity && !u.operations.automation && !m.immobile && !m.embarked &&
          !u.operations.delayed_death && u.id == init::none, "common wrapper values before initialization");

    u.owner = 1;
    u.id = 0x50004;
    auto& xp = f.xp(u);
    xp.level = 6;
    xp.points = 33;
    std::vector<init::UnitComponent> steps;
    using enum init::UnitComponent;
    f.grants.construct_component = [&](auto step, auto& unit) {
        check(&unit == &u && !unit.archive_id && !unit.archive.formation_changed &&
              unit.id == 0x50004 && unit.archaeology.unit == unit.id, "parent bound before callbacks");
        steps.push_back(step);
        if (step == espionage) {
            check(xp.points == 33 && unit.archaeology.home_city == init::none, "archaeology before experience");
            unit.EditGreatPerson().ChangeActionCharges(8 - unit.GetGreatPerson().GetActionCharges());
            unit.trade.IncrementPlunderImmunity(1);
            unit.religion.ChangeNWDeferredCharges(4);
        } else {
            check(step == rock_band && xp.level == 1 && !xp.points && !unit.GetGreatPerson().GetActionCharges() &&
                  !unit.trade.IsImmuneToPlunder(1) && !unit.religion.GetNWDeferredCharges(),
                  "experience, Great Person, trade and religion before band");
            unit.hero_class = 5;
        }
    };
    init::ConstructUnit(u, m, &f.grants);
    check(steps == std::vector{espionage, rock_band} && u.hero_class == -1 &&
          u.hero_origin == ComponentID{PlayerTypes(-1), init::none, ComponentID::CITY} && !u.health.hero &&
          u.archive.priority == 1 && u.archive.full_payload_delta_union &&
          u.archive.formation_changed == init::OnFormationIDChanged && !u.archive_id &&
          u.health.owner == 1 && u.health.id == u.id && u.trade.key == Trade::UnitID{1, u.id},
          "final parent binding and archive settings");
    check(!m.formation && u.unresolved_formation == 0 && !m.attacks_remaining && !m.remaining_q8 &&
          u.type == -1 && !u.controller && !u.military_formation && u.goal == init::invalid &&
          !u.levied && !u.attack_after_moving && u.barbarian_tribe == -1 && u.barbarian_target == -1 &&
          !u.vision.see_hidden && u.operations.queue.empty() && !u.disabled_operations &&
          u.veteran.abilities.empty() && m.invalid_terrain.empty(), "fresh slot before definition reset");

    GameCore::Unit::Hero child{};
    u.hero_class = 5;
    u.hero_origin = {PlayerTypes(0), 72, ComponentID::CITY};
    u.health.hero = true;
    child.Initialize(u);
    check(child.unit == &u && !child.IsHero() && !u.health.hero &&
          child.GetOriginCityID() == ComponentID{PlayerTypes(-1), init::none, ComponentID::CITY}, "hero initialization");
    u.hero_class = 1;
    u.hero_origin = {PlayerTypes(1), 5, ComponentID::CITY};
    u.health.hero = true;
    u.action_charges = 8;
    child.Reset();
    check(!child.IsHero() && !u.health.hero && child.unit == &u && u.action_charges == 8 &&
          child.GetOriginCityID() == ComponentID{PlayerTypes(-1), init::none, ComponentID::CITY}, "hero reset retains parent");
    f.unchanged_rng();
}

void allocate_unit() {
    Roster f;
    using enum init::UnitComponent;
    std::vector<init::UnitComponent> steps;
    f.grants.construct_component = [&](auto step, auto& u) {
        check(f.owner.FindByID(u.id) == &u && f.owner.movement.units.contains(u.id) &&
              !u.GetAutoArchive() && u.type == -1, "construction uses stable reserved nodes");
        steps.push_back(step);
    };
    f.grants.component = [&](auto step, auto&) { steps.push_back(step); };
    auto* u = f.owner.AddUnitSlotAt(0x20002);
    f.xp(*u).points = 41;
    check(f.owner.AddUnitSlotAt(2) == u && !f.grants.Create(1, warrior, init::none, {.id = 2}) &&
          !f.grants.Create(1, 500) && steps == std::vector{espionage, rock_band} && f.xp(*u).points == 41,
          "occupied slot and missing definition skip construction");
    f.grants.terrain_count = 17;
    u->type = warrior;
    u->air_slot_modifier = 4;
    u->hidden_before_forfeit = u->hidden_visibility_forfeited = u->ignore_resource_maintenance = true;
    f.grants.ResetUnit(*u);
    check(!f.xp(*u).points && u->air_slot_modifier == 4 && !u->controller && u->disabled_operations &&
          !u->archive_id && steps.back() == reset, "reset rebuilds components without gameplay initialization");
    check(f.grants.InitializeUnit(*u) && u->controller == init::none && !u->air_slot_modifier &&
          !u->hidden_before_forfeit && !u->hidden_visibility_forfeited && !u->ignore_resource_maintenance &&
          u->operations.automation == -1 && f.moving(*u).domain == f.grants.types[warrior].domain,
          "definition initialization replaces constructor defaults");
    steps.clear();
    auto* fresh = f.grants.Create(1, warrior);
    check(fresh && fresh->archive_id && fresh->archive.formation_changed &&
          steps == std::vector{espionage, rock_band, reset, rock_band, hero},
          "automatic allocation constructs before gameplay reset and special components");
    f.unchanged_rng();
}

void slot_operations() {
    Roster f;
    auto& p = f.owner;
    check(!p.UnitCapacity() && !p.FindUnitSlot(0) && p.RemoveUnitSlot(p.End()) == p.End(), "empty roster");
    auto* high = p.AddUnitSlotAt(0x5000a);
    auto* low = p.AddUnitSlot();
    auto* middle = p.AddUnitSlotAt(0x40004);
    check(p.UnitCapacity() == 16 && p.GetCount() == 3 && low->id == 0x10000 &&
          p.AddUnitSlotAt(0x30004) == middle && p.FindUnitSlot(0xffef000a) == high &&
          !p.FindUnitSlot(22) && !p.FindUnitSlot(init::none) && p.GetPeakUnits() == 0 &&
          f.moving(*middle).movement_owner == &p, "sparse insert, existing slot and stale generation lookup");
    check(p.RemoveUnitSlot(0x20004)->second.id == high->id && !p.movement.units.contains(0x40004) &&
          p.RemoveUnitSlot(4) == p.End() && p.RemoveUnitSlot(p.Begin())->second.id == high->id &&
          p.AddUnitSlot()->id == 0x20000 && p.AddUnitSlot()->id == 0x30004 &&
          p.RemoveUnitSlot(10) == p.End() && !p.FindUnitSlot(10), "unlink and reuse in free list order");
    p.units.Slots().Generation() = 0xffff0000;
    check(p.AddUnitSlot()->id == 10 && p.UnitCapacity() == 16, "generation wraps without shrinking");
    f.unchanged_rng();
}

void promotion_records() {
    Roster f;
    std::stringstream data, expected;
    f.list.WriteSelection(data, {2, -7});
    f.list.WriteProposed(data, {1, 0xffff0001});
    f.list.WriteBase(data, {warrior, 0, -4});
    put(expected, 22, 8003, -7, 22, 8002, 0xffff0001u, 22, 0x10002, 8001, -4);
    check(data.str() == expected.str(), "promotion versions, hashes and scalar widths");
    RandomPromotionSelection choice{};
    ProposedPromotion offered{};
    init::BasePromotion base{};
    f.list.ReadSelection(data, choice);
    f.list.ReadProposed(data, offered);
    f.list.ReadBase(data, base);
    check(choice == RandomPromotionSelection{2, -7} && offered == ProposedPromotion{1, 0xffff0001} &&
          base.type == warrior && !base.promotion && base.count == -4 && data.peek() == EOF,
          "promotion records decode");
    std::stringstream missing;
    put(missing, 22, 8004, 11, 22, 8004, 5, 22, 0x10003, 8005, 7);
    f.list.ReadSelection(missing, choice);
    f.list.ReadProposed(missing, offered);
    f.list.ReadBase(missing, base);
    check(choice.promotion == -1 && offered.promotion == -1 && base.type == -1 && base.promotion == -1 &&
          base.count == 7, "unknown promotion and unit definitions");
    f.unchanged_rng();
}

void slot_stream() {
    Roster source, target;
    auto& u = source.create();
    u.type = warrior;
    source.owner.units.Slots().Generation() = 0x60000;
    source.moving(u).remaining_q8 = 123;
    std::stringstream data;
    source.list.WriteContainer(data);
    const auto bytes = data.str();
    std::stringstream header, tail;
    put(header, 0x10001, 16, 8, 1, 1, 28, 0x60001);
    put(tail, 0x60000, 7, 0, 7, 0, 2, 3, 4, 5, 6, 7);
    check(bytes.starts_with(header.str()) && bytes.ends_with(tail.str()), "slot header and free links");
    target.list.ReadContainer(data);
    auto* loaded = target.owner.FindByID(1);
    check(loaded && loaded->id == u.id && target.moving(*loaded).remaining_q8 == 123 && data.peek() == EOF,
          "read into both live views");
    std::stringstream saved;
    target.list.WriteContainer(saved);
    check(saved.str() == bytes && target.owner.AddUnitSlot()->id == 0x70000 &&
          target.owner.AddUnitSlot()->id == 0x80002, "allocator restored");
    bool rejected = false;
    try { target.list.ReadContainer(saved); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && target.owner.GetCount() == 3 && target.owner.FindByID(1) == loaded,
          "reject free list overlapping existing units");
    for (std::size_t offset : {0ul, 4ul, 8ul, 16ul, 24ul, 60ul, bytes.size() - 44, bytes.size() - 40, bytes.size() - 8}) {
        auto changed = bytes;
        changed[offset] ^= 4;
        std::istringstream bad(changed);
        Roster f;
        rejected = false;
        try { f.list.ReadContainer(bad); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected, "bad table, slot, owner, endpoint or duplicate free entry");
        f.unchanged_rng();
    }
    const auto released = target.owner.units.Slots().FreeIndices();
    for (Hash tag : {0u, 1u, 0x10000u, 0x10002u}) {
        std::stringstream bad;
        put(bad, tag);
        rejected = false;
        try { target.list.ReadContainer(bad); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected && bad.tellg() == 4 && target.owner.GetCount() == 3 &&
              target.owner.FindByID(1) == loaded && target.owner.units.Slots().Generation() == 0x80000 &&
              target.owner.units.Slots().FreeIndices() == released, "unsupported unit table leaves live slots intact");
    }
    source.unchanged_rng();
    target.unchanged_rng();
}

void validate_unit_references() {
    Roster f;
    auto& u = f.create();
    auto& v = *f.owner.AddUnitSlotAt(0x70002);
    GameCore::AI::ValueManager definitions{};
    GameCore::Map::Improvement::Yields plots{f.map, definitions};
    Modifiers::Events::Objects objects{f.cities, plots, {}};
    auto primary = objects.MakeObject(&u);
    auto other = objects.MakeObject(&v);
    auto ability = objects.MakeObject(&u, 8, 17);
    auto unrelated = std::make_shared<GameEffects::Objects::ModifierObject>(42);
    objects.pool.Append(unrelated);
    auto expired = objects.MakeObject(&u, 8, 19);
    expired.reset();
    std::vector<Id> reports;
    GameEffects::Validation validation{objects.pool, 2,
        [&] { reports.push_back(-1); },
        [&](const auto& object) { reports.push_back(object->GetInstanceId()); }};
    check(!validation.CheckNoUnitReferences(&u) && reports.empty(), "log priority suppresses scan");
    validation.log_priority = 3;
    check(validation.CheckNoUnitReferences(&u) == 2 &&
          reports == std::vector<Id>{-1, primary->GetInstanceId(), ability->GetInstanceId()},
          "one warning, then each matching live owner in pool order");
    reports.clear();
    primary.reset();
    f.grants.unit_validation = &validation;
    u.operations.queue.emplace_back(1, 2, ops::awake, 0);
    u.vision.plots.push_back({3, 1});
    u.archive_id = 22;
    u.archaeology.unsubscribe_home = [&] {
        check(!u.GetModifierObject() && u.operations.queue.empty() && u.vision.plots.empty() &&
              !u.disabled_operations && !u.archive.formation_changed && u.archive_id == 22 &&
              f.owner.FindByID(u.id) == &u && f.owner.movement.units.contains(u.id) &&
              reports == std::vector<Id>{-1, ability->GetInstanceId()}, "release order while slot is live");
        reports.push_back(-2);
    };
    f.owner.RemoveUnitSlot(1);
    check(!f.owner.FindByID(1) && !f.owner.movement.units.contains(0x60001) &&
          reports == std::vector<Id>{-1, ability->GetInstanceId(), -2} &&
          f.owner.RemoveUnitSlot(1) == f.owner.End(), "ordinary removal validates and disconnects once");
    check(other && !objects.pool.FindObject(1) && f.owner.FindByID(2) == &v, "other unit unaffected");
    f.unchanged_rng();
}

void release_unit() {
    Roster f;
    auto& unit = f.create();
    int calls = 0;
    auto& archaeology = unit.archaeology;
    archaeology.home_city = 15;
    archaeology.unsubscribe_home = [&] { ++calls; };
    PlayerOperations::ReleaseArchaeology(archaeology);
    PlayerOperations::ReleaseArchaeology(archaeology);
    check(calls == 1 && archaeology.home_city == 15, "release only disconnects the home subscription");
    unit.SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(7));
    archaeology.unsubscribe_home = [&] {
        check(!unit.GetModifierObject() && f.owner.FindByID(1) == &unit,
              "modifier released before member teardown in live slot");
        ++calls;
    };
    unit.archive_id = 4242;
    init::ReleaseUnit(unit);
    check(calls == 2 && !archaeology.unsubscribe_home && !unit.archive_id &&
          !unit.archive.priority && !unit.archive.full_payload_delta_union &&
          !unit.archive.formation_changed, "unit teardown closes archive after archaeology");
    f.unchanged_rng();
}

void reload_units() {
    Roster source, target;
    auto& u = source.create();
    u.type = warrior;
    source.moving(u).remaining_q8 = 531;
    u.operations.queue.emplace_back(1, 11, ops::hold, 3);
    source.xp(u).points = 12;
    auto& owner = target.owner;
    auto* old = owner.AddUnitSlotAt(0x30001);
    auto* movement = &target.moving(*old);
    auto* xp = &target.xp(*old);
    xp->points = 72;
    std::vector<Hash> discarded, resets;
    std::map<Hash, Unit*> external{{old->id, old}};
    target.list.rekey = [&](auto& entry, Hash previous) {
        auto node = external.extract(previous);
        check(!node.empty() && node.mapped() == &entry && entry.id == u.id &&
              owner.units.contains(entry.id) && !owner.movement.units.contains(previous) &&
              &target.moving(entry) == movement && entry.health.id == entry.id &&
              resets.back() == previous, "rekey callback sees both new keys after reset");
        node.key() = entry.id;
        external.insert(std::move(node));
    };
    target.list.discard = [&](auto& entry) {
        check(owner.FindByID(entry.id) == &entry && owner.movement.units.contains(entry.id),
              "release while old unit and movement slot remain bound");
        discarded.push_back(entry.id);
        target.spies.Discard(entry);
        target.experience.erase(&entry);
        target.flags.erase(&entry);
    };
    target.grants.component = [&](auto step, auto& entry) {
        if (step == init::UnitComponent::reset) resets.push_back(entry.id);
    };
    std::stringstream wire;
    source.list.WriteContainer(wire);
    target.list.ReadContainer(wire);
    check(owner.FindByID(u.id) == old && old->id == u.id && !owner.units.contains(0x30001) &&
          &target.moving(*old) == movement && movement->remaining_q8 == 531 &&
          &target.xp(*old) == xp && xp->points == 12 && old->health.id == u.id &&
          old->trade.key.id == u.id && old->archaeology.unit == u.id &&
          resets == std::vector<Hash>{0x30001} && discarded.empty(),
          "occupied slot resets under old identity and rekeys both nodes with borrowed views");
    wire.seekg(0);
    target.list.ReadContainer(wire);
    check(owner.FindByID(1) == old && old->operations.queue.size() == 2 &&
          resets == std::vector<Hash>{0x30001, u.id} && external.size() == 1 && external.at(u.id) == old,
          "unchanged keys skip host reindexing and current unit reload appends orders");
    target.list.rekey = {};
    check(owner.AddUnitSlotAt(0x40003), "populate second slot before roster replacement");
    target.list.Reserve(10);
    target.list.Reserve(3);
    check(owner.UnitCapacity() == 16 && owner.units.Slots().FreeIndices().back() == 15 &&
          owner.units.Slots().FirstFree() == 0, "reserve appends blocks behind existing free slots");
    bool rejected = false;
    try { target.list.Reserve(65537); } catch (const std::length_error&) { rejected = true; }
    check(rejected && owner.UnitCapacity() == 16, "invalid unit reserve");
    bool disconnected = false;
    old->archaeology.unsubscribe_home = [&] { disconnected = true; };
    std::stringstream body;
    source.list.Write(body);
    target.list.Read(body);
    check(disconnected && discarded == std::vector<Hash>{0x60001, 0x40003} && owner.UnitCapacity() == 8 &&
          owner.GetCount() == 1 && !owner.FindByID(3) && target.experience.size() == 1 &&
          target.xp(*owner.FindByID(1)).points == 12, "capacity change releases old views in slot order");
    target.list.DestroyContainer();
    check(!owner.UnitCapacity() && !owner.GetCount() && owner.movement.units.empty() &&
          target.experience.empty() && discarded.size() == 3, "destroy removes both views");
    source.unchanged_rng();
    target.unchanged_rng();
}

void player_units() {
    Roster source, target;
    CityTransfer::World world{target.cities};
    CityTransfer::Player player{world, 1};
    CityTransfer::Roster activation{player};
    auto& a = source.create();
    a.type = warrior;
    a.military_formation = 1;
    auto& group = *source.owner.movement.formations.CreateAt(0x20000);
    group.id = 0x20000;
    group.owner = 1;
    group.members = {a.id};
    init::AssignFormation(a, source.moving(a), group.id);
    source.moving(a).remaining_q8 = 211;
    auto& p = source.production;
    p.entries[1] = {-123, 7, 9, 24};
    p.SetBuildDisabled(1, true);
    p.free_passes = {1, 1};
    p.unlock_civics = {1, 0, -1, 1};
    p.unlock_techs = {0, -1, -1, 0};
    p.banned = PurchaseYield::gold;
    p.favored = PurchaseYield::faith;
    p.favored_modifier_q8 = 37;
    source.pool.selections = {{0, -4}, {2, 3}};
    source.pool.proposed = {{2, a.id}};
    source.pool.unlimited = {0, 1};
    auto& m = source.manager;
    m.no_settling = true;
    m.owner.healing.SetNoNeutralHeal(true);
    m.wall_attack_by_class = {-1, 6};
    m.extra_build_by_type = {4, 8};
    m.fuel_demands = {2, -13};
    CityTransfer::World source_world{source.cities};
    CityTransfer::Player source_player{source_world, 1};
    CityTransfer::Roster source_roster{source_player};
    Test::DefinitionContext catalog(source.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::Unit>();
    row->SetUnitType("UNIT_WARRIOR");
    row->SetCollectionIndex(warrior);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(row));
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->arguments = {{"UnitType", "UNIT_WARRIOR"}, {"Amount", "2.75"}};
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(def), {}};
    using Pass = GameEffects::Effects::AdjustPlayerEmbarkUnitPass;
    using Slots = GameEffects::Effects::GrantAirSlots;
    auto pass = std::static_pointer_cast<Pass>(GameEffects::Factories::EffectFactory<Pass>{}.Create(params));
    auto slots = std::static_pointer_cast<Slots>(GameEffects::Factories::EffectFactory<Slots>{}.Create(params));
    check(pass && slots && pass->Apply(&source.parent) && slots->Apply(&a), "apply before unit stream write");
    m.owner.movement.AddEmbarkUnitPass(apostle);
    check(m.embark_passes == std::vector<Id>{warrior, apostle}, "stream sees ordered live passes");
    m.extra_build = 3;
    m.extra_spread = -9;
    m.embarked_modifier = 5;
    m.upgrade_on_conquest = 2;
    m.upgrade_cost_q8 = -11;
    m.owner.ChangeEnableWallAttackWholeGame(-7);
    m.owner.album_sales_modifier = 67;
    m.owner.on_district = {{101, {{102, 2}, {103, 4}}}, {104, {}}};
    m.owner.peak_units = 99;
    m.owner.base_promotions = {{1, 0, 3}};
    m.owner.formation_strength[1][1] = 21;
    m.owner.formation_strength[0][0] = -2;
    std::stringstream data;
    using Part = init::PlayerPart;
    auto write = [](Part part, auto& out, const auto&) {
        check(part != Part::units, "unit binding must own write");
        Write(out, part);
        return true;
    };
    auto read = [](Part part, auto& input, auto&) {
        check(part != Part::units && part == next<Part>(input), "unit binding must own read");
        return true;
    };
    source.player_stream.WritePlayer(data, source.parent, source.records, write);
    target.player_stream.ReadPlayer(data, target.parent, target.records, read);
    auto& t = target.owner;
    const auto& q = target.production;
    const auto& n = target.manager;
    const auto& e = q.entries[1];
    auto* b = t.FindByID(a.id);
    const auto order = activation.UnitOrder();
    check(target.parent.GetUnits() == &t && target.parent.GetFormations() == &t.movement.formations &&
          order.size() == 1 && order.front() == a.id && activation.manager.player.units.at(a.id).remaining_q8 == 211,
          "loaded roster shared with player, movement and activation");
    check(data.peek() == EOF && b && b->type == warrior &&
          t.movement.GetFormation(b->id) && t.movement.GetFormation(b->id)->id == group.id && b->health.formation_adjustment == 21 &&
          t.GetModifiedArmyCorpsStrength(false, false) == -2 && t.GetPeakUnits() == 99,
          "nested player restores roster after formations, reapplies formation modifiers");
    check(e.cost == 24 && e.multiplier_q8 == -123 && e.resource_cost == 9 && q.IsBuildDisabled(1) &&
          e.extra_copies == 7 && q.banned == p.banned && q.favored == p.favored &&
          q.favored_modifier_q8 == 37 && q.free_passes == p.free_passes && q.unlock_civics == p.unlock_civics &&
          q.unlock_techs == p.unlock_techs && t.GetBuildUnit(0) == -1 && t.GetBuildUnit(1) == 1,
          "production, unlocks and rebuilt training table");
    check(n.no_settling && !n.no_foreign_heal && n.no_neutral_heal && t.healing.IsNoNeutralHeal() && n.embark_passes == m.embark_passes &&
          t.on_district == m.owner.on_district && n.extra_build == 3 && n.extra_spread == -9 &&
          n.extra_build_by_type == m.extra_build_by_type && n.embarked_modifier == 5 &&
          n.upgrade_on_conquest == 2 && n.upgrade_cost_q8 == -11 && n.wall_attack == -7 && t.wall_attack == -7 &&
          t.album_sales_modifier == 67 && n.fuel_demands == m.fuel_demands &&
          n.wall_attack_by_class == m.wall_attack_by_class, "manager and owner state");
    check(target.pool.selections == source.pool.selections && target.pool.proposed == source.pool.proposed &&
          target.pool.unlimited == source.pool.unlimited && t.HasBasePromotion(1, 0) &&
          t.base_promotions[0].count == 3, "loaded promotion pools");
    std::ostringstream saved;
    target.player_stream.WritePlayer(saved, target.parent, target.records, write);
    check(saved.str() == data.str(), "nested player byte round trip");
    TurnUnit turn{target.moving(*b), b->health, b->operations};
    RebaseMember carrier{turn, nullptr, 3, b};
    check(carrier.GetAirSlots() == 5 && t.movement.HasEmbarkUnitPass(warrior) &&
          slots->Remove(b) && carrier.GetAirSlots() == 3 && pass->Remove(&target.parent) &&
          !t.movement.HasEmbarkUnitPass(warrior) && n.embark_passes == std::vector<Id>{apostle},
          "rebasing and movement use the restored modifiers, including removal");
    auto* formation = t.movement.formations.Find(group.id);
    b->health.damage = 45;
    std::istringstream replay(saved.str());
    target.player_stream.ReadPlayer(replay, target.parent, target.records, read);
    check(t.FindByID(a.id) == b && !b->health.damage && t.movement.GetFormation(b->id) == formation &&
          activation.UnitOrder().front() == a.id, "nested player reload retains unit and formation views");

    std::stringstream body;
    source.list.Write(body);
    Roster missing;
    missing.grants.types[1].hash = 0x33333333;
    bool discarded = false;
    missing.list.discard = [&](auto& u) {
        check(u.id == a.id && u.type == -1 && missing.owner.GetBuildUnit(0) == -1 &&
              missing.owner.FindByID(u.id) == &u, "invalid definitions pruned after training");
        missing.spies.Discard(u);
        missing.experience.erase(&u);
        missing.flags.erase(&u);
        discarded = true;
    };
    missing.list.Read(body);
    check(discarded && missing.owner.units.empty() && missing.owner.movement.units.empty() &&
          missing.owner.AddUnitSlot()->id == 0x10001 && missing.owner.GetPeakUnits() == 99,
          "prune both views without gameplay removal");
    Roster bad;
    bad.records.unit_stream = &source.list;
    bool rejected = false;
    try { bad.player_stream.WritePlayer(saved, bad.parent, bad.records, write); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "different formation roster rejected");
    source.unchanged_rng();
    target.unchanged_rng();
    missing.unchanged_rng();
    bad.unchanged_rng();
}

void roster_boundaries() {
    Roster f;
    auto& u = f.create();
    f.production.entries[1].cost = 33;
    for (Id version : {0, 1, 3, 21, 23}) {
        std::stringstream input;
        put(input, version);
        bool rejected = false;
        try { f.list.Read(input); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected && input.tellg() == 4 && f.owner.FindByID(1) == &u &&
              f.production.entries[1].cost == 33, "unsupported unit manager version leaves roster intact");
    }
    Roster empty;
    empty.production.free_passes = {1};
    std::stringstream bad;
    put(bad, 22);
    empty.list.WriteContainer(bad);
    put(bad, 0, 0, 0, 0, 0, false, false, false, 0, 0x80000000u);
    bool rejected = false;
    try { empty.list.Read(bad); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && bad.tellg() == std::streamoff(bad.str().size()) &&
          empty.production.free_passes == std::vector<Id>{1}, "negative free pass count rejected before resize");
    std::stringstream short_body;
    put(short_body, 22);
    empty.list.WriteContainer(short_body);
    put(short_body, 0);
    rejected = false;
    try { empty.list.Read(short_body); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected, "short player unit array");
    empty.manager.fuel_demands.clear();
    rejected = false;
    try { empty.list.Write(bad); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "mismatched resource array");
    empty.unchanged_rng();
    f.unchanged_rng();
}

void captured(bool roster) {
    auto& in = std::cin;
    const auto owner = next(in);
    struct Expected {
        Hash id;
        Id index;
        Hash hash;
        Id domain;
        Hash formation;
        Id moves, charges, higher_visibility;
        Hash queued, movement_property;
    };
    const auto count = roster ? next<Hash>(in) : 1u;
    const auto serial = roster ? next<Hash>(in) : 0u;
    std::map<Hash, Expected, init::SlotOrder> units;
    for (Hash i = 0; i < count; ++i) {
        Expected entry{next<Hash>(in), next(in), next<Hash>(in), next(in), next<Hash>(in),
                       next(in), next(in), next(in), next<Hash>(in), next<Hash>(in)};
        units.emplace(entry.id, entry);
    }
    auto rows = [&]() {
        std::vector<Hash> result;
        for (auto n = next<Hash>(in); n; --n) result.push_back(next<Hash>(in));
        return result;
    };
    init::UnitStreamTypes types;
    types.abilities = rows();
    types.terrain = rows();
    types.features = rows();
    types.person_classes = rows();
    types.promotions = rows();
    types.yields = rows();
    types.districts = rows();
    types.improvements = rows();
    std::vector<GameCore::Definition::UnitOperation> entries;
    for (auto h : rows()) entries.push_back({h});
    UnitOperations::Definitions definitions{entries};
    UnitOperations::Registry registry{definitions};
    for (auto entry : entries) {
        if (entry.hash == ops::move_to_hash) GameCore::Unit::Operations::MoveTo::Register(registry);
        else registry.Register(std::make_unique<GameCore::Unit::Operations::BaseHandler>(entry.hash));
    }

    Fixture f;
    auto& grants = f.grants;
    grants.operation_definitions = &definitions;
    std::vector<Hash> civics, technologies, resources;
    if (roster) {
        const auto hashes = rows();
        grants.types.resize(hashes.size());
        for (std::size_t i = 0; i < hashes.size(); ++i) grants.types[i].hash = hashes[i];
        types.promotion_classes = rows();
        civics = rows();
        technologies = rows();
        resources = rows();
    }
    grants.terrain_count = types.terrain.size();
    grants.feature_count = types.features.size();
    grants.person_class_count = types.person_classes.size();
    grants.abilities.resize(types.abilities.size());
    grants.experience = [&](Unit& unit) -> GameCore::Unit::Experience& { return f.xp(unit); };
    auto& player = grants.State(owner);
    for (auto& [id, e] : units) {
        if (roster) check(grants.types.at(e.index).hash == e.hash, "unit definition table order");
        else {
            grants.types.resize(e.index + 1);
            grants.types[e.index].hash = e.hash;
        }
        grants.types[e.index].domain = e.domain;
        if (e.formation != init::none) player.movement.formations.CreateAt(e.formation)->id = e.formation;
    }
    Stream codec{grants, registry, types};
    codec.experience = [&](const Unit& u) -> const GameCore::Unit::Experience& { return f.xp(*player.FindByID(u.id)); };
    std::istringstream body(std::string(std::istreambuf_iterator<char>{in}, {}));
    std::ostringstream result;
    Spies spies{{definitions, {}}};
    spies.Bind(codec, f);
    if (roster) {
        PlayerUnitProduction production;
        std::vector<TrainingDefinition> definitions(grants.types.size());
        UnitTraining training{definitions, production, nullptr};
        init::UnitManager manager{player, training, f.pool};
        TrainingTraits traits{init::major};
        init::PlayerUnitStream list{codec, manager, traits, civics, technologies, resources};
        list.Read(body);
        check(player.units.Slots().Generation() == serial, "archived unit generation");
        list.Write(result);
        for (const auto& [id, e] : units)
            check(player.units.at(id).operations.queue.size() == e.queued, "archived orders on first load");
        std::istringstream replay(body.str());
        list.Read(replay);
        check(replay.peek() == EOF && player.units.Slots().Generation() == serial, "archived roster reload extent");
    } else {
        auto& u = *player.CreateAt(units.begin()->first);
        codec.Read(body, u, f.moving(u));
        codec.Write(result, u, f.moving(u));
    }
    check(body.peek() == EOF && player.GetCount() == count, "archived roster extent");
    for (const auto& [id, e] : units) {
        auto& u = player.units.at(id);
        auto& m = f.moving(u);
        check(m.owner == owner && u.type == e.index && m.domain == e.domain &&
              m.formation.value_or(init::none) == e.formation && m.remaining_q8 == e.moves &&
              u.build_charges == e.charges && u.operations.queue.size() == e.queued * (roster ? 2u : 1u),
              "archived unit fields and appended orders after roster reload");
        const auto& spy = codec.espionage(u);
        check(u.GetCombatModifiers().GetHigherDiploVizCombatModifier() == e.higher_visibility &&
              spy.bonuses.empty() && spy.reductions.empty() && u.operations.espionage_operation == -1 &&
              u.attributes.empty() && u.attribute_arrays.empty(), "archived combat, espionage and attributes");
        check(m.movement_plot == (e.movement_property ? std::optional<Id>{-1} : std::nullopt),
              "archived movement property");
    }
    std::cout << result.str();
    f.unchanged_rng();
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--captured") captured(false);
        else if (argc == 2 && std::string_view(argv[1]) == "--captured-player") captured(true);
        else {
            check_modifiers();
            combat_stream();
            espionage_stream();
            attribute_stream();
            rock_band();
            progression();
            ownership();
            live_stream();
            old_units();
            scalar_properties();
            construct_unit();
            allocate_unit();
            slot_operations();
            promotion_records();
            slot_stream();
            validate_unit_references();
            release_unit();
            reload_units();
            player_units();
            roster_boundaries();
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
