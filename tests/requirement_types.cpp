#include "c6/requirements/game_effects_requirements_city_has_any_wonder.hpp"
#include "c6/requirements/game_effects_requirements_city_has_counterspy.hpp"
#include "c6/requirements/game_effects_requirements_city_has_resource_type_improved.hpp"
#include "c6/requirements/game_effects_requirements_city_is_producing_project.hpp"
#include "c6/requirements/game_effects_requirements_era_is.hpp"
#include "c6/requirements/game_effects_requirements_game_era_at_least.hpp"
#include "c6/requirements/game_effects_requirements_game_turn_at_least.hpp"
#include "c6/requirements/game_effects_requirements_player_environment.hpp"
#include "c6/requirements/game_effects_requirements_player_era_at_least.hpp"
#include "c6/requirements/game_effects_requirements_player_exploitation.hpp"
#include "c6/requirements/game_effects_requirements_player_has_at_least_num_buildings.hpp"
#include "c6/requirements/game_effects_requirements_player_has_comp_stomp_victory.hpp"
#include "c6/requirements/game_effects_requirements_player_has_feature.hpp"
#include "c6/requirements/game_effects_requirements_player_has_golden_horde_victory.hpp"
#include "c6/requirements/game_effects_requirements_player_has_highest_score.hpp"
#include "c6/requirements/game_effects_requirements_player_has_improvement.hpp"
#include "c6/requirements/game_effects_requirements_player_has_most_promotion_class.hpp"
#include "c6/requirements/game_effects_requirements_player_has_most_religion_followers.hpp"
#include "c6/requirements/game_effects_requirements_player_is_suzerain_of_x.hpp"
#include "c6/requirements/game_effects_requirements_player_meets_score_threshold.hpp"
#include "c6/requirements/game_effects_requirements_player_standing_army_lead.hpp"
#include "c6/requirements/game_effects_requirements_plot_improvement_tag_matches.hpp"
#include "c6/requirements/game_effects_requirements_plot_near_capital.hpp"
#include "c6/requirements/game_effects_requirements_plot_property_matches.hpp"
#include "c6/requirements/game_effects_requirements_plot_wonder_era.hpp"
#include "c6/requirements/game_effects_requirements_specific_leader_eliminated.hpp"
#include "c6/requirements/game_effects_requirements_team_has_ancient_rivals_victory.hpp"
#include "c6/requirements/game_effects_requirements_team_has_most_promotion_class.hpp"
#include "c6/requirements/game_effects_requirements_team_has_most_religion_followers.hpp"
#include "c6/requirements/game_effects_requirements_team_has_most_territory.hpp"
#include "c6/requirements/game_effects_requirements_unit_death_x_turns_ago.hpp"
#include "c6/requirements/game_effects_requirements_unit_has_ability.hpp"
#include "c6/requirements/game_effects_requirements_player_district_threshold.hpp"
#include "c6/requirements/game_effects_requirements_player_domination_victory.hpp"
#include "c6/requirements/game_effects_requirements_player_has_great_person.hpp"
#include "c6/requirements/game_effects_requirements_plot_adjacent_terrain_type_matches.hpp"
#include "c6/requirements/game_effects_requirements_plot_any_adjacent_resource.hpp"
#include "c6/requirements/game_effects_requirements_game_climate_change_level_at_least.hpp"
#include "construction_fixture.hpp"
#include "requirement_fixture.hpp"
#include "c6/terrain.hpp"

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
    c6::visibility::Manager sight{game.game};
    c6::harvest::World harvest{game.builder, sight};
    c6::terrain::Builder terrain{harvest, game.world};
    PlotConditions plots{terrain, {}};
    check(LeafProbe<CityHasAnyWonder>(), CityHasAnyWonder::GetTypeName(),
          "REQUIREMENT_CITY_HAS_ANY_WONDER");
    check(LeafProbe<CityHasCounterspy>(), CityHasCounterspy::GetTypeName(),
          "REQUIREMENT_CITY_HAS_COUNTERSPY");
    check(LeafProbe<CityHasResourceTypeImproved>(), CityHasResourceTypeImproved::GetTypeName(),
          "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED");
    check(LeafProbe<CityIsProducingProject>(), CityIsProducingProject::GetTypeName(),
          "REQUIREMENT_CITY_IS_PRODUCING_PROJECT");
    check(LeafProbe<EraIs>(), EraIs::GetTypeName(),
          "REQUIREMENT_ERA_IS");
    check(LeafProbe<PlayerEnvironment>(), PlayerEnvironment::GetTypeName(),
          "REQUIREMENT_PLAYER_ENVIRONMENT");
    check(LeafProbe<PlayerEraAtLeast>(), PlayerEraAtLeast::GetTypeName(),
          "REQUIREMENT_PLAYER_ERA_AT_LEAST");
    check(LeafProbe<PlayerExploitation>(), PlayerExploitation::GetTypeName(),
          "REQUIREMENT_PLAYER_EXPLOITATION");
    check(LeafProbe<PlayerHasAtLeastNumBuildings>(), PlayerHasAtLeastNumBuildings::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS");
    check(LeafProbe<PlayerHasCompStompVictory>(), PlayerHasCompStompVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY");
    check(LeafProbe<PlayerHasFeature>(), PlayerHasFeature::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_FEATURE");
    check(LeafProbe<PlayerHasGoldenHordeVictory>(), PlayerHasGoldenHordeVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY");
    check(LeafProbe<PlayerHasHighestScore>(), PlayerHasHighestScore::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE");
    check(LeafProbe<PlayerHasImprovement>(), PlayerHasImprovement::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_IMPROVEMENT");
    check(LeafProbe<PlayerHasMostPromotionClass>(), PlayerHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS");
    check(LeafProbe<PlayerHasMostReligionFollowers>(), PlayerHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS");
    check(LeafProbe<PlayerIsSuzerainOfX>(), PlayerIsSuzerainOfX::GetTypeName(),
          "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X");
    check(LeafProbe<PlayerMeetsScoreThreshold>(), PlayerMeetsScoreThreshold::GetTypeName(),
          "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD");
    check(LeafProbe<PlayerStandingArmyLead>(), PlayerStandingArmyLead::GetTypeName(),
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
    check(LeafProbe<TeamHasAncientRivalsVictory>(), TeamHasAncientRivalsVictory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY");
    check(LeafProbe<TeamHasMostPromotionClass>(), TeamHasMostPromotionClass::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS");
    check(LeafProbe<TeamHasMostReligionFollowers>(), TeamHasMostReligionFollowers::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS");
    check(LeafProbe<TeamHasMostTerritory>(), TeamHasMostTerritory::GetTypeName(),
          "REQUIREMENT_TEAM_HAS_MOST_TERRITORY");
    check(LeafProbe<UnitDeathXTurnsAgo>(), UnitDeathXTurnsAgo::GetTypeName(),
          "REQUIREMENT_UNITDEATH_X_TURNS_AGO");
    check(LeafProbe<UnitHasAbility>(), UnitHasAbility::GetTypeName(),
          "REQUIREMENT_UNIT_HAS_ABILITY");
    check(LeafProbe<PlayerDistrictThreshold>(), PlayerDistrictThreshold::GetTypeName(),
          "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD");
    check(LeafProbe<PlayerDominationVictory>(), PlayerDominationVictory::GetTypeName(),
          "REQUIREMENT_PLAYER_DOMINATION_VICTORY");
    check(LeafProbe<PlayerHasGreatPerson>(), PlayerHasGreatPerson::GetTypeName(),
          "REQUIREMENT_PLAYER_HAS_GREAT_PERSON");
    check(AdjacentProbe<PlotAdjacentTerrainTypeMatches>(plots), PlotAdjacentTerrainTypeMatches::GetTypeName(),
          "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES");
    check(AdjacentProbe<PlotAnyAdjacentResource>(plots), PlotAnyAdjacentResource::GetTypeName(),
          "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE");
}
