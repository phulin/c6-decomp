#include "GameEffects/Effects/Bonuses.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Founding.hpp"

#include <memory>
#include <stdexcept>
#include <vector>

namespace {

using namespace Simulation;
using namespace Simulation::PlayerEffects;
using List = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void amounts() {
    GameCore::Player::Instance p;
    Bonuses b{p};
    GameEffects::Effects::AdjustPlayerCityTiles tiles;
    check(tiles.Initialize({.amount_q8 = 511}) && tiles.Apply(b) &&
          b.GetNumberOfModifiedCityTiles() == 1 && tiles.Remove(b), "tiles round down");
    b.ChangeNumberOfModifiedCityTiles(INT32_MAX);
    b.ChangeNumberOfModifiedCityTiles(1);
    check(b.GetNumberOfModifiedCityTiles() == INT32_MIN, "tile modifier wraps");
    GameEffects::Effects::AdjustUnitPillageDistrictModifier district;
    GameEffects::Effects::AdjustUnitPillageImprovementModifier improvement;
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
    GameEffects::Effects::AdjustPlayerHealingFromDispersal heal;
    b.ChangeHealingFromDispersal(1);
    check(heal.Initialize({.amount_q8 = 3 * 256}) && !heal.Apply(b) &&
          p.modifiers.healing_from_dispersal == 4 && heal.Remove(b) &&
          p.modifiers.healing_from_dispersal == 1, "healing applies despite false return");
    Test::PlayerAmountFixture live;
    auto& owner = live.game.players[0];
    using Levy = GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied;
    auto require = Test::CreateAmount<Levy>(live, nullptr);
    auto ignore = Test::CreateAmount<Levy>(live, "1", "Ignore");
    check(require->Apply(live.recipient, 0) && owner.modifiers.ignore_strategic_resource_levied == -1 &&
          ignore->Apply(live.recipient, 0) && !owner.GetIgnoreStrategicResourceLevied() &&
          ignore->Apply(live.recipient, 1) && owner.GetIgnoreStrategicResourceLevied() &&
          ignore->Remove(live.recipient, 1) && !owner.GetIgnoreStrategicResourceLevied() &&
          ignore->Remove(live.recipient, 0) && require->Remove(live.recipient, 0) &&
          owner.modifiers.ignore_strategic_resource_levied == 0, "levied counter");
    GameEffects::Effects::GrantCombatAdjacency adjacency;
    b.SetCombatAdjacency(true);
    check(adjacency.Initialize({}) && adjacency.Apply(b) && !p.military_combat_adjacency &&
          adjacency.Initialize({.enable = true}) && adjacency.Apply(b) && !adjacency.SupportsRemove() &&
          !adjacency.Remove(b) && p.military_combat_adjacency, "non-removable adjacency");
}

void assignments() {
    GameCore::Player::Instance p;
    Bonuses b{p};
    b.SetMoveCapitalDistrict(2);
    b.SetMoveCapitalProject(8);
    GameEffects::Effects::AdjustPlayerCapital capital;
    check(capital.Initialize({.project = 7}) && capital.Apply(b) && b.GetMoveCapitalProject() == 7 &&
          b.GetMoveCapitalDistict() == 2 && capital.Remove(b) && b.GetMoveCapitalProject() == -1 &&
          b.GetMoveCapitalDistict() == 2, "skip missing district and clear only project");
    check(capital.Initialize({.district = 3, .project = 6}) && capital.Apply(b) &&
          b.GetMoveCapitalDistict() == 3 && b.GetMoveCapitalProject() == 6 && capital.Remove(b) &&
          b.GetMoveCapitalDistict() == -1 && b.GetMoveCapitalProject() == -1, "clear both");
    using GameCore::DistrictTypes;
    using GameCore::UnitPromotionClassTypes;
    p.SetDistrictAddNavalUnits(DistrictTypes(4));
    p.SetDistrictAddNavalUnits(DistrictTypes(5));
    p.RemoveDistrictAddNavalUnits(DistrictTypes(6));
    check(b.GetDistrictAddNavalUnitsArray() == List{4,5}, "unknown district");
    p.RemoveDistrictAddNavalUnits(DistrictTypes(4));
    check(b.GetDistrictAddNavalUnits(4) && !b.GetDistrictAddNavalUnits(5), "naval removal pops tail");
    p.SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes(3));
    p.SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes(7));
    p.RemoveFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes(9));
    const auto classes = p.GetFoundForeignContinentCityAddUnitClasses();
    check(classes.size() == 2 && classes[0] == UnitPromotionClassTypes{3} &&
          classes[1] == UnitPromotionClassTypes{7}, "unknown class");
    p.RemoveFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes(3));
    const auto remaining = p.GetFoundForeignContinentCityAddUnitClasses();
    check(remaining.size() == 1 && remaining[0] == UnitPromotionClassTypes{3} && classes.size() == 2,
          "foreign unit removal pops tail and preserves earlier copy");
}

} // namespace

int main() {
    amounts();
    assignments();
}

// XP2 test 0x2489fa0 AdjustFlatBonus::AdjustFlatBonus
// XP2 test 0x24936c0 AdjustPlayerCityTiles::AdjustPlayerCityTiles
// XP2 test 0x2595e00 AdjustUnitPillageDistrictModifier::AdjustUnitPillageDistrictModifier
// XP2 test 0x2596360 AdjustUnitPillageImprovementModifier::AdjustUnitPillageImprovementModifier
// XP2 test 0x2600590 AdjustPlayerHealingFromDispersal::AdjustPlayerHealingFromDispersal
// XP2 test 0x261da60 FoundForeignContinentCityTradeRouteCapacity::FoundForeignContinentCityTradeRouteCapacity
// XP2 test 0x261dfc0 GoldenAgeTradeRouteCapacity::GoldenAgeTradeRouteCapacity
// XP2 test 0x261efc0 GrantInfluenceTokenLevyMilitary::GrantInfluenceTokenLevyMilitary
// XP2 test 0x2600030 AdjustPlayerGreatPersonFavorModifier::AdjustPlayerGreatPersonFavorModifier
// XP2 test 0x24e4460 GrantCombatAdjacency::GrantCombatAdjacency
// XP2 test 0x25fd9d0 AdjustPlayerCapital::AdjustPlayerCapital
