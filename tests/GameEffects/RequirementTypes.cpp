#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasCounterspy.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "GameEffects/Requirements/EraIs.hpp"
#include "GameEffects/Requirements/GameEraAtLeast.hpp"
#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
#include "GameEffects/Requirements/PlayerEnvironment.hpp"
#include "GameEffects/Requirements/PlayerExploitation.hpp"
#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"
#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "GameEffects/Requirements/PlayerHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"
#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "GameEffects/Requirements/UnitHasAbility.hpp"
#include "GameEffects/Requirements/PlayerDominationVictory.hpp"
#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "RequirementFixture.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace {
using namespace c6::requirements;

// Supply just the abstract evaluation boundary while testing construction.
template<class T>
struct LeafProbe final : T {
    State Test() override { throw std::logic_error("unexpected evaluation"); }
};

template<class T>
struct PlotProbe final : T {
    using T::T;
    State TestPlot(const c6::Map::Plot*) override { throw std::logic_error("unexpected evaluation"); }
};

template<class T>
struct AdjacentProbe final : T {
    using T::T;
    State TestAdjacentPlot(const c6::Map::Plot*, const c6::Map::Plot*) override {
        throw std::logic_error("unexpected evaluation");
    }
};

void check(const SimpleRequirement& leaf, std::string_view actual, std::string_view expected) {
    c6::test::CheckFreshRequirement(leaf);
    if (actual != expected) throw std::runtime_error("requirement name mismatch");
}
} // namespace

int main() {
    c6::test::ConstructionFixture game;
    c6::city_transfer::World transfers{game.cities};
    c6::victory::TeamWorld teams{game.game, transfers};
    c6::modifiers::events::Objects objects{game.cities, game.yields};
    ScenarioBindings scenarios{objects, teams};
    c6::modifiers::events::SocietyBindings societies{objects, game.builder};
    c6::visibility::Manager sight{game.game};
    c6::harvest::World harvest{game.builder, sight};
    c6::terrain::Builder terrain{harvest, game.world};
    PlotConditions plots{terrain, {}};
    check(LeafProbe<CityHasAnyWonder>(), CityHasAnyWonder::GetTypeName(),
          "REQUIREMENT_CITY_HAS_ANY_WONDER");
    check(CityHasCounterspy(societies), CityHasCounterspy::GetTypeName(),
          "REQUIREMENT_CITY_HAS_COUNTERSPY");
    check(LeafProbe<CityHasResourceTypeImproved>(), CityHasResourceTypeImproved::GetTypeName(),
          "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED");
    check(CityIsProducingProject(societies), CityIsProducingProject::GetTypeName(),
          "REQUIREMENT_CITY_IS_PRODUCING_PROJECT");
    check(EraIs(scenarios), EraIs::GetTypeName(),
          "REQUIREMENT_ERA_IS");
    check(PlayerEnvironment(scenarios), PlayerEnvironment::GetTypeName(),
          "REQUIREMENT_PLAYER_ENVIRONMENT");
    check(PlayerExploitation(scenarios), PlayerExploitation::GetTypeName(),
          "REQUIREMENT_PLAYER_EXPLOITATION");
    check(LeafProbe<PlayerHasAtLeastNumBuildings>(), PlayerHasAtLeastNumBuildings::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS");
    check(PlayerHasCompStompVictory(scenarios), PlayerHasCompStompVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY");
    check(PlayerHasFeature(), PlayerHasFeature::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_FEATURE");
    check(PlayerHasGoldenHordeVictory(scenarios), PlayerHasGoldenHordeVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY");
    check(PlayerHasHighestScore(scenarios), PlayerHasHighestScore::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE");
    check(LeafProbe<PlayerHasImprovement>(), PlayerHasImprovement::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_IMPROVEMENT");
    check(PlayerHasMostPromotionClass(scenarios), PlayerHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS");
    check(PlayerHasMostReligionFollowers(scenarios), PlayerHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS");
    check(LeafProbe<PlayerMeetsScoreThreshold>(), PlayerMeetsScoreThreshold::GetTypeName(),
          "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD");
    check(PlayerStandingArmyLead(scenarios), PlayerStandingArmyLead::GetTypeName(),
          "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD");
    check(PlotProbe<PlotImprovementTagMatches>(plots), PlotImprovementTagMatches::GetTypeName(),
          "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES");
    check(PlotProbe<PlotNearCapital>(plots), PlotNearCapital::GetTypeName(),
          "REQUIREMENT_PLOT_NEAR_CAPITAL");
    check(LeafProbe<PlotPropertyMatches>(), PlotPropertyMatches::GetTypeName(),
          "REQUIREMENT_PLOT_PROPERTY_MATCHES");
    check(PlotProbe<PlotWonderEra>(plots), PlotWonderEra::GetTypeName(),
          "REQUIREMENT_PLOT_WONDER_IS_ERA");
    check(LeafProbe<SpecificLeaderEliminated>(), SpecificLeaderEliminated::GetTypeName(),
          "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED");
    check(TeamHasAncientRivalsVictory(scenarios), TeamHasAncientRivalsVictory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY");
    check(TeamHasMostPromotionClass(scenarios), TeamHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS");
    check(TeamHasMostReligionFollowers(scenarios), TeamHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS");
    check(TeamHasMostTerritory(scenarios), TeamHasMostTerritory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_TERRITORY");
    check(LeafProbe<UnitDeathXTurnsAgo>(), UnitDeathXTurnsAgo::GetTypeName(),
          "REQUIREMENT_UNITDEATH_X_TURNS_AGO");
    check(LeafProbe<UnitHasAbility>(), UnitHasAbility::GetTypeName(),
          "REQUIREMENT_UNIT_HAS_ABILITY");
    check(PlayerDominationVictory(scenarios), PlayerDominationVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_DOMINATION_VICTORY");
    check(LeafProbe<PlayerHasGreatPerson>(), PlayerHasGreatPerson::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GREAT_PERSON");
    check(AdjacentProbe<PlotAdjacentTerrainTypeMatches>(plots), PlotAdjacentTerrainTypeMatches::GetTypeName(),
          "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES");
    check(AdjacentProbe<PlotAnyAdjacentResource>(plots), PlotAnyAdjacentResource::GetTypeName(),
          "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE");
}
