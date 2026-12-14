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
using namespace Simulation::Requirements;

// Supply just the abstract evaluation boundary while testing construction.
template<class T>
struct LeafProbe final : T {
    GameEffects::RequirementState Test() override { throw std::logic_error("unexpected evaluation"); }
};

template<class T>
struct PlotProbe final : T {
    using T::T;
    GameEffects::RequirementState TestPlot(const GameCore::Map::IInstance::Plot*) override { throw std::logic_error("unexpected evaluation"); }
};

template<class T>
struct AdjacentProbe final : T {
    using T::T;
    GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::IInstance::Plot*, const GameCore::Map::IInstance::Plot*) override {
        throw std::logic_error("unexpected evaluation");
    }
};

void check(const GameEffects::Requirements::SimpleRequirement& leaf, std::string_view actual, std::string_view expected) {
    Simulation::Test::CheckFreshRequirement(leaf);
    if (actual != expected) throw std::runtime_error("requirement name mismatch");
}
} // namespace

int main() {
    Simulation::Test::ConstructionFixture game;
    Simulation::CityTransfer::World transfers{game.cities};
    Simulation::Victory::TeamWorld teams{game.game, transfers};
    Simulation::Modifiers::Events::Objects objects{game.cities, game.yields};
    ScenarioBindings scenarios{objects, teams};
    Simulation::Modifiers::Events::SocietyBindings societies{objects, game.builder};
    GameCore::Map::Player::Visibility::Manager sight{game.game};
    Simulation::Harvest::World harvest{game.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, game.world};
    PlotConditions plots{terrain, {}};
    check(LeafProbe<GameEffects::Requirements::CityHasAnyWonder>(), GameEffects::Requirements::CityHasAnyWonder::GetTypeName(),
          "REQUIREMENT_CITY_HAS_ANY_WONDER");
    check(GameEffects::Requirements::CityHasCounterspy(societies), GameEffects::Requirements::CityHasCounterspy::GetTypeName(),
          "REQUIREMENT_CITY_HAS_COUNTERSPY");
    check(LeafProbe<GameEffects::Requirements::CityHasResourceTypeImproved>(), GameEffects::Requirements::CityHasResourceTypeImproved::GetTypeName(),
          "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED");
    check(GameEffects::Requirements::CityIsProducingProject(societies), GameEffects::Requirements::CityIsProducingProject::GetTypeName(),
          "REQUIREMENT_CITY_IS_PRODUCING_PROJECT");
    check(GameEffects::Requirements::EraIs(scenarios), GameEffects::Requirements::EraIs::GetTypeName(),
          "REQUIREMENT_ERA_IS");
    check(GameEffects::Requirements::PlayerEnvironment(scenarios), GameEffects::Requirements::PlayerEnvironment::GetTypeName(),
          "REQUIREMENT_PLAYER_ENVIRONMENT");
    check(GameEffects::Requirements::PlayerExploitation(scenarios), GameEffects::Requirements::PlayerExploitation::GetTypeName(),
          "REQUIREMENT_PLAYER_EXPLOITATION");
    check(LeafProbe<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>(), GameEffects::Requirements::PlayerHasAtLeastNumBuildings::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS");
    check(GameEffects::Requirements::PlayerHasCompStompVictory(scenarios), GameEffects::Requirements::PlayerHasCompStompVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY");
    check(GameEffects::Requirements::PlayerHasFeature(), GameEffects::Requirements::PlayerHasFeature::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_FEATURE");
    check(GameEffects::Requirements::PlayerHasGoldenHordeVictory(scenarios), GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY");
    check(GameEffects::Requirements::PlayerHasHighestScore(scenarios), GameEffects::Requirements::PlayerHasHighestScore::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE");
    check(LeafProbe<GameEffects::Requirements::PlayerHasImprovement>(), GameEffects::Requirements::PlayerHasImprovement::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_IMPROVEMENT");
    check(GameEffects::Requirements::PlayerHasMostPromotionClass(scenarios), GameEffects::Requirements::PlayerHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS");
    check(GameEffects::Requirements::PlayerHasMostReligionFollowers(scenarios), GameEffects::Requirements::PlayerHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS");
    check(LeafProbe<GameEffects::Requirements::PlayerMeetsScoreThreshold>(), GameEffects::Requirements::PlayerMeetsScoreThreshold::GetTypeName(),
          "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD");
    check(GameEffects::Requirements::PlayerStandingArmyLead(scenarios), GameEffects::Requirements::PlayerStandingArmyLead::GetTypeName(),
          "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD");
    check(PlotProbe<GameEffects::Requirements::PlotImprovementTagMatches>(plots), GameEffects::Requirements::PlotImprovementTagMatches::GetTypeName(),
          "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES");
    check(PlotProbe<GameEffects::Requirements::PlotNearCapital>(plots), GameEffects::Requirements::PlotNearCapital::GetTypeName(),
          "REQUIREMENT_PLOT_NEAR_CAPITAL");
    check(LeafProbe<GameEffects::Requirements::PlotPropertyMatches>(), GameEffects::Requirements::PlotPropertyMatches::GetTypeName(),
          "REQUIREMENT_PLOT_PROPERTY_MATCHES");
    check(PlotProbe<GameEffects::Requirements::PlotWonderEra>(plots), GameEffects::Requirements::PlotWonderEra::GetTypeName(),
          "REQUIREMENT_PLOT_WONDER_IS_ERA");
    check(LeafProbe<GameEffects::Requirements::SpecificLeaderEliminated>(), GameEffects::Requirements::SpecificLeaderEliminated::GetTypeName(),
          "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED");
    check(GameEffects::Requirements::TeamHasAncientRivalsVictory(scenarios), GameEffects::Requirements::TeamHasAncientRivalsVictory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY");
    check(GameEffects::Requirements::TeamHasMostPromotionClass(scenarios), GameEffects::Requirements::TeamHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS");
    check(GameEffects::Requirements::TeamHasMostReligionFollowers(scenarios), GameEffects::Requirements::TeamHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS");
    check(GameEffects::Requirements::TeamHasMostTerritory(scenarios), GameEffects::Requirements::TeamHasMostTerritory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_TERRITORY");
    check(LeafProbe<GameEffects::Requirements::UnitDeathXTurnsAgo>(), GameEffects::Requirements::UnitDeathXTurnsAgo::GetTypeName(),
          "REQUIREMENT_UNITDEATH_X_TURNS_AGO");
    check(LeafProbe<GameEffects::Requirements::UnitHasAbility>(), GameEffects::Requirements::UnitHasAbility::GetTypeName(),
          "REQUIREMENT_UNIT_HAS_ABILITY");
    check(GameEffects::Requirements::PlayerDominationVictory(scenarios), GameEffects::Requirements::PlayerDominationVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_DOMINATION_VICTORY");
    check(LeafProbe<GameEffects::Requirements::PlayerHasGreatPerson>(), GameEffects::Requirements::PlayerHasGreatPerson::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GREAT_PERSON");
    check(AdjacentProbe<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>(plots), GameEffects::Requirements::PlotAdjacentTerrainTypeMatches::GetTypeName(),
          "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES");
    check(AdjacentProbe<GameEffects::Requirements::PlotAnyAdjacentResource>(plots), GameEffects::Requirements::PlotAnyAdjacentResource::GetTypeName(),
          "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE");
}
