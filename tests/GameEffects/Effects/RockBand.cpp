#include "GameEffects/Effects/RockBand.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::RockBandEffects;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void player_sales() {
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    GrantPlayer owner{GameCore::Player::Treasury{1}, GameCore::Player::Religion{1}, GameCore::Player::Techs{techs},
                      GameCore::Player::Culture{culture}, Policies::PlayerPolicies{policies}};
    GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales sales;
    owner.ChangeRockBandAlbumSalesModifier(8);
    check(sales.Initialize({.amount_q8 = -257}) && sales.amount == -2 && sales.Apply(owner)
          && owner.GetRockBandAlbumSalesModifier() == 6, "negative sales round down");
    check(sales.Remove(owner) && owner.GetRockBandAlbumSalesModifier() == 8
          && sales.Initialize({}) && !sales.amount, "restore existing player modifier and default amount");
}

void levels() {
    GameCore::Unit::RockBand band;
    GameEffects::Effects::AdjustRockBandLevelDistrict district;
    GameEffects::Effects::AdjustRockBandLevelImprovement improvement;
    GameEffects::Effects::AdjustRockBandLevelNationalPark park;
    GameEffects::Effects::AdjustRockBandLevelNaturalWonder wonder;
    check(district.Initialize({.amount_q8 = 513, .district = 4, .improvement = 5})
          && district.district == 4 && district.amount == 2 && district.Apply(band)
          && district.Apply(band) && band.GetModifiedRockbandLevelDistrict(4) == 4,
          "district level stacks on a single type");
    check(improvement.Initialize({.amount_q8 = -1, .district = 4, .improvement = 5})
          && improvement.improvement == 5 && improvement.amount == -1 && improvement.Apply(band)
          && band.GetModifiedRockbandLevelImprovement(5) == -1, "improvement level");
    check(park.Initialize({.amount_q8 = 3 * 256 + 1}) && park.amount == 3 && park.Apply(band)
          && band.GetModifiedRockbandLevelNationaPark() == 3, "park level");
    check(wonder.Initialize({.amount_q8 = -513}) && wonder.amount == -3 && wonder.Apply(band)
          && band.GetModifiedRockbandLevelNaturalWonder() == -3, "wonder level");
    check(district.Remove(band) && improvement.Remove(band) && park.Remove(band) && wonder.Remove(band)
          && band.GetModifiedRockbandLevelDistrict(4) == 2 && !band.GetModifiedRockbandLevelImprovement(5)
          && !band.GetModifiedRockbandLevelNationaPark() && !band.GetModifiedRockbandLevelNaturalWonder()
          && band.GetLevel() == 1, "remove one copy of each venue bonus without changing base level");
    check(district.Initialize({}) && district.district == -1 && !district.amount
          && improvement.Initialize({}) && improvement.improvement == -1 && !improvement.amount,
          "missing types retain the native sentinel");
}

void venues() {
    GameCore::Unit::RockBand band;
    GameEffects::Effects::AdjustTourismBombDistrict district;
    GameEffects::Effects::AdjustTourismBombValueImprovement improvement;
    GameEffects::Effects::AdjustTourismBombNationalPark park;
    GameEffects::Effects::AdjustTourismBombNaturalWonder wonder;
    GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace peace;
    check(district.Initialize({.amount_q8 = 2561, .district = 3, .improvement = 2})
          && district.district == 3 && district.amount == 10 && district.Apply(band)
          && band.GetModifiedTourismBombValueDistrict(3) == 10, "district tourism");
    check(improvement.Initialize({.amount_q8 = 5119, .district = 3, .improvement = 2})
          && improvement.improvement == 2 && improvement.amount == 19 && improvement.Apply(band)
          && band.GetModifiedTourismBombValueImprovement(2) == 19, "improvement tourism");
    check(park.Initialize({.amount_q8 = -513}) && park.amount == -3 && park.Apply(band)
          && band.GetModifiedTourismBombValueNationalPark() == -3, "park tourism");
    check(wonder.Initialize({.amount_q8 = 257}) && wonder.amount == 1 && wonder.Apply(band)
          && band.GetModifiedTourismBombValueNaturalWonder() == 1, "wonder tourism");
    check(peace.Initialize({.amount_q8 = 6401}) && peace.amount == 25 && peace.Apply(band)
          && band.GetModifiedTourismBombValueTargetPeace() == 25, "peace modifier");
    check(district.Remove(band) && improvement.Remove(band) && park.Remove(band) && wonder.Remove(band)
          && peace.Remove(band) && !band.GetModifiedTourismBombValueDistrict(3)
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
    GameCore::Unit::RockBand band;
    GameEffects::Effects::AdjustTourismBombRange range;
    GameEffects::Effects::AdjustUnitPostTourismBombLoyalty loyalty;
    GameEffects::Effects::AdjustYieldPerTourismBomb yield;
    check(range.Initialize({.amount_q8 = 500, .modifier_q8 = -12799, .range_q8 = 767})
          && range.modifier == -50 && range.range == 2 && range.Apply(band)
          && band.GetModifiedTourismBombPlayerRange() == 2 && band.GetModifiedTourismBombValueAtRange() == -50,
          "separate range and modifier arguments");
    check(loyalty.Initialize({.amount_q8 = -4865}) && loyalty.amount == -20 && loyalty.Apply(band)
          && band.GetPostTourismBombForeignLoyalty() == -20, "signed loyalty");
    check(yield.Initialize({.amount_q8 = 2559, .yield = 4}) && yield.yield == 4 && yield.amount == 9
          && yield.Apply(band) && band.GetModifiedYieldPerTourismBomb(4) == 9
          && !band.GetModifiedYieldPerTourismBomb(3), "one yield entry");
    check(range.Remove(band) && !band.GetModifiedTourismBombPlayerRange()
          && !band.GetModifiedTourismBombValueAtRange() && loyalty.Remove(band)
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

// XP2 test 0x2603620 AdjustPlayerRockBandUnitAlbumSales::AdjustPlayerRockBandUnitAlbumSales

// XP2 test 0x260ace0 AdjustRockBandLevelDistrict::AdjustRockBandLevelDistrict

// XP2 test 0x260b240 AdjustRockBandLevelImprovement::AdjustRockBandLevelImprovement

// XP2 test 0x260b7a0 AdjustRockBandLevelNationalPark::AdjustRockBandLevelNationalPark

// XP2 test 0x260bd00 AdjustRockBandLevelNaturalWonder::AdjustRockBandLevelNaturalWonder

// XP2 test 0x260c260 AdjustRockBandTourismBombValueTargetPeace::AdjustRockBandTourismBombValueTargetPeace

// XP2 test 0x260dd40 AdjustTourismBombConvertCity::AdjustTourismBombConvertCity

// XP2 test 0x260e2a0 AdjustTourismBombDistrict::AdjustTourismBombDistrict

// XP2 test 0x260e800 AdjustTourismBombNationalPark::AdjustTourismBombNationalPark

// XP2 test 0x260ed60 AdjustTourismBombNaturalWonder::AdjustTourismBombNaturalWonder

// XP2 test 0x260f2c0 AdjustTourismBombRange::AdjustTourismBombRange

// XP2 test 0x260f820 AdjustTourismBombValueImprovement::AdjustTourismBombValueImprovement

// XP2 test 0x26153a0 AdjustUnitPostTourismBombLoyalty::AdjustUnitPostTourismBombLoyalty

// XP2 test 0x26163c0 AdjustYieldPerTourismBomb::AdjustYieldPerTourismBomb
