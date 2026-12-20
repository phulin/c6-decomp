#include "GameEffects/Effects/Bonuses.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/District.hpp"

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
    using namespace GameEffects::Effects;
    Test::PlayerAmountFixture live;
    auto& p = live.game.players[0];
    auto tiles = Test::CreateAmount<AdjustPlayerCityTiles>(live, "1.99609375");
    check(tiles->Apply(live.recipient, 0) && p.GetNumberOfModifiedCityTiles() == 1 &&
          tiles->Remove(live.recipient, 0) && !p.GetNumberOfModifiedCityTiles(), "tiles round down");
    p.ChangeNumberOfModifiedCityTiles(INT32_MAX);
    p.ChangeNumberOfModifiedCityTiles(1);
    check(p.GetNumberOfModifiedCityTiles() == INT32_MIN, "tile modifier wraps");
    for (auto [amount, expected] : {std::pair{-1,-200}, {0,-100}, {1,0}, {2,100}, {9,800}, {10,10}, {23,23}}) {
        const auto text = std::to_string(amount + 0.25);
        const auto references = live.owner.use_count();
        auto district = Test::CreateAmount<AdjustUnitPillageDistrictModifier>(live, text.c_str());
        auto improvement = Test::CreateAmount<AdjustUnitPillageImprovementModifier>(live, text.c_str());
        check(live.owner.use_count() == references + 1 &&
              district->Apply(live.recipient, 0) && improvement->Apply(live.recipient, 0) &&
              p.GetPillageDistrictModifiers() == expected && p.GetPillageImprovementModifiers() == expected,
              "pillage multiplier versus percentage boundary");
        check(district->Remove(live.recipient, 0) && improvement->Remove(live.recipient, 0) &&
              !p.GetPillageDistrictModifiers() && !p.GetPillageImprovementModifiers(), "pillage reversal");
        district.reset();
        check(live.owner.use_count() == references, "only district pillage retains the owner through release");
    }
    p.ChangePillageDistrictModifiers(-8);
    p.ChangePillageImprovementModifiers(12);
    check(p.GetPillageDistrictModifiers() == -8 && p.GetPillageImprovementModifiers() == 12,
          "independent plunder counters");
    auto heal = Test::CreateAmount<AdjustPlayerHealingFromDispersal>(live, "3");
    p.ChangeHealingFromDispersal(1);
    check(!heal->Apply(live.recipient, 0) && p.modifiers.healing_from_dispersal == 4 &&
          heal->Remove(live.recipient, 0) && p.modifiers.healing_from_dispersal == 1,
          "healing applies despite false return");
    using Levy = GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied;
    auto require = Test::CreateAmount<Levy>(live, nullptr);
    auto ignore = Test::CreateAmount<Levy>(live, "1", "Ignore");
    check(require->Apply(live.recipient, 0) && p.modifiers.ignore_strategic_resource_levied == -1 &&
          ignore->Apply(live.recipient, 0) && !p.GetIgnoreStrategicResourceLevied() &&
          ignore->Apply(live.recipient, 1) && p.GetIgnoreStrategicResourceLevied() &&
          ignore->Remove(live.recipient, 1) && !p.GetIgnoreStrategicResourceLevied() &&
          ignore->Remove(live.recipient, 0) && require->Remove(live.recipient, 0) &&
          p.modifiers.ignore_strategic_resource_levied == 0, "levied counter");
    auto adjacency = Test::CreateAmount<GrantCombatAdjacency>(live, nullptr);
    auto enable = Test::CreateAmount<GrantCombatAdjacency>(live, "1", "Enable");
    p.SetCombatAdjacency(true);
    check(adjacency->Apply(live.recipient, 0) && !p.HasCombatAdjacency() &&
          enable->Apply(live.recipient, 0) && !enable->SupportsRemove() &&
          !enable->Remove(live.recipient, 0) && p.HasCombatAdjacency(), "non-removable adjacency");
}

void assignments() {
    using GameCore::DistrictTypes;
    using GameCore::ProjectTypes;
    Test::PlayerAmountFixture live;
    auto& p = live.game.players[0];
    auto& projects = const_cast<GameCore::Definition::ProjectCollection&>(GameCore::Definitions::GetProjectDefinitions());
    auto project = std::make_unique<GameCore::Definition::Project>();
    project->SetProjectType("PROJECT_COTHON_CAPITAL_MOVE");
    project->SetCollectionIndex(0);
    projects.push_back(std::move(project));
    auto& districts = const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    auto district = std::make_unique<GameCore::Definition::District>();
    district->SetDistrictType("DISTRICT_COTHON");
    district->SetCollectionIndex(0);
    districts.push_back(std::move(district));
    p.SetMoveCapitalDistrict(DistrictTypes(2));
    p.SetMoveCapitalProject(ProjectTypes(8));
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital> factory;
    live.definition->arguments = {{"ProjectType", "PROJECT_COTHON_CAPITAL_MOVE"}};
    auto capital = factory.Create(live.params);
    check(capital && capital->Apply(live.recipient, 0) && p.GetMoveCapitalProject() == ProjectTypes(0) &&
          p.GetMoveCapitalDistict() == DistrictTypes(2) && capital->Remove(live.recipient, 0) &&
          p.GetMoveCapitalProject() == ProjectTypes(-1) && p.GetMoveCapitalDistict() == DistrictTypes(2),
          "skip missing district and clear only project");
    live.definition->arguments.emplace_back("DistrictType", "DISTRICT_COTHON");
    capital = factory.Create(live.params);
    check(capital && capital->Apply(live.recipient, 0) && p.GetMoveCapitalDistict() == DistrictTypes(0) &&
          p.GetMoveCapitalProject() == ProjectTypes(0) && capital->Remove(live.recipient, 0) &&
          p.GetMoveCapitalDistict() == DistrictTypes(-1) && p.GetMoveCapitalProject() == ProjectTypes(-1), "clear both");
    using GameCore::UnitPromotionClassTypes;
    p.SetDistrictAddNavalUnits(DistrictTypes(4));
    p.SetDistrictAddNavalUnits(DistrictTypes(5));
    p.RemoveDistrictAddNavalUnits(DistrictTypes(6));
    const auto naval = p.GetDistrictAddNavalUnitsArray();
    check(naval.size() == 2 && naval[0] == DistrictTypes{4} && naval[1] == DistrictTypes{5},
          "unknown district");
    p.RemoveDistrictAddNavalUnits(DistrictTypes(4));
    check(p.GetDistrictAddNavalUnits(DistrictTypes{4}) && !p.GetDistrictAddNavalUnits(DistrictTypes{5}) &&
          naval.size() == 2, "naval removal pops tail and preserves earlier copy");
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
