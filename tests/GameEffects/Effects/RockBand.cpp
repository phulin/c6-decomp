#include "GameEffects/Effects/RockBand.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::RockBandEffects;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void player_sales() {
    Test::PlayerAmountFixture live;
    auto& owner = live.roster.grants;
    auto sales = Test::CreateAmount<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>(live, "-1.00390625");
    owner.ChangeRockBandAlbumSalesModifier(8);
    check(sales->Apply(live.recipient, 0) && owner.GetRockBandAlbumSalesModifier() == 6,
          "negative sales round down");
    live.definition->arguments.clear();
    check(sales->Remove(live.recipient, 0) && owner.GetRockBandAlbumSalesModifier() == 8 &&
          sales->Initialize(live.params) && sales->Apply(live.recipient, 0) &&
          owner.GetRockBandAlbumSalesModifier() == 8, "restore existing player modifier and default amount");
}

void levels() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    GameEffects::Effects::AdjustRockBandLevelDistrict district;
    GameEffects::Effects::AdjustRockBandLevelImprovement improvement;
    auto park = Test::CreateAmount<GameEffects::Effects::AdjustRockBandLevelNationalPark>(live, "3.00390625");
    auto wonder = Test::CreateAmount<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>(live, "-2.00390625");
    check(district.Initialize({.amount_q8 = 513, .district = 4, .improvement = 5})
          && district.district == 4 && district.amount == 2 && district.Apply(band)
          && district.Apply(band) && band.GetModifiedRockbandLevelDistrict(4) == 4,
          "district level stacks on a single type");
    check(improvement.Initialize({.amount_q8 = -1, .district = 4, .improvement = 5})
          && improvement.improvement == 5 && improvement.amount == -1 && improvement.Apply(band)
          && band.GetModifiedRockbandLevelImprovement(5) == -1, "improvement level");
    check(park->Apply(live.subject, 1)
          && band.GetModifiedRockbandLevelNationaPark() == 3, "park level");
    check(wonder->Apply(live.subject, 1)
          && band.GetModifiedRockbandLevelNaturalWonder() == -3, "wonder level");
    check(district.Remove(band) && improvement.Remove(band) && park->Remove(live.subject, 1) && wonder->Remove(live.subject, 1)
          && band.GetModifiedRockbandLevelDistrict(4) == 2 && !band.GetModifiedRockbandLevelImprovement(5)
          && !band.GetModifiedRockbandLevelNationaPark() && !band.GetModifiedRockbandLevelNaturalWonder()
          && band.GetLevel() == 1, "remove one copy of each venue bonus without changing base level");
    check(district.Initialize({}) && district.district == -1 && !district.amount
          && improvement.Initialize({}) && improvement.improvement == -1 && !improvement.amount,
          "missing types retain the native sentinel");
}

void venues() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    GameEffects::Effects::AdjustTourismBombDistrict district;
    GameEffects::Effects::AdjustTourismBombValueImprovement improvement;
    auto park = Test::CreateAmount<GameEffects::Effects::AdjustTourismBombNationalPark>(live, "-2.00390625");
    auto wonder = Test::CreateAmount<GameEffects::Effects::AdjustTourismBombNaturalWonder>(live, "1.00390625");
    auto peace = Test::CreateAmount<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>(live, "25.00390625");
    check(district.Initialize({.amount_q8 = 2561, .district = 3, .improvement = 2})
          && district.district == 3 && district.amount == 10 && district.Apply(band)
          && band.GetModifiedTourismBombValueDistrict(3) == 10, "district tourism");
    check(improvement.Initialize({.amount_q8 = 5119, .district = 3, .improvement = 2})
          && improvement.improvement == 2 && improvement.amount == 19 && improvement.Apply(band)
          && band.GetModifiedTourismBombValueImprovement(2) == 19, "improvement tourism");
    check(park->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueNationalPark() == -3, "park tourism");
    check(wonder->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueNaturalWonder() == 1, "wonder tourism");
    check(peace->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueTargetPeace() == 25, "peace modifier");
    check(district.Remove(band) && improvement.Remove(band) && park->Remove(live.subject, 1) && wonder->Remove(live.subject, 1)
          && peace->Remove(live.subject, 1) && !band.GetModifiedTourismBombValueDistrict(3)
          && !band.GetModifiedTourismBombValueImprovement(2) && !band.GetModifiedTourismBombValueNationalPark()
          && !band.GetModifiedTourismBombValueNaturalWonder() && !band.GetModifiedTourismBombValueTargetPeace(),
          "undo venue amounts and peace percentage");
    check(district.Initialize({}) && district.district == -1 && improvement.Initialize({})
          && improvement.improvement == -1, "unresolved types still initialize successfully");
}

void conversion() {
    GameCore::Unit::RockBand band;
    GameEffects::Effects::AdjustTourismBombConvertCity enable, disable;
    check(enable.Initialize({.convert = true}) && enable.convert && disable.Initialize({}) && !disable.convert,
          "conversion defaults to false");
    check(disable.Apply(band) && band.convert == -1 && enable.Apply(band) && !band.IsTourismBombConvertCity()
          && enable.Apply(band) && band.IsTourismBombConvertCity(), "opposing conversion counts stack");
    check(disable.Remove(band) && band.convert == 2 && enable.Remove(band) && band.convert == 1
          && enable.Remove(band) && !band.convert, "removal reverses both branches");
}

void rewards() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    GameEffects::Effects::AdjustTourismBombRange range;
    auto loyalty = Test::CreateAmount<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>(live, "-19.00390625");
    GameEffects::Effects::AdjustYieldPerTourismBomb yield;
    check(range.Initialize({.amount_q8 = 500, .modifier_q8 = -12799, .range_q8 = 767})
          && range.modifier == -50 && range.range == 2 && range.Apply(band)
          && band.GetModifiedTourismBombPlayerRange() == 2 && band.GetModifiedTourismBombValueAtRange() == -50,
          "separate range and modifier arguments");
    check(loyalty->Apply(live.subject, 1)
          && band.GetPostTourismBombForeignLoyalty() == -20, "signed loyalty");
    check(yield.Initialize({.amount_q8 = 2559, .yield = 4}) && yield.yield == 4 && yield.amount == 9
          && yield.Apply(band) && band.GetModifiedYieldPerTourismBomb(4) == 9
          && !band.GetModifiedYieldPerTourismBomb(3), "one yield entry");
    check(range.Remove(band) && !band.GetModifiedTourismBombPlayerRange()
          && !band.GetModifiedTourismBombValueAtRange() && loyalty->Remove(live.subject, 1)
          && !band.GetPostTourismBombForeignLoyalty() && yield.Remove(band)
          && !band.GetModifiedYieldPerTourismBomb(4), "undo all reward effects");
    check(range.Initialize({}) && !range.range && !range.modifier
          && yield.Initialize({}) && yield.yield == -1 && !yield.amount, "reward defaults");
}

} // namespace

int main() {
    try {
        player_sales();
        levels();
        venues();
        conversion();
        rewards();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x260ace0 AdjustRockBandLevelDistrict::AdjustRockBandLevelDistrict

// XP2 test 0x260b240 AdjustRockBandLevelImprovement::AdjustRockBandLevelImprovement

// XP2 test 0x260dd40 AdjustTourismBombConvertCity::AdjustTourismBombConvertCity

// XP2 test 0x260e2a0 AdjustTourismBombDistrict::AdjustTourismBombDistrict

// XP2 test 0x260f2c0 AdjustTourismBombRange::AdjustTourismBombRange

// XP2 test 0x260f820 AdjustTourismBombValueImprovement::AdjustTourismBombValueImprovement

// XP2 test 0x26163c0 AdjustYieldPerTourismBomb::AdjustYieldPerTourismBomb
