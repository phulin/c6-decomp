#include "Simulation/CityTransfer/Roster.hpp"
#include "TourismEffectFixture.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameEffects/Effects/RockBand.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;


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
    Test::YieldEffectFixture catalog;
    Test::AddTourismRow(GameCore::Definitions::GetDistrictDefinitions(),
                        &GameCore::Definition::District::SetDistrictType, "DISTRICT_TEST", 4);
    Test::AddTourismRow(GameCore::Definitions::GetImprovementDefinitions(),
                        &GameCore::Definition::Improvement::SetImprovementType, "IMPROVEMENT_TEST", 5);
    auto district = Test::CreateTourismEffect<GameEffects::Effects::AdjustRockBandLevelDistrict>(
        live, {{"DistrictType", "DISTRICT_TEST"}, {"Amount", "2.00390625"}});
    auto improvement = Test::CreateTourismEffect<GameEffects::Effects::AdjustRockBandLevelImprovement>(
        live, {{"ImprovementType", "IMPROVEMENT_TEST"}, {"Amount", "-0.00390625"}});
    auto park = Test::CreateAmount<GameEffects::Effects::AdjustRockBandLevelNationalPark>(live, "3.00390625");
    auto wonder = Test::CreateAmount<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>(live, "-2.00390625");
    check(district->Apply(live.subject, 1)
          && district->Apply(live.subject, 1) && band.GetModifiedRockbandLevelDistrict(4) == 4,
          "district level stacks on a single type");
    check(improvement->Apply(live.subject, 1)
          && band.GetModifiedRockbandLevelImprovement(5) == -1, "improvement level");
    check(park->Apply(live.subject, 1)
          && band.GetModifiedRockbandLevelNationaPark() == 3, "park level");
    check(wonder->Apply(live.subject, 1)
          && band.GetModifiedRockbandLevelNaturalWonder() == -3, "wonder level");
    check(district->Remove(live.subject, 1) && improvement->Remove(live.subject, 1) && park->Remove(live.subject, 1) && wonder->Remove(live.subject, 1)
          && band.GetModifiedRockbandLevelDistrict(4) == 2 && !band.GetModifiedRockbandLevelImprovement(5)
          && !band.GetModifiedRockbandLevelNationaPark() && !band.GetModifiedRockbandLevelNaturalWonder()
          && band.GetLevel() == 1, "remove one copy of each venue bonus without changing base level");
    live.definition->arguments = {{"DistrictType", "UNKNOWN"}, {"Amount", "1"}};
    check(district->Initialize(live.params) && district->Apply(live.subject, 2)
          && band.GetModifiedRockbandLevelDistrict(-1) == 1
          && district->Remove(live.subject, 2), "unknown district uses the native sentinel");

}

void venues() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    Test::YieldEffectFixture catalog;
    Test::AddTourismRow(GameCore::Definitions::GetDistrictDefinitions(),
                        &GameCore::Definition::District::SetDistrictType, "DISTRICT_TEST", 3);
    Test::AddTourismRow(GameCore::Definitions::GetImprovementDefinitions(),
                        &GameCore::Definition::Improvement::SetImprovementType, "IMPROVEMENT_TEST", 2);
    auto district = Test::CreateTourismEffect<GameEffects::Effects::AdjustTourismBombDistrict>(
        live, {{"DistrictType", "DISTRICT_TEST"}, {"Amount", "10.00390625"}});
    auto improvement = Test::CreateTourismEffect<GameEffects::Effects::AdjustTourismBombValueImprovement>(
        live, {{"ImprovementType", "IMPROVEMENT_TEST"}, {"Amount", "19.99609375"}});
    auto park = Test::CreateAmount<GameEffects::Effects::AdjustTourismBombNationalPark>(live, "-2.00390625");
    auto wonder = Test::CreateAmount<GameEffects::Effects::AdjustTourismBombNaturalWonder>(live, "1.00390625");
    auto peace = Test::CreateAmount<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>(live, "25.00390625");
    check(district->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueDistrict(3) == 10, "district tourism");
    check(improvement->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueImprovement(2) == 19, "improvement tourism");
    check(park->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueNationalPark() == -3, "park tourism");
    check(wonder->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueNaturalWonder() == 1, "wonder tourism");
    check(peace->Apply(live.subject, 1)
          && band.GetModifiedTourismBombValueTargetPeace() == 25, "peace modifier");
    check(district->Remove(live.subject, 1) && improvement->Remove(live.subject, 1) && park->Remove(live.subject, 1) && wonder->Remove(live.subject, 1)
          && peace->Remove(live.subject, 1) && !band.GetModifiedTourismBombValueDistrict(3)
          && !band.GetModifiedTourismBombValueImprovement(2) && !band.GetModifiedTourismBombValueNationalPark()
          && !band.GetModifiedTourismBombValueNaturalWonder() && !band.GetModifiedTourismBombValueTargetPeace(),
          "undo venue amounts and peace percentage");
    live.definition->arguments = {{"DistrictType", "UNKNOWN"}, {"Amount", "1"}};
    check(district->Initialize(live.params) && district->Apply(live.subject, 2)
          && band.GetModifiedTourismBombValueDistrict(-1) == 1
          && district->Remove(live.subject, 2), "unknown district uses the native sentinel");

}

void conversion() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    using Convert = GameEffects::Effects::AdjustTourismBombConvertCity;
    auto enable = Test::CreateTourismEffect<Convert>(live, {{"Convert", "true"}});
    auto disable = Test::CreateTourismEffect<Convert>(live, {});
    check(disable->Apply(live.subject, 1) && band.convert == -1 && enable->Apply(live.subject, 1) && !band.IsTourismBombConvertCity()
          && enable->Apply(live.subject, 1) && band.IsTourismBombConvertCity(), "opposing conversion counts stack");
    check(disable->Remove(live.subject, 1) && band.convert == 2 && enable->Remove(live.subject, 1) && band.convert == 1
          && enable->Remove(live.subject, 1) && !band.convert, "removal reverses both branches");
}

void rewards() {
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& band = unit.EditRockBand();
    Test::YieldEffectFixture catalog;
    auto range = Test::CreateTourismEffect<GameEffects::Effects::AdjustTourismBombRange>(
        live, {{"Modifier", "-49.99609375"}, {"Range", "2.99609375"}});
    auto yield = Test::CreateTourismEffect<GameEffects::Effects::AdjustYieldPerTourismBomb>(
        live, {{"YieldType", "YIELD_SCIENCE"}, {"Amount", "9.99609375"}});
    auto loyalty = Test::CreateAmount<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>(live, "-19.00390625");
    check(range->Apply(live.subject, 1)
          && band.GetModifiedTourismBombPlayerRange() == 2 && band.GetModifiedTourismBombValueAtRange() == -50,
          "separate range and modifier arguments");
    check(loyalty->Apply(live.subject, 1)
          && band.GetPostTourismBombForeignLoyalty() == -20, "signed loyalty");
    check(yield->Apply(live.subject, 1) && band.GetModifiedYieldPerTourismBomb(4) == 9
          && !band.GetModifiedYieldPerTourismBomb(3), "one yield entry");
    check(range->Remove(live.subject, 1) && !band.GetModifiedTourismBombPlayerRange()
          && !band.GetModifiedTourismBombValueAtRange() && loyalty->Remove(live.subject, 1)
          && !band.GetPostTourismBombForeignLoyalty() && yield->Remove(live.subject, 1)
          && !band.GetModifiedYieldPerTourismBomb(4), "undo all reward effects");
    live.definition->arguments.clear();
    check(range->Initialize(live.params) && range->Apply(live.subject, 3)
          && !band.GetModifiedTourismBombPlayerRange() && !band.GetModifiedTourismBombValueAtRange(),
          "reward defaults");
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
