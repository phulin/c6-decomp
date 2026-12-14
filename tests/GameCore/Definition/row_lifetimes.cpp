#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/belief_class.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"
#include "GameCore/Definition/month.hpp"
#include "GameCore/Definition/season.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace GameCore::Definition;

template<class Row>
void check_row() {
    static_assert(std::has_virtual_destructor_v<Row>);
    Row local;
    if (local.FindProperty(42)) throw std::runtime_error("bound stack row properties");
    std::unique_ptr<IProperties> heap = std::make_unique<Row>();
    if (heap->FindProperty(42) || dynamic_cast<Row*>(heap.get()) == nullptr)
        throw std::runtime_error("invalid heap row");
    heap.reset();
}
}

int main() {
    check_row<AgendaTrait>();
    check_row<AiBuildSpecialization>();
    check_row<AiEvent>();
    check_row<AiList>();
    check_row<AllianceEffect>();
    check_row<AllowedMove>();
    check_row<BarbarianAttackForce>();
    check_row<BarbarianTribeForce>();
    check_row<BarbarianTribe_MapCondition>();
    check_row<BarbarianTribe_MapConditionSet>();
    check_row<BarbarianTribe_UnitCondition>();
    check_row<BehaviorTree>();
    check_row<BeliefClass>();
    check_row<BoostHandler>();
    check_row<BuildingPrereq>();
    check_row<Calendar>();
    check_row<CityEvent>();
    check_row<CityName>();
    check_row<CivilizationLeader>();
    check_row<CivilizationTrait>();
    check_row<CommemorationModifiers>();
    check_row<ComplimentModifiers>();
    check_row<CongressAiChange>();
    check_row<CorporationName>();
    check_row<DiplomaticStartState>();
    check_row<DiplomaticStateTransition>();
    check_row<DiplomaticTrigger>();
    check_row<DiplomaticTriggeredTransition>();
    check_row<DiplomaticTriggers_RequiredState>();
    check_row<EmergencyGoalText>();
    check_row<EmergencyText>();
    check_row<ExclusiveAgenda>();
    check_row<FavoredReligion>();
    check_row<Feature_UnitMovement>();
    check_row<Flavor>();
    check_row<Gossip>();
    check_row<GovernorModifiers>();
    check_row<GovernorPromotionPrereq>();
    check_row<GovernorPromotionSet>();
    check_row<GreatWorkModifier>();
    check_row<GreatWork_ImprovementType>();
    check_row<HeroClass>();
    check_row<HeroClassProgression>();
    check_row<HeroClassUnitCommand>();
    check_row<Kind>();
    check_row<LeaderTrait>();
    check_row<MapTemperature>();
    check_row<MomentDataType>();
    check_row<MomentIllustration>();
    check_row<MomentIllustrationType>();
    check_row<Month>();
    check_row<NodeDefinition>();
    check_row<PlotEvalCondition>();
    check_row<PolicyModifier>();
    check_row<ProposalBlocker>();
    check_row<ProposalType>();
    check_row<RandomAgendaCivicTag>();
    check_row<RandomAgendaEraTag>();
    check_row<ResourceCorporation>();
    check_row<Resource_Distribution>();
    check_row<Resource_SeaLuxury>();
    check_row<Resource_SeaStrategic>();
    check_row<Resource_TradeRouteYield>();
    check_row<SavingType>();
    check_row<ScenarioSpecificCommand>();
    check_row<Season>();
    check_row<SecretSociety>();
    check_row<SettlementPreference>();
    check_row<StartBiasFeature>();
    check_row<StartBiasResource>();
    check_row<StartBiasRiver>();
    check_row<StartBiasTerrain>();
    check_row<Strategy>();
    check_row<StrategyCondition>();
    check_row<Strategy_Priority>();
    check_row<Strategy_YieldPriority>();
    check_row<TraitModifier>();
    check_row<TriggeredBehaviorTree>();
    check_row<TurnTimer>();
    check_row<Type>();
    check_row<UnitAbilityModifier>();
    check_row<UnitAiInfo>();
    check_row<UnitAiType>();
    check_row<Visibility_XP2>();
    check_row<VotingBlocker>();
    check_row<WMD>();
}
