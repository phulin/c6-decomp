#include "c6/player_effects/player_bonuses.hpp"
#include "c6/found_city/found_city.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::player_effects;
using List = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void lifecycle() {
    Player owner;
    owner.id = 6;
    Bonuses b{owner};
    const Hash keys[]{0x10001, 0x20002, 0x10001};
    b.flat = {{33, 123}};
    b.great_person_favor = 9;
    b.Initialize(keys);
    check(b.archive_id == 0x130006 && b.flat.size() == 3 && b.GetIndex(keys[0]) == 0 &&
          b.flat.back().hash == keys[0] && !b.GetFlatBonus(0) && b.great_person_favor == 9,
          "nonscratch nonparticipant keeps a component ID and every definition row");
    b.ChangeFlatBonus(1, 4);
    b.Uninitialize();
    check(b.archive_id == UINT32_MAX && b.GetFlatBonus(1) == 4, "teardown only clears archive id");
    b.Reset(std::span(keys).first(2));
    check(b.flat.size() == 2 && b.GetIndex(keys[1]) == 1 && !b.GetFlatBonus(1), "reset amounts");
    owner.scratch = true;
    b.Initialize({});
    check(b.archive_id == UINT32_MAX && b.flat.empty(), "scratch bonus reset");
}

void flat_bonus() {
    Player owner;
    Bonuses b{owner};
    policies::Rules rules;
    policies::PlayerPolicies policies{rules};
    b.policies = &policies;
    const auto key = initialization::MakeHash("BONUS_TEST");
    b.flat = {{0x7000, 9}, {key, 0}, {7, 4}};
    check(b.GetTypeIndex(0) == 0 && b.GetTypeIndex(key) == 1 &&
          b.GetIndex(7) == -1 && b.GetIndex(0x8000) == -1, "direct and hashed bonus lookup");
    AdjustFlatBonus effect;
    check(effect.Initialize() && effect.bonus == initialization::MakeHash("") && effect.amount == 0 &&
          effect.Initialize(-257, "BONUS_TEST") && effect.bonus == key && effect.amount == -2 &&
          effect.Apply(b) && b.GetFlatBonus(1) == -2 && b.GetTotalBonus(key) == -2, "negative flat bonus");
    policies.anarchy_end = 0;
    check(!b.GetFlatBonus(0) && !b.GetTotalBonus(key) && effect.Remove(b) && effect.Apply(b),
          "anarchy suppresses reads and allows changes");
    b.ChangeFlatBonus(1, 3);
    policies.anarchy_end = -1;
    check(b.GetTotalBonus(key) == 1 && effect.Remove(b) && b.GetFlatBonus(key) == 3,
          "flat bonus survives anarchy");
    b.ChangeFlatBonus(2, INT32_MAX);
    check(b.GetFlatBonus(2) == INT32_MIN + 3 && effect.Initialize(512, "MISSING") &&
          effect.Apply(b) && effect.Remove(b) && !b.GetFlatBonus(effect.bonus) &&
          b.GetFlatBonus(0) == 9, "wrap and missing bonus");
}

void amounts() {
    Player p;
    Bonuses b{p};
    AdjustPlayerCityTiles tiles;
    check(tiles.Initialize({.amount_q8 = 511}) && tiles.Apply(b) &&
          b.GetNumberOfModifiedCityTiles() == 1 && tiles.Remove(b), "tiles round down");
    b.ChangeNumberOfModifiedCityTiles(INT32_MAX);
    b.ChangeNumberOfModifiedCityTiles(1);
    check(b.GetNumberOfModifiedCityTiles() == INT32_MIN, "tile modifier wraps");
    AdjustUnitPillageDistrictModifier district;
    AdjustUnitPillageImprovementModifier improvement;
    auto context = std::make_shared<Id>(7);
    for (auto [amount, expected] : {std::pair{-1,-200}, {0,-100}, {1,0}, {2,100}, {9,800}, {10,10}, {23,23}}) {
        BonusArguments args{.amount_q8 = amount * 256 + 55, .context = context};
        check(district.Initialize(args) && district.context == context &&
              improvement.Initialize(args) && district.Apply(b) && improvement.Apply(b) &&
              b.GetPillageDistrictModifiers() == expected && b.GetPillageImprovementModifiers() == expected,
              "pillage multiplier versus percentage boundary");
        check(district.Remove(b) && improvement.Remove(b) && !b.GetPillageDistrictModifiers() &&
              !b.GetPillageImprovementModifiers(), "pillage reversal");
    }
    b.ChangePillageDistrictModifiers(-8);
    b.ChangePillageImprovementModifiers(12);
    check(b.GetPillageDistrictModifiers() == -8 && b.GetPillageImprovementModifiers() == 12,
          "independent plunder counters");
    AdjustPlayerHealingFromDispersal heal;
    b.ChangeHealingFromDispersal(1);
    check(heal.Initialize({.amount_q8 = 3 * 256}) && !heal.Apply(b) &&
          p.modifiers.healing_from_dispersal == 4 && heal.Remove(b) &&
          p.modifiers.healing_from_dispersal == 1, "healing applies despite false return");
    AdjustUnitIgnoreStrategicResourceLevied ignore;
    b.ChangeIgnoreStrategicResourceLevied(1);
    check(ignore.Initialize({}) && ignore.Apply(b) && !b.GetIgnoreStrategicResourceLevied() &&
          ignore.Remove(b) && b.GetIgnoreStrategicResourceLevied() &&
          ignore.Initialize({.ignore = true}) && ignore.Apply(b) &&
          p.modifiers.ignore_strategic_resource_levied == 2 && ignore.Remove(b), "levied counter");
    GrantCombatAdjacency adjacency;
    b.SetCombatAdjacency(true);
    check(adjacency.Initialize({}) && adjacency.Apply(b) && !p.military_combat_adjacency &&
          adjacency.Initialize({.enable = true}) && adjacency.Apply(b) && !adjacency.SupportsRemove() &&
          !adjacency.Remove(b) && p.military_combat_adjacency, "non-removable adjacency");
}

void assignments() {
    Player p;
    Bonuses b{p};
    b.SetMoveCapitalDistrict(2);
    b.SetMoveCapitalProject(8);
    AdjustPlayerCapital capital;
    check(capital.Initialize({.project = 7}) && capital.Apply(b) && b.GetMoveCapitalProject() == 7 &&
          b.GetMoveCapitalDistict() == 2 && capital.Remove(b) && b.GetMoveCapitalProject() == -1 &&
          b.GetMoveCapitalDistict() == 2, "skip missing district and clear only project");
    check(capital.Initialize({.district = 3, .project = 6}) && capital.Apply(b) &&
          b.GetMoveCapitalDistict() == 3 && b.GetMoveCapitalProject() == 6 && capital.Remove(b) &&
          b.GetMoveCapitalDistict() == -1 && b.GetMoveCapitalProject() == -1, "clear both");
    AdjustDistrictAddNavalUnit naval;
    check(naval.Initialize({.district = 4}) && naval.SupportsRemove() && naval.Apply(b),
          "district list grant");
    b.SetDistrictAddNavalUnits(5);
    b.RemoveDistrictAddNavalUnits(6);
    check(b.GetDistrictAddNavalUnitsArray() == List{4,5} && naval.Remove(b) &&
          b.GetDistrictAddNavalUnits(4) && !b.GetDistrictAddNavalUnits(5), "naval removal pops tail");
    AdjustSettledForeignContinentUnitClass foreign;
    check(foreign.Initialize({.promotion_class = 3}) && foreign.SupportsRemove() && foreign.Apply(b),
          "unit class grant");
    b.SetFoundForeignContinentCityAddUnitClasses(7);
    b.RemoveFoundForeignContinentCityAddUnitClasses(9);
    check(b.GetFoundForeignContinentCityAddUnitClasses() == List{3,7} && foreign.Remove(b) &&
          b.GetFoundForeignContinentCityAddUnitClasses() == List{3}, "foreign unit removal pops tail");
}

void handlers() {
    Player p;
    p.id = 8;
    Bonuses b{p};
    found_city::Player cities;
    cities.home_continent = 2;
    score::Player trade;
    trade.id = p.id;
    Treasury treasury{p.id};
    congress::Player congress;
    congress.id = p.id;
    stats::Stats stats{treasury, congress};
    stats::UnitDefinition units[]{{2, 4}, {2, 4}, {0, 5}};
    units[0].combat = 8;
    units[1].combat = 15;
    stats.definitions = units;
    research::GameTechs techs;
    civics::GameCulture culture;
    stats::Training training{techs, culture, [](Id) { return true; }};
    PlayerEvents events{b, cities, trade, stats, training, Economic{150}};
    List trace;
    CitySite city{8, 17, {3,4}};
    events.world_builder_active = [&] {
        trace.push_back(21);
        return trace.size() == 1;
    };
    events.OnCityDestroyed(&city);
    events.CityDestroyed(4, nullptr);
    check(trace == List{21,21}, "city destruction probes editor even for null city");
    trace.clear();
    GrantInfluenceTokenLevyMilitary levy;
    b.ChangeModifiedLevyTokens(1);
    check(levy.Initialize({.amount_q8 = 512}) && !levy.Apply(b) && p.modifiers.levy_tokens == 3 &&
          !levy.SupportsRemove() && !levy.Remove(b), "levy grant returns false after mutation");
    events.give_token = [&](Id id) {
        trace.push_back(id);
        if (trace.size() == 1) b.ChangeModifiedLevyTokens(-1);
    };
    events.OnPlayerLevyMilitary(7, 3);
    events.OnPlayerLevyMilitary(8, 5);
    check(trace == List{5,5}, "each token rechecks current count");
    trace.clear();
    GoldenAgeTradeRouteCapacity golden;
    FoundForeignContinentCityTradeRouteCapacity abroad;
    check(golden.Initialize({.amount_q8 = 512}) && golden.SupportsRemove() && golden.Apply(b) &&
          abroad.Initialize({.amount_q8 = 768}) && abroad.SupportsRemove() && abroad.Apply(b),
          "trade capacity grants");
    trade.report_capacity = [&](Id id) { trace.push_back(id); };
    events.OnPlayerGoldenAgeChanged(8, false);
    events.OnPlayerGoldenAgeChanged(7, true);
    events.OnPlayerGoldenAgeChanged(8, true);
    check(trade.outgoing_route_capacity == 2 && trace == List{8}, "owner starts golden age");
    check(events.GetHomeContinent() == 2 && events.GetCapitalContinent() == 2, "capital continent");
    b.SetFoundForeignContinentCityAddUnitClasses(4);
    b.SetFoundForeignContinentCityAddUnitClasses(3);
    events.create_unit = [&](Id id, Id type, PlotCoord location, Id formation, bool flag) {
        check(id == city.city && location == city.location && !formation && !flag, "creation arguments");
        trace.push_back(type);
        p.foreign_continent_units.clear();
    };
    events.OnCityFoundedNewContinent(nullptr, 6);
    events.OnCityFoundedNewContinent(&city, 2);
    city.owner = 1;
    events.OnCityFoundedNewContinent(&city, 6);
    city.owner = 8;
    events.OnCityFoundedNewContinent(&city, 6);
    check(trace == List{8,8,1,-1} && trade.outgoing_route_capacity == 5,
          "trade then snapshot of unit classes including missing best type");
    trace.clear();
    check(golden.Remove(b) && abroad.Remove(b), "remove future route grants");
    b.ChangeGoldenAgeAddTradeRoute(-1);
    b.ChangeFoundForeignContinentCityTradeRoute(-1);
    events.OnPlayerGoldenAgeChanged(8, true);
    events.OnCityFoundedNewContinent(&city, 6);
    check(trace.empty() && trade.outgoing_route_capacity == 5, "nonpositive amounts suppressed");
    DistrictSite district{8,17,4,city.location};
    events.OnDistrictConstructed(nullptr, true);
    events.OnDistrictConstructed(&district, true);
    b.SetDistrictAddNavalUnits(4);
    b.SetDistrictAddNavalUnits(4);
    events.OnDistrictConstructed(&district, false);
    district.owner = 1;
    events.OnDistrictConstructed(&district, true);
    district.owner = 8;
    district.district = 3;
    events.OnDistrictConstructed(&district, true);
    district.district = 4;
    events.OnDistrictConstructed(&district, true);
    check(trace == List{2}, "one domain zero unit despite duplicate grants");
    AdjustPlayerGreatPersonFavorModifier favor;
    check(favor.Initialize({.amount_q8 = 1024}) && favor.SupportsRemove() && favor.Apply(b) &&
          b.GetGreatPersonFavorModifier() == 4, "favor grant");
    trace.clear();
    congress.favor_changed = [&](Id id, Id amount, Id reason) { trace = {id, amount, reason}; };
    Id other = 9;
    events.OnGreatPersonCreated(nullptr);
    events.OnGreatPersonCreated(&other);
    events.OnGreatPersonCreated(&p.id);
    check(trace == List{8,6,8} && congress.favor == 6 && congress.favor_earned == 6,
          "great person favor speed and reason");
    check(favor.Remove(b), "favor removal");
    b.ChangGreatPersonFavorModifier(-1);
    events.OnGreatPersonCreated(&p.id);
    check(congress.favor == 6 && b.GetGreatPersonFavorModifier() == -1, "nonpositive favor suppressed");
}
} // namespace

int main() try {
    lifecycle();
    flat_bonus();
    amounts();
    assignments();
    handlers();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

// XP2 test 0x2a56710 Bonuses::~Bonuses
// XP2 test 0x2a56780 Bonuses::~Bonuses
// XP2 test 0x2a567a0 Bonuses::operator=

// XP2 test 0x23cfbe0 AdjustDistrictAddNavalUnit::GetTypeName
// XP2 test 0x23cfbf0 AdjustDistrictAddNavalUnit::GetTypeInfo
// XP2 test 0x2437830 AdjustDistrictAddNavalUnit::~AdjustDistrictAddNavalUnit
// XP2 test 0x25f0000 AdjustDistrictAddNavalUnit::AdjustDistrictAddNavalUnit

// XP2 test 0x234c290 AdjustFlatBonus::GetTypeName
// XP2 test 0x234c2a0 AdjustFlatBonus::GetTypeInfo
// XP2 test 0x2431c50 AdjustFlatBonus::~AdjustFlatBonus
// XP2 test 0x2489fa0 AdjustFlatBonus::AdjustFlatBonus

// XP2 test 0x23d3180 AdjustPlayerCapital::GetTypeName
// XP2 test 0x23d3190 AdjustPlayerCapital::GetTypeInfo
// XP2 test 0x2437d60 AdjustPlayerCapital::~AdjustPlayerCapital
// XP2 test 0x25fd9d0 AdjustPlayerCapital::AdjustPlayerCapital

// XP2 test 0x234e280 AdjustPlayerCityTiles::GetTypeName
// XP2 test 0x234e290 AdjustPlayerCityTiles::GetTypeInfo
// XP2 test 0x2431fe0 AdjustPlayerCityTiles::~AdjustPlayerCityTiles
// XP2 test 0x24936c0 AdjustPlayerCityTiles::AdjustPlayerCityTiles

// XP2 test 0x23d3b50 AdjustPlayerGreatPersonFavorModifier::GetTypeName
// XP2 test 0x23d3b60 AdjustPlayerGreatPersonFavorModifier::GetTypeInfo
// XP2 test 0x2437e60 AdjustPlayerGreatPersonFavorModifier::~AdjustPlayerGreatPersonFavorModifier
// XP2 test 0x2600030 AdjustPlayerGreatPersonFavorModifier::AdjustPlayerGreatPersonFavorModifier

// XP2 test 0x23d3c60 AdjustPlayerHealingFromDispersal::GetTypeName
// XP2 test 0x23d3c70 AdjustPlayerHealingFromDispersal::GetTypeInfo
// XP2 test 0x2437e80 AdjustPlayerHealingFromDispersal::~AdjustPlayerHealingFromDispersal
// XP2 test 0x2600590 AdjustPlayerHealingFromDispersal::AdjustPlayerHealingFromDispersal

// XP2 test 0x23d6b40 AdjustSettledForeignContinentUnitClass::GetTypeName
// XP2 test 0x23d6b50 AdjustSettledForeignContinentUnitClass::GetTypeInfo
// XP2 test 0x2438300 AdjustSettledForeignContinentUnitClass::~AdjustSettledForeignContinentUnitClass
// XP2 test 0x260c7c0 AdjustSettledForeignContinentUnitClass::AdjustSettledForeignContinentUnitClass

// XP2 test 0x23d8010 AdjustUnitIgnoreStrategicResourceLevied::GetTypeName
// XP2 test 0x23d8020 AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo
// XP2 test 0x24385d0 AdjustUnitIgnoreStrategicResourceLevied::~AdjustUnitIgnoreStrategicResourceLevied
// XP2 test 0x26138a0 AdjustUnitIgnoreStrategicResourceLevied::AdjustUnitIgnoreStrategicResourceLevied

// XP2 test 0x23a96c0 AdjustUnitPillageDistrictModifier::GetTypeName
// XP2 test 0x23a96d0 AdjustUnitPillageDistrictModifier::GetTypeInfo
// XP2 test 0x24365a0 AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier
// XP2 test 0x24365d0 AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier
// XP2 test 0x2595e00 AdjustUnitPillageDistrictModifier::AdjustUnitPillageDistrictModifier

// XP2 test 0x23a9800 AdjustUnitPillageImprovementModifier::GetTypeName
// XP2 test 0x23a9810 AdjustUnitPillageImprovementModifier::GetTypeInfo
// XP2 test 0x24365f0 AdjustUnitPillageImprovementModifier::~AdjustUnitPillageImprovementModifier
// XP2 test 0x2596360 AdjustUnitPillageImprovementModifier::AdjustUnitPillageImprovementModifier

// XP2 test 0x23dc820 FoundForeignContinentCityTradeRouteCapacity::GetTypeName
// XP2 test 0x23dc830 FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo
// XP2 test 0x2438b00 FoundForeignContinentCityTradeRouteCapacity::~FoundForeignContinentCityTradeRouteCapacity
// XP2 test 0x261da60 FoundForeignContinentCityTradeRouteCapacity::FoundForeignContinentCityTradeRouteCapacity

// XP2 test 0x23dc930 GoldenAgeTradeRouteCapacity::GetTypeName
// XP2 test 0x23dc940 GoldenAgeTradeRouteCapacity::GetTypeInfo
// XP2 test 0x2438b20 GoldenAgeTradeRouteCapacity::~GoldenAgeTradeRouteCapacity
// XP2 test 0x261dfc0 GoldenAgeTradeRouteCapacity::GoldenAgeTradeRouteCapacity

// XP2 test 0x236a090 GrantCombatAdjacency::GetTypeName
// XP2 test 0x236a0a0 GrantCombatAdjacency::GetTypeInfo
// XP2 test 0x2434430 GrantCombatAdjacency::~GrantCombatAdjacency
// XP2 test 0x24e4460 GrantCombatAdjacency::GrantCombatAdjacency

// XP2 test 0x23dcdf0 GrantInfluenceTokenLevyMilitary::GetTypeName
// XP2 test 0x23dce00 GrantInfluenceTokenLevyMilitary::GetTypeInfo
// XP2 test 0x2438b80 GrantInfluenceTokenLevyMilitary::~GrantInfluenceTokenLevyMilitary
// XP2 test 0x261efc0 GrantInfluenceTokenLevyMilitary::GrantInfluenceTokenLevyMilitary
