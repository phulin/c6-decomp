#include "c6/rock_band_effects.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace c6;
using namespace c6::rock_band_effects;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void player_sales() {
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    GrantPlayer owner{Treasury{1}, religion::PlayerReligion{1}, research::PlayerTechs{techs},
                      civics::PlayerCulture{culture}, policies::PlayerPolicies{policies}};
    AdjustPlayerRockBandUnitAlbumSales sales;
    owner.ChangeRockBandAlbumSalesModifier(8);
    check(sales.Initialize({.amount_q8 = -257}) && sales.amount == -2 && sales.Apply(owner)
          && owner.GetRockBandAlbumSalesModifier() == 6, "negative sales round down");
    check(sales.Remove(owner) && owner.GetRockBandAlbumSalesModifier() == 8
          && sales.Initialize({}) && !sales.amount, "restore existing player modifier and default amount");
}

void levels() {
    RockBand band;
    AdjustRockBandLevelDistrict district;
    AdjustRockBandLevelImprovement improvement;
    AdjustRockBandLevelNationalPark park;
    AdjustRockBandLevelNaturalWonder wonder;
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
    RockBand band;
    AdjustTourismBombDistrict district;
    AdjustTourismBombValueImprovement improvement;
    AdjustTourismBombNationalPark park;
    AdjustTourismBombNaturalWonder wonder;
    AdjustRockBandTourismBombValueTargetPeace peace;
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
    RockBand band;
    AdjustTourismBombConvertCity enable, disable;
    check(enable.Initialize({.convert = true}) && enable.convert && disable.Initialize({}) && !disable.convert,
          "conversion defaults to false");
    check(disable.Apply(band) && band.convert == -1 && enable.Apply(band) && !band.IsTourismBombConvertCity()
          && enable.Apply(band) && band.IsTourismBombConvertCity(), "opposing conversion counts stack");
    check(disable.Remove(band) && band.convert == 2 && enable.Remove(band) && band.convert == 1
          && enable.Remove(band) && !band.convert, "removal reverses both branches");
}

void rewards() {
    RockBand band;
    AdjustTourismBombRange range;
    AdjustUnitPostTourismBombLoyalty loyalty;
    AdjustYieldPerTourismBomb yield;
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales
// XP2 test 0x2437fa0
void test_0x2437fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437fa0";
}
// XP2 test 0x2603620
void test_0x2603620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2603620";
}
// XP2 test 0x23d4a20
void test_0x23d4a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4a20";
}
// XP2 test 0x23d4a30
void test_0x23d4a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelDistrict
// XP2 test 0x2438260
void test_0x2438260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438260";
}
// XP2 test 0x260ace0
void test_0x260ace0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260ace0";
}
// XP2 test 0x23d6660
void test_0x23d6660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6660";
}
// XP2 test 0x23d6670
void test_0x23d6670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelImprovement
// XP2 test 0x2438280
void test_0x2438280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438280";
}
// XP2 test 0x260b240
void test_0x260b240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260b240";
}
// XP2 test 0x23d6780
void test_0x23d6780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6780";
}
// XP2 test 0x23d6790
void test_0x23d6790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNationalPark
// XP2 test 0x24382a0
void test_0x24382a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24382a0";
}
// XP2 test 0x260b7a0
void test_0x260b7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260b7a0";
}
// XP2 test 0x23d68a0
void test_0x23d68a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d68a0";
}
// XP2 test 0x23d68b0
void test_0x23d68b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d68b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNaturalWonder
// XP2 test 0x24382c0
void test_0x24382c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24382c0";
}
// XP2 test 0x260bd00
void test_0x260bd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260bd00";
}
// XP2 test 0x23d6980
void test_0x23d6980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6980";
}
// XP2 test 0x23d6990
void test_0x23d6990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace
// XP2 test 0x24382e0
void test_0x24382e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24382e0";
}
// XP2 test 0x260c260
void test_0x260c260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260c260";
}
// XP2 test 0x23d6a60
void test_0x23d6a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6a60";
}
// XP2 test 0x23d6a70
void test_0x23d6a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombConvertCity
// XP2 test 0x2438380
void test_0x2438380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438380";
}
// XP2 test 0x260dd40
void test_0x260dd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260dd40";
}
// XP2 test 0x23d6fa0
void test_0x23d6fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6fa0";
}
// XP2 test 0x23d6fb0
void test_0x23d6fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombDistrict
// XP2 test 0x24383a0
void test_0x24383a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24383a0";
}
// XP2 test 0x260e2a0
void test_0x260e2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260e2a0";
}
// XP2 test 0x23d7080
void test_0x23d7080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7080";
}
// XP2 test 0x23d7090
void test_0x23d7090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNationalPark
// XP2 test 0x24383c0
void test_0x24383c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24383c0";
}
// XP2 test 0x260e800
void test_0x260e800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260e800";
}
// XP2 test 0x23d71a0
void test_0x23d71a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d71a0";
}
// XP2 test 0x23d71b0
void test_0x23d71b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d71b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNaturalWonder
// XP2 test 0x24383e0
void test_0x24383e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24383e0";
}
// XP2 test 0x260ed60
void test_0x260ed60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260ed60";
}
// XP2 test 0x23d7280
void test_0x23d7280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7280";
}
// XP2 test 0x23d7290
void test_0x23d7290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombRange
// XP2 test 0x2438400
void test_0x2438400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438400";
}
// XP2 test 0x260f2c0
void test_0x260f2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260f2c0";
}
// XP2 test 0x23d7360
void test_0x23d7360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7360";
}
// XP2 test 0x23d7370
void test_0x23d7370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombValueImprovement
// XP2 test 0x2438420
void test_0x2438420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438420";
}
// XP2 test 0x260f820
void test_0x260f820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260f820";
}
// XP2 test 0x23d74d0
void test_0x23d74d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d74d0";
}
// XP2 test 0x23d74e0
void test_0x23d74e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d74e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostTourismBombLoyalty
// XP2 test 0x24386a0
void test_0x24386a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24386a0";
}
// XP2 test 0x26153a0
void test_0x26153a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26153a0";
}
// XP2 test 0x23d8660
void test_0x23d8660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8660";
}
// XP2 test 0x23d8670
void test_0x23d8670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldPerTourismBomb
// XP2 test 0x2438700
void test_0x2438700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438700";
}
// XP2 test 0x26163c0
void test_0x26163c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26163c0";
}
// XP2 test 0x23d89a0
void test_0x23d89a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d89a0";
}
// XP2 test 0x23d89b0
void test_0x23d89b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d89b0";
}
#endif // XP2 scaffold
