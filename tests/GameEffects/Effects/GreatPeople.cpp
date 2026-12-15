#include "GameEffects/Effects/GreatPeople.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::GreatPeople;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

void player_effects() {
    GameCore::Game::GreatPeople game;
    game.classes.resize(2);
    Player owner{.id = 1, .alive = true, .can_earn_great_people = true};
    GameCore::Player::GreatPeoplePoints p{game, &owner};
    game.past.timeline = {{0, 1}, {1, 0}, {1, 1}};

    GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson earned;
    check(earned.Initialize() && !earned.yield && !earned.amount, "yield defaults to zero");
    check(earned.Initialize(4, 767) && earned.amount == 2 && earned.Apply(p) &&
          p.GetYieldModifierFromEarnedGreatPeople(4) == 1024 &&
          earned.Remove(p) && !p.GetYieldModifierPerEarnedGreatPerson(4), "whole percent per recipient");
    check(earned.Initialize(4, -1) && earned.Apply(p) && p.GetYieldModifierPerEarnedGreatPerson(4) == -256 &&
          earned.Remove(p) && !p.GetYieldModifierPerEarnedGreatPerson(4), "negative fraction floors");
    check(earned.Initialize(0, INT32_MIN) && earned.Apply(p) && earned.Remove(p) &&
          !p.GetYieldModifierPerEarnedGreatPerson(0), "wrapped Q8 inverse");

    GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent discount;
    check(discount.Initialize() && discount.yield == none && !discount.amount &&
          discount.Initialize(3, 125 * 256 + 4) && !discount.Apply(p) &&
          p.GetPatronageDiscountPercent(3) == 100 && !discount.Remove(p) &&
          !p.GetPatronageDiscountPercent(3), "false return despite clamped patronage changes");
    GameEffects::Effects::AdjustGreatPersonPointPercent percent;
    check(percent.Initialize() && percent.person_class == none && percent.Initialize(1, 25 * 256 + 255) &&
          !percent.Apply(p) && p.GetBonusPointsPerTurnPercent(1) == 25, "local bonus percent");
    GameEffects::Effects::AdjustGreatPersonPoints each;
    check(each.Initialize() && each.person_class == none && each.Initialize(1, 1279) &&
          !each.Apply(p) && p.GetBonusPointsPerTurn(1) == 1024 &&
          p.CalculatePointsPerTurn(1) == 1280, "apply whole points before the percentage");
    GameEffects::Effects::AdjustNoGreatPersonPoints block;
    check(block.Initialize() && block.Apply(p) && !p.IsGreatPersonClassNoPoints(none) &&
          block.Initialize(1) && block.Apply(p) && block.Apply(p) && block.Remove(p) &&
          !p.CalculatePointsPerTurn(1) && block.Remove(p) && p.CalculatePointsPerTurn(1) == 1280,
          "only remove one matching class exclusion");
    check(!percent.Remove(p) && !p.GetBonusPointsPerTurnPercent(1) &&
          !each.Remove(p) && !p.GetBonusPointsPerTurn(1), "false removal results");
    GameEffects::Effects::AdjustGreatPersonPointsRefundPercent refund;
    check(refund.Initialize(33 * 256 + 7) && !refund.Apply(p) && p.GetPointsRefundPercent() == 33 &&
          !refund.Remove(p) && !p.GetPointsRefundPercent(), "refund percent");
    Int reports = 0;
    game.report_points = [&](Int player) { check(player == 1, "free points owner"); ++reports; };
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.great_people.emplace(p, Simulation::PlotYield::YieldTypes{});
    auto free = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>(live, "-0.00390625");
    check(free->Apply(live.recipient, 0) && p.GetPointsTotal(0) == -256 && p.GetPointsTotal(1) == -256 &&
          free->Remove(live.recipient, 0) && !p.GetFreeGreatPersonPoints() && reports == 2, "free points apply to all classes");
    GameEffects::Effects::AdjustGreatPersonGuarantee guarantee;
    check(guarantee.Initialize() && guarantee.Apply(game, owner) && game.guarantees.empty() &&
          guarantee.Initialize(1, 4) && guarantee.Apply(game, owner) && !guarantee.SupportsRemove() &&
          !guarantee.Remove() && game.guarantees.size() == 1 && game.guarantees[0].player == 1 &&
          game.guarantees[0].person_class == 1 && game.guarantees[0].era == 4, "permanent class guarantee");
}

void cities() {
    Test::ConstructionFixture f;
    auto& record = f.city;
    record.yields.emplace(record.city, record.citizens, record.queue, f.yields, record.plot_state);
    auto& yields = *record.yields;
    DistrictConstruction::Placed site{f.yields, *f.p, 2};
    auto& state = site.state;
    auto& work = site.work;
    work.SetLocation(f.map, f.p->location.x, f.p->location.y);
    work.SetType(1);
    work.SetComplete(true, false, nullptr);
    District district{.type = none, .instance = &work};
    CityView view{.districts = {&district, 1}, .happiness = Happiness::Happy, .record = &record};
    GameCore::Game::GreatPeople game;
    game.classes.resize(2);
    game.district_rules = {{1, 1, 4}};
    Player owner{.id = 0, .alive = true, .can_earn_great_people = true, .cities = {&view, 1}};
    GameCore::Player::GreatPeoplePoints p{game, &owner};

    GameEffects::Effects::AdjustCityGreatPersonPointsModifier percent;
    check(percent.Initialize(25 * 256 + 8) && percent.Apply(view) && record.great_person_bonus_percent == 25 &&
          p.CalculatePointsPerTurn(1) == 5 * 256, "live district and city percent");
    GameEffects::Effects::AdjustCityHappinessGreatPerson mood;
    check(mood.Initialize(Happiness::Happy, 1, 767) && mood.Apply(yields) &&
          p.CalculatePointsPerTurn(1) == 7 * 256 && !p.CalculatePointsPerTurn(0) &&
          mood.Remove(yields) && p.CalculatePointsPerTurn(1) == 7 * 256,
          "happiness follows the city percentage and a positive removal does nothing");
    check(mood.Initialize(Happiness::Happy, 1, -1) && mood.Apply(yields) &&
          yields.happiness_modifiers.size() == 1 && mood.Remove(yields) && yields.happiness_modifiers.empty() &&
          percent.Remove(view) && !record.great_person_bonus_percent, "negative removal reaches the city list");

    site.instance.SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(1), GameCore::FixedPoint::FromRaw(-17));
    check(p.CalculatePointsPerTurn(1) == 1007, "district setter reaches player scoring without rounding");
    site.instance.SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(1), GameCore::FixedPoint{});
    GameEffects::Effects::AdjustDistrictGreatPersonPoints effect;
    check(effect.Initialize(1, 129, true) && effect.Apply(district) && site.instance.PointChanges()[1].GetRaw() == 129 &&
          p.CalculatePointsPerTurn(1) == 1153 && effect.Remove(district) && !site.instance.PointChanges()[1].GetRaw(),
          "class-specific fractional change takes priority");
    check(effect.Initialize(none, 25 * 256, true) && effect.Apply(district) && work.person_multiplier == 25 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect.Remove(district) && !work.person_multiplier,
          "classless multiplier");
    check(effect.Initialize(none, 511) && effect.Apply(district) && work.person_adjuster == 1 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect.Remove(district) && work.person_adjuster == -1,
          "adjuster floors each signed Q8 change separately");
    state.pillaged = true;
    check(!p.CalculatePointsPerTurn(1), "live pillage stops earnings");
}
} // namespace

int main() {
    try {
        ::player_effects();
        cities();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2579cf0 AdjustCityGreatPersonPointsModifier::AdjustCityGreatPersonPointsModifier

// XP2 test 0x2473d10 AdjustCityHappinessGreatPerson::AdjustCityHappinessGreatPerson

// XP2 test 0x2581ed0 AdjustDistrictGreatPersonPoints::AdjustDistrictGreatPersonPoints

// XP2 test 0x248e040 AdjustGreatPersonGuarantee::AdjustGreatPersonGuarantee

// XP2 test 0x248e5a0 AdjustGreatPersonPatronageDiscountPercent::AdjustGreatPersonPatronageDiscountPercent

// XP2 test 0x248eb00 AdjustGreatPersonPointPercent::AdjustGreatPersonPointPercent

// XP2 test 0x248f090 AdjustGreatPersonPoints::AdjustGreatPersonPoints

// XP2 test 0x248f600 AdjustGreatPersonPointsRefundPercent::AdjustGreatPersonPointsRefundPercent

// XP2 test 0x25f9410 AdjustNoGreatPersonPoints::AdjustNoGreatPersonPoints

// XP2 test 0x24a60d0 AdjustPlayerYieldModifierPerEarnedGreatPerson::AdjustPlayerYieldModifierPerEarnedGreatPerson

// XP2 test 0x24bb2b0 AdjustUnitGreatPeoplePointsPerKill::AdjustUnitGreatPeoplePointsPerKill

// XP2 test 0x24bb810 AdjustUnitGreatPeoplePointsPerKillStrength::AdjustUnitGreatPeoplePointsPerKillStrength

// XP2 test 0x24bbd70 AdjustUnitGreatPersonCharges::AdjustUnitGreatPersonCharges

// XP2 test 0x24e6030 GrantFreeGreatPersonClassInCity::GrantFreeGreatPersonClassInCity
