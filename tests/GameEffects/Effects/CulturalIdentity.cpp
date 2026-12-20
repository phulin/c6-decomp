#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GrowthProductFixture.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "PlayerAmountEffectFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Identity;
using Simulation::Test::CreateGrowthProduct;
using namespace GameEffects::Effects;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    Simulation::City home{3, 0}, away{4, 0};
    GameCore::City::CulturalIdentity a{home, 0, {20, 12}, 0}, b{away, 1, {25, 12}, 1};
    GameCore::Player::CulturalIdentity players[3]{{0}, {1}, {62}};
    Fixture() {
        players[0].met = {1};
        players[1].met = {0};
        players[2].major = false;
        players[2].free_cities = true;
    }
    const GameCore::City::CulturalIdentity* cities[2]{&a, &b};
    Context w{.map = &map, .alive = players, .cities = cities};
};

void TestOrigin() {
    Fixture f;
    Simulation::Test::PlayerAmountFixture live;
    live.transfers.loyalty.assign(std::begin(f.players), std::end(f.players));
    f.w.alive = live.transfers.loyalty;
    auto& p = live.transfers.loyalty.front();
    auto radius = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>(live, "-1.00390625");
    check(radius->Apply(live.recipient, 0) && p.GetCapitalPressureRadius(f.w.rules) == 8 &&
          radius->Remove(live.recipient, 0) && p.ExtraCapitalPressureRadius() == 0, "signed whole capital radius");
    auto trade = CreateGrowthProduct<AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>(live, {{"Amount", "-0.50390625"}});
    f.a.outgoing_destinations = {0, 1, 0};
    check(trade->Apply(live.recipient, 0) && trade->Apply(live.recipient, 0) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -516 && trade->Remove(live.recipient, 0) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -258, "fractional trade stacks per route");
    live.definition->arguments.clear();
    check(trade->Initialize(live.params) && trade->Apply(live.recipient, 0) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -258, "missing Amount overwrites previous value");
    auto law = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>(live, "1.99609375");
    f.a.occupied = true;
    f.a.districts = {{true, true}};
    check(law->Apply(live.recipient, 0) && f.a.GetIdentityPerTurnFromMartialLaw(f.w) == 9 * 256 &&
          law->Remove(live.recipient, 0) && !p.GetMartialLawModifier(), "garrison reads integer martial law modifier");
}

void TestRewards() {
    Simulation::Test::PlayerAmountFixture live;
    live.transfers.loyalty = {{0}};
    auto& p = live.transfers.loyalty.front();
    auto local = CreateGrowthProduct<AdjustPlayerPostCombatLoyalty>(live, {{"Amount", "1.99609375"}});
    auto foreign = CreateGrowthProduct<AdjustPlayerPostCombatLoyalty>(
        live, {{"Amount", "-1.00390625"}, {"AffectLocal", "false"}, {"AdditionalGoldenAge", "3.00390625"}});
    check(local->Apply(live.recipient, 0) && foreign->Apply(live.recipient, 0) &&
          p.GetPostCombatLocalLoyalty() == 1 && p.GetPostCombatForeignLoyalty() == -2 && p.GetAdditionalGoldenAgePostCombatLoyalty() == 3,
          "default local, independent foreign, shared golden bonus");
    live.definition->arguments = {{"AdditionalGoldenAge", "-0.00390625"}};
    check(local->Initialize(live.params) && local->Apply(live.recipient, 0) && p.GetAdditionalGoldenAgePostCombatLoyalty() == 2 &&
          foreign->Remove(live.recipient, 0) && p.GetPostCombatForeignLoyalty() == 0 && p.GetAdditionalGoldenAgePostCombatLoyalty() == -1 &&
          local->Remove(live.recipient, 0) && p.GetAdditionalGoldenAgePostCombatLoyalty() == 0 && p.GetPostCombatLocalLoyalty() == 1,
          "golden amount also changes with zero base");
    auto pillage = CreateGrowthProduct<AdjustPlayerPostPillageLoyalty>(live, {{"Amount", "1.99609375"}});
    live.definition->arguments = {{"Amount", "-0.00390625"}, {"AffectLocal", "false"}};
    check(pillage->Apply(live.recipient, 0) && p.GetPostPillageLocalLoyalty() == 1 &&
          pillage->Remove(live.recipient, 0) && p.GetPostPillageLocalLoyalty() == 0 && pillage->Initialize(live.params) &&
          pillage->Apply(live.recipient, 0) && p.GetPostPillageForeignLoyalty() == -1 && pillage->Remove(live.recipient, 0) &&
          p.GetPostPillageForeignLoyalty() == 0 && p.GetPostCombatLocalLoyalty() == 1, "pillage local and foreign deltas");
}

void TestTransferFlags() {
    Fixture f;
    Simulation::Test::PlayerAmountFixture live;
    live.transfers.loyalty.assign(std::begin(f.players), std::end(f.players));
    f.w.alive = live.transfers.loyalty;
    auto& p = live.transfers.loyalty.front();
    using Skip = GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier;
    auto disable = Simulation::Test::CreateAmount<Skip>(live, nullptr);
    auto enable = Simulation::Test::CreateAmount<Skip>(live, "true", "Skip");
    check(disable->Apply(live.recipient, 0) && p.SkipFreeCityCount() == -1 &&
          f.b.GetPotentialTransferPlayer(f.w) == 62, "missing Skip subtracts one");
    check(enable->Apply(live.recipient, 0) && !p.GetSkipFreeCityStep() &&
          enable->Apply(live.recipient, 1) && f.b.GetPotentialTransferPlayer(f.w) == 0 &&
          enable->Remove(live.recipient, 1) && f.b.GetPotentialTransferPlayer(f.w) == 62 &&
          enable->Remove(live.recipient, 0) && disable->Remove(live.recipient, 0) &&
          !p.SkipFreeCityCount(), "counter must be strictly positive");
    auto coast = CreateGrowthProduct<AdjustPlayerAlwaysLoyalCoastalHomeContinent>(live, {});
    p.home_continent = f.a.continent = 3;
    f.a.coastal = true;
    check(coast->Apply(live.recipient, 0) && coast->Apply(live.recipient, 0) && coast->Remove(live.recipient, 0) &&
          f.a.IsAlwaysFullyLoyal(f.w), "coastal effects stack");
    f.a.continent = 4;
    check(!f.a.IsAlwaysFullyLoyal(f.w) && coast->Remove(live.recipient, 0) && !p.IsAlwaysLoyalCoastalHomeContinent(),
          "continent restriction and final removal");
}

void TestCollections() {
    Fixture f;
    Simulation::Test::PlayerAmountFixture live;
    live.transfers.loyalty.assign(std::begin(f.players), std::end(f.players));
    f.w.alive = live.transfers.loyalty;
    Simulation::CityTransfer::Player owner{live.transfers, 1};
    Simulation::CityTransfer::Roster roster{owner};
    live.game.player_to_index[1] = live.game.player_to_id[1] = live.game.players[1].id = 1;
    live.processor.players[1].valid = true;
    auto other = live.objects.MakeObject(live.game.GetPlayer(1));
    auto& p = live.transfers.loyalty.at(1);
    f.b.great_works = 3;
    f.b.wonders = 2;
    auto works = CreateGrowthProduct<AdjustIdentityPerTurnFromNearbyGreatWorks>(live, {{"Amount", "0.14453125"}});
    check(!works->Apply(other, 0) && !p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw && !p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw,
          "neither work destination enabled by default");
    live.definition->arguments = {{"Amount", "0.14453125"}, {"DomesticCities", "true"}, {"ForeignCities", "true"}};
    check(works->Initialize(live.params) && !works->Apply(other, 0) && p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw == 37 &&
          f.a.GetIdentityPerTurnFromNearbyGreatWorks(f.w, 1) == 111 &&
          !works->Remove(other, 0) && !p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw && !p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw,
          "work apply and inverse both mutate and return false");
    live.definition->arguments = {{"Amount", "-0.5"}, {"ForeignCities", "true"}};
    check(works->Initialize(live.params) && !works->Apply(other, 0) &&
          p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw == -128 && !p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw, "foreign works only");
    auto wonders = CreateGrowthProduct<AdjustIdentityPerTurnFromNearbyWonders>(
        live, {{"Amount", "0.50390625"}, {"DomesticCities", "true"}});
    check(!wonders->Apply(other, 0) && !p.GetForeignIdentityPerTurnFromNearbyWonders().raw &&
          p.GetDomesticIdentityPerTurnFromNearbyWonders().raw == 129 && !wonders->Remove(other, 0) && !p.GetDomesticIdentityPerTurnFromNearbyWonders().raw,
          "domestic wonders only");
    live.definition->arguments.push_back({"ForeignCities", "true"});
    check(wonders->Initialize(live.params) && !wonders->Apply(other, 0) &&
          f.a.GetIdentityPerTurnFromNearbyWonders(f.w, 1) == 258 &&
          f.a.CalculateLoyaltyPerTurn(f.w) == 1280 + 384 - 258 && !wonders->Remove(other, 0) &&
          !p.GetDomesticIdentityPerTurnFromNearbyWonders().raw && !p.GetForeignIdentityPerTurnFromNearbyWonders().raw, "wonder and work rates remain independent");
    live.city.city.population = 4;
    auto& identity = live.city.identity;
    identity.great_works = 3;
    auto citizens = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>(
        live, "2.00390625");
    check(ApplyAmount(live, citizens, "m_kCulture") &&
          identity.GetIdentityPressureFromPopulation(f.w, identity.location) == 10 * 256 &&
          RemoveAmount(live, citizens, "m_kCulture") && !identity.GetLoyaltyFromGreatWorksCitizen(),
          "two additional citizens per work");
}

void TestCityModifiers() {
    Fixture f;
    Simulation::Test::CityProductionFixture live;
    live.city.districts.Initialize(live.city, live.cities);
    live.cities.identities = &f.w;
    auto& city = live.city.identity;
    f.players[0].capital = &city;
    auto dirty = [&](const char* name) -> bool& {
        auto& fields = city.archive.variables;
        auto field = std::ranges::find(fields, name, &FAutoArchive::Variable::name);
        check(field != fields.end(), "identity field bound");
        return field->dirty;
    };
    auto& citizenDirty = dirty("m_xExtraIdentityPerTurnPerCitizen");
    auto& rateDirty = dirty("m_xIdentityPerTurnFromModifiers");
    auto citizen = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityIdentityPerCitizen>(live, "0.50390625");
    citizenDirty = rateDirty = false;
    check(citizen->Apply(live.subject, 1) && citizenDirty && !rateDirty &&
          city.GetIdentityPerTurnPerCitizen(f.w) == 385, "fractional per citizen");
    citizenDirty = false;
    check(citizen->Remove(live.subject, 1) && citizenDirty && !city.extra_citizen_q8, "reverse fractional citizen amount");
    auto modifier = CreateGrowthProduct<AdjustCityIdentityPressure>(live, {{"Amount", "-0.00390625"}});
    auto age = CreateGrowthProduct<AdjustCityIdentityPressureFromAges>(live, {{"Amount", "2.00390625"}});
    check(modifier->Apply(live.subject, 0) && age->Apply(live.subject, 0) &&
          city.GetIdentityPressureFromModifiers(1) == -256 && city.GetIdentityPressureFromAges(1) == 512 &&
          modifier->Remove(live.subject, 0) && age->Remove(live.subject, 0) && !city.pressure_modifier_q8 && !city.age_q8,
          "whole numbers converted back to Q8 before changing pressure");
    std::vector<Int> changes;
    f.w.event = [&](const auto& c, std::uint32_t id, auto trend) {
        check(&c == &city && id == 0x312df0f6 && trend == 0 && rateDirty, "event sees archived change and trend");
        rateDirty = false;
        changes.push_back(c.per_turn_q8);
    };
    using Rate = GameEffects::Effects::AdjustCityIdentityPerTurn;
    auto rate = Simulation::Test::CreateAmount<Rate>(live, "-1.00390625");
    auto zero = Simulation::Test::CreateAmount<Rate>(live, nullptr);
    check(rate->SupportsRemove() && rate->Apply(live.subject, 2) && zero->Apply(live.subject, 3) &&
          zero->Remove(live.subject, 3) && rate->Remove(live.subject, 2) &&
          changes == std::vector<Int>{-512, -512, -512, 0}, "signed floor and zero deltas both report");
}

void TestLoyalty() {
    Fixture f;
    auto& city = f.a;
    city.loyalty_q8 = 50 * 256;
    Simulation::Test::CityProductionFixture live;
    live.cities.Initialize(live.city, {});
    live.cities.identities = &f.w;
    auto& identity = live.city.identity;
    identity.location = city.location;
    live.city.city.population = f.home.population;
    identity.loyalty_q8 = city.loyalty_q8;
    f.cities[0] = &identity;
    using Loyal = GameEffects::Effects::AdjustCityAlwaysLoyal;
    auto flag = Simulation::Test::CreateAmount<Loyal>(live, "true", "AlwaysLoyal");
    auto zero = Simulation::Test::CreateAmount<Loyal>(live, nullptr);
    auto& fields = identity.archive.variables;
    auto field = std::ranges::find(fields, "m_iAlwaysLoyalFlagCount", &FAutoArchive::Variable::name);
    check(field != fields.end(), "loyalty counter is archived");
    field->dirty = false;
    check(zero->Apply(live.subject, 0) && field->dirty && !identity.always_loyal &&
          identity.trend == Trend::rising && identity.turns == 10, "zero flag delta still updates forecast");
    check(flag->Apply(live.subject, 0) && flag->Apply(live.subject, 1) && identity.always_loyal == 2 &&
          flag->Remove(live.subject, 1) && identity.trend == Trend::steady && identity.turns == -1 &&
          identity.loyalty_q8 == 50 * 256 && flag->Remove(live.subject, 0) &&
          identity.trend == Trend::rising, "flag changes trend immediately without refilling");
    identity.trend = Trend::steady;
    check(zero->Remove(live.subject, 0) && identity.trend == Trend::rising && !identity.always_loyal,
          "false flag removal recomputes without changing count");
    auto grant = CreateGrowthProduct<GrantCityLoyalty>(live, {{"Amount", "0.50390625"}});
    Int signals = 0;
    f.w.signal = [&](const auto&) { ++signals; };
    check(!grant->Apply(live.subject, 0) && identity.GetLoyalty() == 50 * 256 + 129 &&
          identity.GetLastLoyaltyChnage() == 129 && !grant->SupportsRemove() && !grant->Remove(live.subject, 0) &&
          identity.GetLoyalty() == 50 * 256 + 129 && signals == 1, "one-shot fractional loyalty grant");
    live.definition->arguments.clear();
    check(grant->Initialize(live.params) && !grant->Apply(live.subject, 0) && signals == 1, "zero grant leaves state alone");
    live.definition->arguments = {{"Amount", "-51"}};
    check(grant->Initialize(live.params) && !grant->Apply(live.subject, 0) && signals == 2 &&
          identity.GetLoyalty() == 0 && identity.GetTransferPlayer() == 62, "negative grant queues transfer");
}
}  // namespace

int main() {
    try {
        TestOrigin();
        TestRewards();
        TestTransferFlags();
        TestCollections();
        TestCityModifiers();
        TestLoyalty();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}
