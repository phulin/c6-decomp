#include "GameCore/Definition/Repository.hpp"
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
#include "GameCore/Definition/adjacency_yield_change.hpp"
#include "GameCore/Definition/adjacent_appeal_yield_change.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/agenda_preferred_leader.hpp"
#include "GameCore/Definition/agenda_tag.hpp"
#include "GameCore/Definition/ai_operation_type.hpp"
#include "GameCore/Definition/ai_scout_use.hpp"
#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/appeal_housing_change.hpp"
#include "GameCore/Definition/barbarian_tribe.hpp"
#include "GameCore/Definition/barbarian_tribe_extra_unit.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/belief_class.hpp"
#include "GameCore/Definition/bonus_minor_starting_unit.hpp"
#include "GameCore/Definition/boost_name.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/building_build_charge_production.hpp"
#include "GameCore/Definition/building_citizen_yield_change.hpp"
#include "GameCore/Definition/building_condition.hpp"
#include "GameCore/Definition/building_great_person_point.hpp"
#include "GameCore/Definition/building_great_work.hpp"
#include "GameCore/Definition/building_replace.hpp"
#include "GameCore/Definition/building_resource_cost.hpp"
#include "GameCore/Definition/building_tourism_bomb_xp2.hpp"
#include "GameCore/Definition/building_yield_change.hpp"
#include "GameCore/Definition/building_yield_change_bonus_with_power.hpp"
#include "GameCore/Definition/building_yield_district_copy.hpp"
#include "GameCore/Definition/building_yield_per_era.hpp"
#include "GameCore/Definition/civic_prereq.hpp"
#include "GameCore/Definition/civic_random_cost.hpp"
#include "GameCore/Definition/civic_xp2.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/civilization_citizen_name.hpp"
#include "GameCore/Definition/civilization_level.hpp"
#include "GameCore/Definition/coastal_lowland.hpp"
#include "GameCore/Definition/commemoration_type.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/deal_item.hpp"
#include "GameCore/Definition/defeat.hpp"
#include "GameCore/Definition/deforestation_effect.hpp"
#include "GameCore/Definition/deforestation_level.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"
#include "GameCore/Definition/diplomatic_action_xp1.hpp"
#include "GameCore/Definition/diplomatic_action_xp2.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"
#include "GameCore/Definition/diplomatic_state_action.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"
#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "GameCore/Definition/diplomatic_visibility_source_xp1.hpp"
#include "GameCore/Definition/discussion.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/district_adjacency.hpp"
#include "GameCore/Definition/district_build_charge_production.hpp"
#include "GameCore/Definition/district_citizen_great_person_point.hpp"
#include "GameCore/Definition/district_citizen_yield_change.hpp"
#include "GameCore/Definition/district_great_person_point.hpp"
#include "GameCore/Definition/district_replace.hpp"
#include "GameCore/Definition/district_trade_route_yield.hpp"
#include "GameCore/Definition/district_xp2.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/emergency_alliance_xp2.hpp"
#include "GameCore/Definition/emergency_buff.hpp"
#include "GameCore/Definition/emergency_reward.hpp"
#include "GameCore/Definition/emergency_score_source.hpp"
#include "GameCore/Definition/era.hpp"
#include "GameCore/Definition/era_xp1.hpp"
#include "GameCore/Definition/era_xp2.hpp"
#include "GameCore/Definition/excluded_adjacency.hpp"
#include "GameCore/Definition/excluded_district.hpp"
#include "GameCore/Definition/excluded_great_person_class.hpp"
#include "GameCore/Definition/feature_adjacent_yield.hpp"
#include "GameCore/Definition/feature_floodplain.hpp"
#include "GameCore/Definition/feature_remove.hpp"
#include "GameCore/Definition/feature_xp2.hpp"
#include "GameCore/Definition/feature_yield_change.hpp"
#include "GameCore/Definition/game_speed_duration.hpp"
#include "GameCore/Definition/game_speed_scaling.hpp"
#include "GameCore/Definition/game_speed_turn.hpp"
#include "GameCore/Definition/goody_hut.hpp"
#include "GameCore/Definition/goody_hut_sub_type.hpp"
#include "GameCore/Definition/goody_hut_sub_type_xp2.hpp"
#include "GameCore/Definition/government_bonus_name.hpp"
#include "GameCore/Definition/government_slot.hpp"
#include "GameCore/Definition/government_slot_count.hpp"
#include "GameCore/Definition/government_tier.hpp"
#include "GameCore/Definition/government_xp2.hpp"
#include "GameCore/Definition/governor_promotion.hpp"
#include "GameCore/Definition/governor_promotion_condition.hpp"
#include "GameCore/Definition/governor_promotion_modifier.hpp"
#include "GameCore/Definition/governor_replace.hpp"
#include "GameCore/Definition/governor_xp2.hpp"
#include "GameCore/Definition/great_person_class.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/great_work.hpp"
#include "GameCore/Definition/great_work_mode.hpp"
#include "GameCore/Definition/great_work_object_type.hpp"
#include "GameCore/Definition/great_work_slot_type.hpp"
#include "GameCore/Definition/great_work_valid_sub_type.hpp"
#include "GameCore/Definition/great_work_yield_change.hpp"
#include "GameCore/Definition/happiness.hpp"
#include "GameCore/Definition/happiness_xp1.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/improvement_adjacency.hpp"
#include "GameCore/Definition/improvement_bonus_yield_change.hpp"
#include "GameCore/Definition/improvement_invalid_adjacent_feature.hpp"
#include "GameCore/Definition/improvement_mode.hpp"
#include "GameCore/Definition/improvement_tourism.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_resource.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"
#include "GameCore/Definition/improvement_valid_build_unit.hpp"
#include "GameCore/Definition/improvement_valid_feature.hpp"
#include "GameCore/Definition/improvement_valid_resource.hpp"
#include "GameCore/Definition/improvement_valid_terrain.hpp"
#include "GameCore/Definition/improvement_yield_change.hpp"
#include "GameCore/Definition/improvement_yields_outside_territory.hpp"
#include "GameCore/Definition/leader.hpp"
#include "GameCore/Definition/leader_xp2.hpp"
#include "GameCore/Definition/loyalty_level.hpp"
#include "GameCore/Definition/major_starting_unit.hpp"
#include "GameCore/Definition/map.hpp"
#include "GameCore/Definition/map_great_person_class.hpp"
#include "GameCore/Definition/map_xp2.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "GameCore/Definition/moment.hpp"
#include "GameCore/Definition/month.hpp"
#include "GameCore/Definition/mutually_exclusive_building.hpp"
#include "GameCore/Definition/mutually_exclusive_district.hpp"
#include "GameCore/Definition/named_desert.hpp"
#include "GameCore/Definition/named_desert_civilization.hpp"
#include "GameCore/Definition/named_lake.hpp"
#include "GameCore/Definition/named_lake_civilization.hpp"
#include "GameCore/Definition/named_mountain.hpp"
#include "GameCore/Definition/named_mountain_civilization.hpp"
#include "GameCore/Definition/named_ocean.hpp"
#include "GameCore/Definition/named_ocean_civilization.hpp"
#include "GameCore/Definition/named_river.hpp"
#include "GameCore/Definition/named_river_civilization.hpp"
#include "GameCore/Definition/named_sea.hpp"
#include "GameCore/Definition/named_sea_civilization.hpp"
#include "GameCore/Definition/named_volcano.hpp"
#include "GameCore/Definition/named_volcano_civilization.hpp"
#include "GameCore/Definition/notification.hpp"
#include "GameCore/Definition/obsolete_policy.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/policy_government_exclusive_xp2.hpp"
#include "GameCore/Definition/policy_xp1.hpp"
#include "GameCore/Definition/prevailing_wind.hpp"
#include "GameCore/Definition/project_building_cost.hpp"
#include "GameCore/Definition/project_great_person_point.hpp"
#include "GameCore/Definition/project_mode.hpp"
#include "GameCore/Definition/project_prereq.hpp"
#include "GameCore/Definition/project_resource_cost.hpp"
#include "GameCore/Definition/project_xp1.hpp"
#include "GameCore/Definition/project_xp2.hpp"
#include "GameCore/Definition/project_yield_conversion.hpp"
#include "GameCore/Definition/pseudo_yield.hpp"
#include "GameCore/Definition/quest.hpp"
#include "GameCore/Definition/random_agenda.hpp"
#include "GameCore/Definition/random_agenda_for_civic.hpp"
#include "GameCore/Definition/random_agenda_in_era.hpp"
#include "GameCore/Definition/random_agenda_xp2.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/random_event_damage.hpp"
#include "GameCore/Definition/random_event_damaged_unit.hpp"
#include "GameCore/Definition/random_event_feature.hpp"
#include "GameCore/Definition/random_event_frequency.hpp"
#include "GameCore/Definition/random_event_improvement_placement.hpp"
#include "GameCore/Definition/random_event_notification.hpp"
#include "GameCore/Definition/random_event_pillaged_building.hpp"
#include "GameCore/Definition/random_event_pillaged_district.hpp"
#include "GameCore/Definition/random_event_pillaged_improvement.hpp"
#include "GameCore/Definition/random_event_terrain.hpp"
#include "GameCore/Definition/random_event_yield.hpp"
#include "GameCore/Definition/realism_setting.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/resolution_effect.hpp"
#include "GameCore/Definition/resource_condition.hpp"
#include "GameCore/Definition/resource_harvest.hpp"
#include "GameCore/Definition/resource_industry.hpp"
#include "GameCore/Definition/resource_yield_change.hpp"
#include "GameCore/Definition/route_valid_build_unit.hpp"
#include "GameCore/Definition/scoring_category.hpp"
#include "GameCore/Definition/season.hpp"
#include "GameCore/Definition/start_era_xp2.hpp"
#include "GameCore/Definition/starting_boosted_civic.hpp"
#include "GameCore/Definition/starting_boosted_technology.hpp"
#include "GameCore/Definition/starting_building.hpp"
#include "GameCore/Definition/starting_civic.hpp"
#include "GameCore/Definition/starting_government.hpp"
#include "GameCore/Definition/target_type.hpp"
#include "GameCore/Definition/technology_prereq.hpp"
#include "GameCore/Definition/technology_random_cost.hpp"
#include "GameCore/Definition/technology_xp2.hpp"
#include "GameCore/Definition/terrain_class.hpp"
#include "GameCore/Definition/terrain_yield_change.hpp"
#include "GameCore/Definition/trait.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_building_prereq.hpp"
#include "GameCore/Definition/unit_capture.hpp"
#include "GameCore/Definition/unit_command.hpp"
#include "GameCore/Definition/unit_mode.hpp"
#include "GameCore/Definition/unit_operation_xp2.hpp"
#include "GameCore/Definition/unit_promotion.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"
#include "GameCore/Definition/unit_promotion_prereq.hpp"
#include "GameCore/Definition/unit_rebellion_tag.hpp"
#include "GameCore/Definition/unit_replace.hpp"
#include "GameCore/Definition/unit_retreat_xp1.hpp"
#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "GameCore/Definition/unit_upgrade.hpp"
#include "GameCore/Definition/unit_xp2.hpp"
#include "GameCore/Definition/victory.hpp"
#include "GameCore/Definition/visibility.hpp"
#include "GameCore/Definition/war.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/builder/builder.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/civics/civics.hpp"
#include "c6/congress/congress.hpp"
#include "c6/governors/governors.hpp"
#include "c6/growth.hpp"
#include "c6/influence/influence.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/policies/policies.hpp"
#include "c6/research/research.hpp"
#include "c6/stockpile.hpp"
#include "c6/turn.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/victory/team_victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a250
Repository::Repository() = default;

// Linux XP2 RVA 0x220b180
Repository::~Repository() = default;

// XP2 pending 0x220c0b0
void Repository::Initialize(Database::IDatabaseConnection1 * db) {
    /* XP2 assembly
    0x220c0b0: push   rbp
    0x220c0b1: push   r15
    0x220c0b3: push   r14
    0x220c0b5: push   r13
    0x220c0b7: push   r12
    0x220c0b9: push   rbx
    0x220c0ba: sub    rsp,0xa28
    0x220c0c1: mov    r13,rsi
    0x220c0c4: mov    r15,rdi
    0x220c0c7: lea    rbx,[rsp+0xa20]
    0x220c0cf: mov    rdi,rbx
    0x220c0d2: call   1e14370 <GameCore::Definition::DefinitionCollectionBuilder::DefinitionCollectionBuilder(Database::IDatabaseConnection1*)@plt>
    0x220c0d7: mov    rdi,rbx
    0x220c0da: mov    rsi,r15
    0x220c0dd: call   1ea1910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&)@plt>
    0x220c0e2: lea    rsi,[r15+0x18]
    0x220c0e6: mov    QWORD PTR [rsp+0x2a0],rsi
    0x220c0ee: mov    rdi,rbx
    0x220c0f1: call   1e62cb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&)@plt>
    0x220c0f6: lea    rsi,[r15+0x30]
    0x220c0fa: mov    QWORD PTR [rsp+0xb8],rsi
    0x220c102: mov    rdi,rbx
    0x220c105: call   1ebeab0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&)@plt>
    0x220c10a: lea    rsi,[r15+0x60]
    0x220c10e: mov    QWORD PTR [rsp+0x298],rsi
    0x220c116: mov    rdi,rbx
    0x220c119: call   1e75400 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&)@plt>
    0x220c11e: lea    rsi,[r15+0x78]
    0x220c122: mov    QWORD PTR [rsp+0x2c8],rsi
    0x220c12a: mov    rdi,rbx
    0x220c12d: call   1ef5050 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&)@plt>
    0x220c132: lea    rsi,[r15+0xa8]
    0x220c139: mov    QWORD PTR [rsp+0xa18],rsi
    0x220c141: mov    rdi,rbx
    0x220c144: call   1e4d770 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>&)@plt>
    0x220c149: lea    rsi,[r15+0xc0]
    0x220c150: mov    QWORD PTR [rsp+0x538],rsi
    0x220c158: mov    rdi,rbx
    0x220c15b: call   1e03240 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&)@plt>
    0x220c160: lea    rsi,[r15+0xd8]
    0x220c167: mov    QWORD PTR [rsp+0x578],rsi
    0x220c16f: mov    rdi,rbx
    0x220c172: call   1f71320 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>&)@plt>
    0x220c177: lea    rsi,[r15+0x108]
    0x220c17e: mov    QWORD PTR [rsp+0x530],rsi
    0x220c186: mov    rdi,rbx
    0x220c189: call   1f0dfb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&)@plt>
    0x220c18e: lea    rsi,[r15+0x120]
    0x220c195: mov    QWORD PTR [rsp+0xa10],rsi
    0x220c19d: mov    rdi,rbx
    0x220c1a0: call   1e56a40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>&)@plt>
    0x220c1a5: lea    rsi,[r15+0x150]
    0x220c1ac: mov    QWORD PTR [rsp+0xa08],rsi
    0x220c1b4: mov    rdi,rbx
    0x220c1b7: call   1e0a500 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>&)@plt>
    0x220c1bc: lea    rsi,[r15+0x180]
    0x220c1c3: mov    QWORD PTR [rsp+0x148],rsi
    0x220c1cb: mov    rdi,rbx
    0x220c1ce: call   1f5cdc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&)@plt>
    0x220c1d3: lea    rsi,[r15+0x1b0]
    0x220c1da: mov    QWORD PTR [rsp+0xa00],rsi
    0x220c1e2: mov    rdi,rbx
    0x220c1e5: call   1eda270 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>&)@plt>
    0x220c1ea: lea    rsi,[r15+0x1c8]
    0x220c1f1: mov    QWORD PTR [rsp+0x9f8],rsi
    0x220c1f9: mov    rdi,rbx
    0x220c1fc: call   1e3cd60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>&)@plt>
    0x220c201: lea    rsi,[r15+0x1f8]
    0x220c208: mov    QWORD PTR [rsp+0x6f0],rsi
    0x220c210: mov    rdi,rbx
    0x220c213: call   1e21250 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>&)@plt>
    0x220c218: lea    rsi,[r15+0x210]
    0x220c21f: mov    QWORD PTR [rsp+0x528],rsi
    0x220c227: mov    rdi,rbx
    0x220c22a: call   1f3e3a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&)@plt>
    0x220c22f: lea    rsi,[r15+0x240]
    0x220c236: mov    QWORD PTR [rsp+0x520],rsi
    0x220c23e: mov    rdi,rbx
    0x220c241: call   1e00d40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&)@plt>
    0x220c246: lea    rsi,[r15+0x270]
    0x220c24d: mov    QWORD PTR [rsp+0x9f0],rsi
    0x220c255: mov    rdi,rbx
    0x220c258: call   1edfde0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>&)@plt>
    0x220c25d: lea    rsi,[r15+0x288]
    0x220c264: mov    QWORD PTR [rsp+0x6e8],rsi
    0x220c26c: mov    rdi,rbx
    0x220c26f: call   1f6ed90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&)@plt>
    0x220c274: lea    rsi,[r15+0x2a0]
    0x220c27b: mov    QWORD PTR [rsp+0x540],rsi
    0x220c283: mov    rdi,rbx
    0x220c286: call   1eb8540 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&)@plt>
    0x220c28b: lea    rsi,[r15+0x2d0]
    0x220c292: mov    QWORD PTR [rsp+0x9e8],rsi
    0x220c29a: mov    rdi,rbx
    0x220c29d: call   1f6c8f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>&)@plt>
    0x220c2a2: lea    rsi,[r15+0x2e8]
    0x220c2a9: mov    QWORD PTR [rsp+0x9e0],rsi
    0x220c2b1: mov    rdi,rbx
    0x220c2b4: call   1e2cdb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>&)@plt>
    0x220c2b9: lea    rsi,[r15+0x300]
    0x220c2c0: mov    QWORD PTR [rsp+0x548],rsi
    0x220c2c8: mov    rdi,rbx
    0x220c2cb: call   1eaa590 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&)@plt>
    0x220c2d0: lea    rsi,[r15+0x330]
    0x220c2d7: mov    QWORD PTR [rsp+0x2d0],rsi
    0x220c2df: mov    rdi,rbx
    0x220c2e2: call   1e5b1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&)@plt>
    0x220c2e7: lea    rsi,[r15+0x348]
    0x220c2ee: mov    QWORD PTR [rsp+0x6e0],rsi
    0x220c2f6: mov    rdi,rbx
    0x220c2f9: call   1f3c350 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&)@plt>
    0x220c2fe: lea    rsi,[r15+0x378]
    0x220c305: mov    QWORD PTR [rsp+0x6d8],rsi
    0x220c30d: mov    rdi,rbx
    0x220c310: call   1ef2bb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>&)@plt>
    0x220c315: lea    rsi,[r15+0x3a8]
    0x220c31c: mov    QWORD PTR [rsp+0xc8],rsi
    0x220c324: mov    rdi,rbx
    0x220c327: call   1fb4920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&)@plt>
    0x220c32c: lea    rsi,[r15+0x3c0]
    0x220c333: mov    QWORD PTR [rsp+0xf8],rsi
    0x220c33b: mov    rdi,rbx
    0x220c33e: call   1dfea40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&)@plt>
    0x220c343: lea    rsi,[r15+0x3d8]
    0x220c34a: mov    QWORD PTR [rsp+0x6d0],rsi
    0x220c352: mov    rdi,rbx
    0x220c355: call   1ebcd30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&)@plt>
    0x220c35a: lea    rsi,[r15+0x3f0]
    0x220c361: mov    QWORD PTR [rsp+0x278],rsi
    0x220c369: mov    rdi,rbx
    0x220c36c: call   1edd380 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>&)@plt>
    0x220c371: lea    rsi,[r15+0x420]
    0x220c378: mov    QWORD PTR [rsp+0x50],rsi
    0x220c37d: mov    rdi,rbx
    0x220c380: call   1e515f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&)@plt>
    0x220c385: lea    rsi,[r15+0x450]
    0x220c38c: mov    QWORD PTR [rsp+0x9d8],rsi
    0x220c394: mov    rdi,rbx
    0x220c397: call   1e5dc70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>&)@plt>
    0x220c39c: lea    rsi,[r15+0x468]
    0x220c3a3: mov    QWORD PTR [rsp+0x248],rsi
    0x220c3ab: mov    rdi,rbx
    0x220c3ae: call   1eb3d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&)@plt>
    0x220c3b3: lea    rsi,[r15+0x480]
    0x220c3ba: mov    QWORD PTR [rsp+0x240],rsi
    0x220c3c2: mov    rdi,rbx
    0x220c3c5: call   1efb040 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&)@plt>
    0x220c3ca: lea    rsi,[r15+0x498]
    0x220c3d1: mov    QWORD PTR [rsp+0x238],rsi
    0x220c3d9: mov    rdi,rbx
    0x220c3dc: call   1eeec70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&)@plt>
    0x220c3e1: lea    rsi,[r15+0x4b0]
    0x220c3e8: mov    QWORD PTR [rsp+0x458],rsi
    0x220c3f0: mov    rdi,rbx
    0x220c3f3: call   1f27860 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&)@plt>
    0x220c3f8: lea    rsi,[r15+0x4c8]
    0x220c3ff: mov    QWORD PTR [rsp+0x6c8],rsi
    0x220c407: mov    rdi,rbx
    0x220c40a: call   1e81cc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&)@plt>
    0x220c40f: lea    rsi,[r15+0x4f8]
    0x220c416: mov    QWORD PTR [rsp+0x450],rsi
    0x220c41e: mov    rdi,rbx
    0x220c421: call   1ef9800 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&)@plt>
    0x220c426: lea    rsi,[r15+0x528]
    0x220c42d: mov    QWORD PTR [rsp+0x448],rsi
    0x220c435: mov    rdi,rbx
    0x220c438: call   1f4b680 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&)@plt>
    0x220c43d: lea    rsi,[r15+0x540]
    0x220c444: mov    QWORD PTR [rsp+0x6b0],rsi
    0x220c44c: mov    rdi,rbx
    0x220c44f: call   1e3a970 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&)@plt>
    0x220c454: lea    rsi,[r15+0x558]
    0x220c45b: mov    QWORD PTR [rsp+0x220],rsi
    0x220c463: mov    rdi,rbx
    0x220c466: call   1f6e150 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&)@plt>
    0x220c46b: lea    rsi,[r15+0x570]
    0x220c472: mov    QWORD PTR [rsp+0x6c0],rsi
    0x220c47a: mov    rdi,rbx
    0x220c47d: call   1fb6f50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>&)@plt>
    0x220c482: lea    rsi,[r15+0x588]
    0x220c489: mov    QWORD PTR [rsp+0x6b8],rsi
    0x220c491: mov    rdi,rbx
    0x220c494: call   1f89cc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&)@plt>
    0x220c499: lea    rsi,[r15+0x5b8]
    0x220c4a0: mov    QWORD PTR [rsp+0x440],rsi
    0x220c4a8: mov    rdi,rbx
    0x220c4ab: call   1f8d170 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&)@plt>
    0x220c4b0: lea    rsi,[r15+0x5d0]
    0x220c4b7: mov    QWORD PTR [rsp+0x218],rsi
    0x220c4bf: mov    rdi,rbx
    0x220c4c2: call   1f5afa0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&)@plt>
    0x220c4c7: lea    rsi,[r15+0x5e8]
    0x220c4ce: mov    QWORD PTR [rsp+0x9d0],rsi
    0x220c4d6: mov    rdi,rbx
    0x220c4d9: call   1e53e80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>&)@plt>
    0x220c4de: lea    rsi,[r15+0x618]
    0x220c4e5: mov    QWORD PTR [rsp+0x9c8],rsi
    0x220c4ed: mov    rdi,rbx
    0x220c4f0: call   1e17330 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>&)@plt>
    0x220c4f5: lea    rsi,[r15+0x648]
    0x220c4fc: mov    QWORD PTR [rsp+0x6a8],rsi
    0x220c504: mov    rdi,rbx
    0x220c507: call   1f15bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>&)@plt>
    0x220c50c: lea    rsi,[r15+0x660]
    0x220c513: mov    QWORD PTR [rsp+0x18],rsi
    0x220c518: mov    rdi,rbx
    0x220c51b: call   1e3aac0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&)@plt>
    0x220c520: lea    rsi,[r15+0x690]
    0x220c527: mov    QWORD PTR [rsp+0x9c0],rsi
    0x220c52f: mov    rdi,rbx
    0x220c532: call   1e898c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>&)@plt>
    0x220c537: lea    rsi,[r15+0x6c0]
    0x220c53e: mov    QWORD PTR [rsp+0x3d0],rsi
    0x220c546: mov    rdi,rbx
    0x220c549: call   1f88e40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&)@plt>
    0x220c54e: lea    rsi,[r15+0x6d8]
    0x220c555: mov    QWORD PTR [rsp+0x6a0],rsi
    0x220c55d: mov    rdi,rbx
    0x220c560: call   1f97bb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&)@plt>
    0x220c565: lea    rsi,[r15+0x6f0]
    0x220c56c: mov    QWORD PTR [rsp+0x80],rsi
    0x220c574: mov    rdi,rbx
    0x220c577: call   1f22b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&)@plt>
    0x220c57c: lea    rsi,[r15+0x720]
    0x220c583: mov    QWORD PTR [rsp+0x698],rsi
    0x220c58b: mov    rdi,rbx
    0x220c58e: call   1f75910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>&)@plt>
    0x220c593: lea    rsi,[r15+0x738]
    0x220c59a: mov    QWORD PTR [rsp+0x9b8],rsi
    0x220c5a2: mov    rdi,rbx
    0x220c5a5: call   1ebaa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>&)@plt>
    0x220c5aa: lea    rsi,[r15+0x750]
    0x220c5b1: mov    QWORD PTR [rsp+0xd8],rsi
    0x220c5b9: mov    rdi,rbx
    0x220c5bc: call   1efb920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&)@plt>
    0x220c5c1: lea    rsi,[r15+0x780]
    0x220c5c8: mov    QWORD PTR [rsp+0x9b0],rsi
    0x220c5d0: mov    rdi,rbx
    0x220c5d3: call   1fb2300 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>&)@plt>
    0x220c5d8: lea    rsi,[r15+0x798]
    0x220c5df: mov    QWORD PTR [rsp+0x9a8],rsi
    0x220c5e7: mov    rdi,rbx
    0x220c5ea: call   1f1ae70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>&)@plt>
    0x220c5ef: lea    rsi,[r15+0x7c8]
    0x220c5f6: mov    QWORD PTR [rsp+0x690],rsi
    0x220c5fe: mov    rdi,rbx
    0x220c601: call   1e6a5a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>&)@plt>
    0x220c606: lea    rsi,[r15+0x7e0]
    0x220c60d: mov    QWORD PTR [rsp+0x1c0],rsi
    0x220c615: mov    rdi,rbx
    0x220c618: call   1e7b7c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&)@plt>
    0x220c61d: lea    rsi,[r15+0x810]
    0x220c624: mov    QWORD PTR [rsp+0x688],rsi
    0x220c62c: mov    rdi,rbx
    0x220c62f: call   1e57f40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>&)@plt>
    0x220c634: lea    rsi,[r15+0x828]
    0x220c63b: mov    QWORD PTR [rsp+0xf0],rsi
    0x220c643: mov    rdi,rbx
    0x220c646: call   1e01ad0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&)@plt>
    0x220c64b: lea    rsi,[r15+0x840]
    0x220c652: mov    QWORD PTR [rsp+0x9a0],rsi
    0x220c65a: mov    rdi,rbx
    0x220c65d: call   1f3e230 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>&)@plt>
    0x220c662: lea    rsi,[r15+0x870]
    0x220c669: mov    QWORD PTR [rsp+0x998],rsi
    0x220c671: mov    rdi,rbx
    0x220c674: call   1ebff80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>&)@plt>
    0x220c679: lea    rsi,[r15+0x888]
    0x220c680: mov    QWORD PTR [rsp+0x990],rsi
    0x220c688: mov    rdi,rbx
    0x220c68b: call   1e45460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>&)@plt>
    0x220c690: lea    rsi,[r15+0x8b8]
    0x220c697: mov    QWORD PTR [rsp+0x988],rsi
    0x220c69f: mov    rdi,rbx
    0x220c6a2: call   1f851b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>&)@plt>
    0x220c6a7: lea    rsi,[r15+0x8e8]
    0x220c6ae: mov    QWORD PTR [rsp+0x980],rsi
    0x220c6b6: mov    rdi,rbx
    0x220c6b9: call   1e44be0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>&)@plt>
    0x220c6be: lea    rsi,[r15+0x918]
    0x220c6c5: mov    QWORD PTR [rsp+0x978],rsi
    0x220c6cd: mov    rdi,rbx
    0x220c6d0: call   1f0d940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>&)@plt>
    0x220c6d5: lea    rsi,[r15+0x948]
    0x220c6dc: mov    QWORD PTR [rsp+0xa0],rsi
    0x220c6e4: mov    rdi,rbx
    0x220c6e7: call   1e29220 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>&)@plt>
    0x220c6ec: lea    rsi,[r15+0x978]
    0x220c6f3: mov    QWORD PTR [rsp+0x1c8],rsi
    0x220c6fb: mov    rdi,rbx
    0x220c6fe: call   1e158c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&)@plt>
    0x220c703: lea    rsi,[r15+0x9a8]
    0x220c70a: mov    QWORD PTR [rsp+0x3c8],rsi
    0x220c712: mov    rdi,rbx
    0x220c715: call   1e55a60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&)@plt>
    0x220c71a: lea    rsi,[r15+0x9d8]
    0x220c721: mov    QWORD PTR [rsp+0x970],rsi
    0x220c729: mov    rdi,rbx
    0x220c72c: call   1ebfa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>&)@plt>
    0x220c731: lea    rsi,[r15+0xa08]
    0x220c738: mov    QWORD PTR [rsp+0x1d0],rsi
    0x220c740: mov    rdi,rbx
    0x220c743: call   1f2a0a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&)@plt>
    0x220c748: lea    rsi,[r15+0xa20]
    0x220c74f: mov    QWORD PTR [rsp+0x378],rsi
    0x220c757: mov    rdi,rbx
    0x220c75a: call   1e1c730 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&)@plt>
    0x220c75f: lea    rsi,[r15+0xa50]
    0x220c766: mov    QWORD PTR [rsp+0x3c0],rsi
    0x220c76e: mov    rdi,rbx
    0x220c771: call   1fb0d50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&)@plt>
    0x220c776: lea    rsi,[r15+0xa68]
    0x220c77d: mov    QWORD PTR [rsp+0x3b8],rsi
    0x220c785: mov    rdi,rbx
    0x220c788: call   1ebb110 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&)@plt>
    0x220c78d: lea    rsi,[r15+0xa80]
    0x220c794: mov    QWORD PTR [rsp+0x3a8],rsi
    0x220c79c: mov    rdi,rbx
    0x220c79f: call   1f782e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&)@plt>
    0x220c7a4: lea    rsi,[r15+0xab0]
    0x220c7ab: mov    QWORD PTR [rsp+0x3b0],rsi
    0x220c7b3: mov    rdi,rbx
    0x220c7b6: call   1e912f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&)@plt>
    0x220c7bb: lea    rsi,[r15+0xac8]
    0x220c7c2: mov    QWORD PTR [rsp+0x680],rsi
    0x220c7ca: mov    rdi,rbx
    0x220c7cd: call   1f02a50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&)@plt>
    0x220c7d2: lea    rsi,[r15+0xae0]
    0x220c7d9: mov    QWORD PTR [rsp+0x3a0],rsi
    0x220c7e1: mov    rdi,rbx
    0x220c7e4: call   1e49560 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&)@plt>
    0x220c7e9: lea    rsi,[r15+0xb10]
    0x220c7f0: mov    QWORD PTR [rsp+0x678],rsi
    0x220c7f8: mov    rdi,rbx
    0x220c7fb: call   1e7cc60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&)@plt>
    0x220c800: lea    rsi,[r15+0xb40]
    0x220c807: mov    QWORD PTR [rsp+0xe8],rsi
    0x220c80f: mov    rdi,rbx
    0x220c812: call   1e86580 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&)@plt>
    0x220c817: lea    rsi,[r15+0xb70]
    0x220c81e: mov    QWORD PTR [rsp+0x30],rsi
    0x220c823: mov    rdi,rbx
    0x220c826: call   1f9ece0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&)@plt>
    0x220c82b: lea    rsi,[r15+0xba0]
    0x220c832: mov    QWORD PTR [rsp+0x318],rsi
    0x220c83a: mov    rdi,rbx
    0x220c83d: call   1e186d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&)@plt>
    0x220c842: lea    rsi,[r15+0xbb8]
    0x220c849: mov    QWORD PTR [rsp+0x968],rsi
    0x220c851: mov    rdi,rbx
    0x220c854: call   1ee27c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>&)@plt>
    0x220c859: lea    rsi,[r15+0xbd0]
    0x220c860: mov    QWORD PTR [rsp+0x178],rsi
    0x220c868: mov    rdi,rbx
    0x220c86b: call   1ece470 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&)@plt>
    0x220c870: lea    rsi,[r15+0xbe8]
    0x220c877: mov    QWORD PTR [rsp+0x170],rsi
    0x220c87f: mov    rdi,rbx
    0x220c882: call   1f1b2c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&)@plt>
    0x220c887: lea    rsi,[r15+0xc00]
    0x220c88e: mov    QWORD PTR [rsp+0x168],rsi
    0x220c896: mov    rdi,rbx
    0x220c899: call   1fad9e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&)@plt>
    0x220c89e: lea    rsi,[r15+0xc18]
    0x220c8a5: mov    QWORD PTR [rsp+0x160],rsi
    0x220c8ad: mov    rdi,rbx
    0x220c8b0: call   1f0fd80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&)@plt>
    0x220c8b5: lea    rsi,[r15+0xc30]
    0x220c8bc: mov    QWORD PTR [rsp+0x960],rsi
    0x220c8c4: mov    rdi,rbx
    0x220c8c7: call   1f460e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>&)@plt>
    0x220c8cc: lea    rsi,[r15+0xc60]
    0x220c8d3: mov    QWORD PTR [rsp+0x158],rsi
    0x220c8db: mov    rdi,rbx
    0x220c8de: call   1e0e030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&)@plt>
    0x220c8e3: lea    rsi,[r15+0xc90]
    0x220c8ea: mov    QWORD PTR [rsp+0x150],rsi
    0x220c8f2: mov    rdi,rbx
    0x220c8f5: call   1fa6100 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&)@plt>
    0x220c8fa: lea    rsi,[r15+0xcc0]
    0x220c901: mov    QWORD PTR [rsp+0x310],rsi
    0x220c909: mov    rdi,rbx
    0x220c90c: call   1e8af60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&)@plt>
    0x220c911: lea    rsi,[r15+0xcf0]
    0x220c918: mov    QWORD PTR [rsp+0x308],rsi
    0x220c920: mov    rdi,rbx
    0x220c923: call   1e50bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&)@plt>
    0x220c928: lea    rsi,[r15+0xd08]
    0x220c92f: mov    QWORD PTR [rsp+0x670],rsi
    0x220c937: mov    rdi,rbx
    0x220c93a: call   1e22d70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>&)@plt>
    0x220c93f: lea    rsi,[r15+0xd38]
    0x220c946: mov    QWORD PTR [rsp+0x668],rsi
    0x220c94e: mov    rdi,rbx
    0x220c951: call   1f99310 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>&)@plt>
    0x220c956: lea    rsi,[r15+0xd50]
    0x220c95d: mov    QWORD PTR [rsp+0x2f8],rsi
    0x220c965: mov    rdi,rbx
    0x220c968: call   1eb40b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>&)@plt>
    0x220c96d: lea    rsi,[r15+0xd80]
    0x220c974: mov    QWORD PTR [rsp+0x660],rsi
    0x220c97c: mov    rdi,rbx
    0x220c97f: call   1f80020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>&)@plt>
    0x220c984: lea    rsi,[r15+0xdb0]
    0x220c98b: mov    QWORD PTR [rsp+0x20],rsi
    0x220c990: mov    rdi,rbx
    0x220c993: call   1f96bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&)@plt>
    0x220c998: lea    rsi,[r15+0xde0]
    0x220c99f: mov    QWORD PTR [rsp+0x958],rsi
    0x220c9a7: mov    rdi,rbx
    0x220c9aa: call   1ec3780 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>&)@plt>
    0x220c9af: lea    rsi,[r15+0xe10]
    0x220c9b6: mov    QWORD PTR [rsp+0x950],rsi
    0x220c9be: mov    rdi,rbx
    0x220c9c1: call   1f2eb60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>&)@plt>
    0x220c9c6: lea    rsi,[r15+0xe40]
    0x220c9cd: mov    QWORD PTR [rsp+0x658],rsi
    0x220c9d5: mov    rdi,rbx
    0x220c9d8: call   1fa9f30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&)@plt>
    0x220c9dd: lea    rsi,[r15+0xe58]
    0x220c9e4: mov    QWORD PTR [rsp+0x2f0],rsi
    0x220c9ec: mov    rdi,rbx
    0x220c9ef: call   1e3cc20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&)@plt>
    0x220c9f4: lea    rsi,[r15+0xe70]
    0x220c9fb: mov    QWORD PTR [rsp+0x180],rsi
    0x220ca03: mov    rdi,rbx
    0x220ca06: call   1f4f9f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&)@plt>
    0x220ca0b: lea    rsi,[r15+0xe88]
    0x220ca12: mov    QWORD PTR [rsp+0x320],rsi
    0x220ca1a: mov    rdi,rbx
    0x220ca1d: call   1e63760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&)@plt>
    0x220ca22: lea    rsi,[r15+0xea0]
    0x220ca29: mov    QWORD PTR [rsp+0x948],rsi
    0x220ca31: mov    rdi,rbx
    0x220ca34: call   1efe9c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>&)@plt>
    0x220ca39: lea    rsi,[r15+0xeb8]
    0x220ca40: mov    QWORD PTR [rsp+0x48],rsi
    0x220ca45: mov    rdi,rbx
    0x220ca48: call   1f044e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&)@plt>
    0x220ca4d: lea    rsi,[r15+0xee8]
    0x220ca54: mov    QWORD PTR [rsp+0x328],rsi
    0x220ca5c: mov    rdi,rbx
    0x220ca5f: call   1e68b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&)@plt>
    0x220ca64: lea    rsi,[r15+0xf00]
    0x220ca6b: mov    QWORD PTR [rsp+0x940],rsi
    0x220ca73: mov    rdi,rbx
    0x220ca76: call   1f6acc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>&)@plt>
    0x220ca7b: lea    rsi,[r15+0xf30]
    0x220ca82: mov    QWORD PTR [rsp+0x188],rsi
    0x220ca8a: mov    rdi,rbx
    0x220ca8d: call   1f9fc90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&)@plt>
    0x220ca92: lea    rsi,[r15+0xf48]
    0x220ca99: mov    QWORD PTR [rsp+0x650],rsi
    0x220caa1: mov    rdi,rbx
    0x220caa4: call   1f40330 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>&)@plt>
    0x220caa9: lea    rsi,[r15+0xf78]
    0x220cab0: mov    QWORD PTR [rsp+0x938],rsi
    0x220cab8: mov    rdi,rbx
    0x220cabb: call   1e3dc00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>&)@plt>
    0x220cac0: lea    rsi,[r15+0xfa8]
    0x220cac7: mov    QWORD PTR [rsp+0x348],rsi
    0x220cacf: mov    rdi,rbx
    0x220cad2: call   1eda200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&)@plt>
    0x220cad7: lea    rsi,[r15+0xfc0]
    0x220cade: mov    QWORD PTR [rsp+0x930],rsi
    0x220cae6: mov    rdi,rbx
    0x220cae9: call   1f38b70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>&)@plt>
    0x220caee: lea    rsi,[r15+0xff0]
    0x220caf5: mov    QWORD PTR [rsp+0x368],rsi
    0x220cafd: mov    rdi,rbx
    0x220cb00: call   1f44ea0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&)@plt>
    0x220cb05: lea    rsi,[r15+0x1020]
    0x220cb0c: mov    QWORD PTR [rsp+0x648],rsi
    0x220cb14: mov    rdi,rbx
    0x220cb17: call   1ef0c20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>&)@plt>
    0x220cb1c: lea    rsi,[r15+0x1038]
    0x220cb23: mov    QWORD PTR [rsp+0x350],rsi
    0x220cb2b: mov    rdi,rbx
    0x220cb2e: call   1e53030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&)@plt>
    0x220cb33: lea    rsi,[r15+0x1068]
    0x220cb3a: mov    QWORD PTR [rsp+0x358],rsi
    0x220cb42: mov    rdi,rbx
    0x220cb45: call   1f9cc40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&)@plt>
    0x220cb4a: lea    rsi,[r15+0x1080]
    0x220cb51: mov    QWORD PTR [rsp+0x360],rsi
    0x220cb59: mov    rdi,rbx
    0x220cb5c: call   1e63a40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&)@plt>
    0x220cb61: lea    rsi,[r15+0x10b0]
    0x220cb68: mov    QWORD PTR [rsp+0x640],rsi
    0x220cb70: mov    rdi,rbx
    0x220cb73: call   1e7ce40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>&)@plt>
    0x220cb78: lea    rsi,[r15+0x10e0]
    0x220cb7f: mov    QWORD PTR [rsp+0x928],rsi
    0x220cb87: mov    rdi,rbx
    0x220cb8a: call   1eb2850 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>&)@plt>
    0x220cb8f: lea    rsi,[r15+0x1110]
    0x220cb96: mov    QWORD PTR [rsp+0x920],rsi
    0x220cb9e: mov    rdi,rbx
    0x220cba1: call   1e8ced0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>&)@plt>
    0x220cba6: lea    rsi,[r15+0x1140]
    0x220cbad: mov    QWORD PTR [rsp+0xe0],rsi
    0x220cbb5: mov    rdi,rbx
    0x220cbb8: call   1eb33b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&)@plt>
    0x220cbbd: lea    rsi,[r15+0x1170]
    0x220cbc4: mov    QWORD PTR [rsp+0x340],rsi
    0x220cbcc: mov    rdi,rbx
    0x220cbcf: call   1e7ba40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&)@plt>
    0x220cbd4: lea    rsi,[r15+0x1188]
    0x220cbdb: mov    QWORD PTR [rsp+0x918],rsi
    0x220cbe3: mov    rdi,rbx
    0x220cbe6: call   1f79f00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>&)@plt>
    0x220cbeb: lea    rsi,[r15+0x11b8]
    0x220cbf2: mov    QWORD PTR [rsp+0x910],rsi
    0x220cbfa: mov    rdi,rbx
    0x220cbfd: call   1fb7e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>&)@plt>
    0x220cc02: lea    rsi,[r15+0x11e8]
    0x220cc09: mov    QWORD PTR [rsp+0x198],rsi
    0x220cc11: mov    rdi,rbx
    0x220cc14: call   1ebaa20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>&)@plt>
    0x220cc19: lea    rsi,[r15+0x1218]
    0x220cc20: mov    QWORD PTR [rsp+0x2e8],rsi
    0x220cc28: mov    rdi,rbx
    0x220cc2b: call   1f44370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&)@plt>
    0x220cc30: lea    rsi,[r15+0x1248]
    0x220cc37: mov    QWORD PTR [rsp+0x190],rsi
    0x220cc3f: mov    rdi,rbx
    0x220cc42: call   1e7e120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&)@plt>
    0x220cc47: lea    rsi,[r15+0x1278]
    0x220cc4e: mov    QWORD PTR [rsp+0x908],rsi
    0x220cc56: mov    rdi,rbx
    0x220cc59: call   1f8a890 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>&)@plt>
    0x220cc5e: lea    rsi,[r15+0x12a8]
    0x220cc65: mov    QWORD PTR [rsp+0x900],rsi
    0x220cc6d: mov    rdi,rbx
    0x220cc70: call   1fa6800 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>&)@plt>
    0x220cc75: lea    rsi,[r15+0x12d8]
    0x220cc7c: mov    QWORD PTR [rsp+0x8f8],rsi
    0x220cc84: mov    rdi,rbx
    0x220cc87: call   1f9a090 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>&)@plt>
    0x220cc8c: lea    rsi,[r15+0x12f0]
    0x220cc93: mov    QWORD PTR [rsp+0x330],rsi
    0x220cc9b: mov    rdi,rbx
    0x220cc9e: call   1f049f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&)@plt>
    0x220cca3: lea    rsi,[r15+0x1320]
    0x220ccaa: mov    QWORD PTR [rsp+0x638],rsi
    0x220ccb2: mov    rdi,rbx
    0x220ccb5: call   1f887b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&)@plt>
    0x220ccba: lea    rsi,[r15+0x1350]
    0x220ccc1: mov    QWORD PTR [rsp+0x630],rsi
    0x220ccc9: mov    rdi,rbx
    0x220cccc: call   1f73c60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&)@plt>
    0x220ccd1: lea    rsi,[r15+0x1368]
    0x220ccd8: mov    QWORD PTR [rsp+0x8f0],rsi
    0x220cce0: mov    rdi,rbx
    0x220cce3: call   1f9a510 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>&)@plt>
    0x220cce8: lea    rsi,[r15+0x1380]
    0x220ccef: mov    QWORD PTR [rsp+0x8e8],rsi
    0x220ccf7: mov    rdi,rbx
    0x220ccfa: call   1e1cc40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>&)@plt>
    0x220ccff: lea    rsi,[r15+0x1398]
    0x220cd06: mov    QWORD PTR [rsp+0x338],rsi
    0x220cd0e: mov    rdi,rbx
    0x220cd11: call   1e22960 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&)@plt>
    0x220cd16: lea    rsi,[r15+0x13b0]
    0x220cd1d: mov    QWORD PTR [rsp+0x68],rsi
    0x220cd22: mov    rdi,rbx
    0x220cd25: call   1e15120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&)@plt>
    0x220cd2a: lea    rsi,[r15+0x13e0]
    0x220cd31: mov    QWORD PTR [rsp+0x1a0],rsi
    0x220cd39: mov    rdi,rbx
    0x220cd3c: call   1e943e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&)@plt>
    0x220cd41: lea    rsi,[r15+0x1410]
    0x220cd48: mov    QWORD PTR [rsp+0x370],rsi
    0x220cd50: mov    rdi,rbx
    0x220cd53: call   1f08e20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&)@plt>
    0x220cd58: lea    rsi,[r15+0x1440]
    0x220cd5f: mov    QWORD PTR [rsp+0x8e0],rsi
    0x220cd67: mov    rdi,rbx
    0x220cd6a: call   1e417e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>&)@plt>
    0x220cd6f: lea    rsi,[r15+0x1470]
    0x220cd76: mov    QWORD PTR [rsp+0x8d8],rsi
    0x220cd7e: mov    rdi,rbx
    0x220cd81: call   1e12940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>&)@plt>
    0x220cd86: lea    rsi,[r15+0x14a0]
    0x220cd8d: mov    QWORD PTR [rsp+0x398],rsi
    0x220cd95: mov    rdi,rbx
    0x220cd98: call   1e744e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&)@plt>
    0x220cd9d: lea    rsi,[r15+0x14b8]
    0x220cda4: mov    QWORD PTR [rsp+0x388],rsi
    0x220cdac: mov    rdi,rbx
    0x220cdaf: call   1e646b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&)@plt>
    0x220cdb4: lea    rsi,[r15+0x14d0]
    0x220cdbb: mov    QWORD PTR [rsp+0x8d0],rsi
    0x220cdc3: mov    rdi,rbx
    0x220cdc6: call   1f64d80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>&)@plt>
    0x220cdcb: lea    rsi,[r15+0x14e8]
    0x220cdd2: mov    QWORD PTR [rsp+0xd0],rsi
    0x220cdda: mov    rdi,rbx
    0x220cddd: call   1ed36f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&)@plt>
    0x220cde2: lea    rsi,[r15+0x1518]
    0x220cde9: mov    QWORD PTR [rsp+0x628],rsi
    0x220cdf1: mov    rdi,rbx
    0x220cdf4: call   1e66200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>&)@plt>
    0x220cdf9: lea    rsi,[r15+0x1548]
    0x220ce00: mov    QWORD PTR [rsp+0x8c8],rsi
    0x220ce08: mov    rdi,rbx
    0x220ce0b: call   1f588a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>&)@plt>
    0x220ce10: lea    rsi,[r15+0x1578]
    0x220ce17: mov    QWORD PTR [rsp+0x8c0],rsi
    0x220ce1f: mov    rdi,rbx
    0x220ce22: call   1ed2920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>&)@plt>
    0x220ce27: lea    rsi,[r15+0x15a8]
    0x220ce2e: mov    QWORD PTR [rsp+0x380],rsi
    0x220ce36: mov    rdi,rbx
    0x220ce39: call   1f76370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&)@plt>
    0x220ce3e: lea    rsi,[r15+0x15d8]
    0x220ce45: mov    QWORD PTR [rsp+0x620],rsi
    0x220ce4d: mov    rdi,rbx
    0x220ce50: call   1eba750 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&)@plt>
    0x220ce55: lea    rsi,[r15+0x15f0]
    0x220ce5c: mov    QWORD PTR [rsp+0x390],rsi
    0x220ce64: mov    rdi,rbx
    0x220ce67: call   1f87010 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&)@plt>
    0x220ce6c: lea    rsi,[r15+0x1608]
    0x220ce73: mov    QWORD PTR [rsp+0x60],rsi
    0x220ce78: mov    rdi,rbx
    0x220ce7b: call   1ea0df0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&)@plt>
    0x220ce80: lea    rsi,[r15+0x1638]
    0x220ce87: mov    QWORD PTR [rsp+0x1b0],rsi
    0x220ce8f: mov    rdi,rbx
    0x220ce92: call   1f04190 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&)@plt>
    0x220ce97: lea    rsi,[r15+0x1650]
    0x220ce9e: mov    QWORD PTR [rsp+0x1a8],rsi
    0x220cea6: mov    rdi,rbx
    0x220cea9: call   1f2a9a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&)@plt>
    0x220ceae: lea    rsi,[r15+0x1668]
    0x220ceb5: mov    QWORD PTR [rsp+0x1d8],rsi
    0x220cebd: mov    rdi,rbx
    0x220cec0: call   1e55e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&)@plt>
    0x220cec5: lea    rsi,[r15+0x1680]
    0x220cecc: mov    QWORD PTR [rsp+0x8b8],rsi
    0x220ced4: mov    rdi,rbx
    0x220ced7: call   1e7daf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>&)@plt>
    0x220cedc: lea    rsi,[r15+0x16b0]
    0x220cee3: mov    QWORD PTR [rsp+0x88],rsi
    0x220ceeb: mov    rdi,rbx
    0x220ceee: call   1e16910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&)@plt>
    0x220cef3: lea    rsi,[r15+0x16e0]
    0x220cefa: mov    QWORD PTR [rsp+0x100],rsi
    0x220cf02: mov    rdi,rbx
    0x220cf05: call   1e7bbe0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&)@plt>
    0x220cf0a: lea    rsi,[r15+0x16f8]
    0x220cf11: mov    QWORD PTR [rsp+0x108],rsi
    0x220cf19: mov    rdi,rbx
    0x220cf1c: call   1f5fcf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&)@plt>
    0x220cf21: lea    rsi,[r15+0x1710]
    0x220cf28: mov    QWORD PTR [rsp+0x1b8],rsi
    0x220cf30: mov    rdi,rbx
    0x220cf33: call   1e11060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&)@plt>
    0x220cf38: lea    rsi,[r15+0x1728]
    0x220cf3f: mov    QWORD PTR [rsp+0x3d8],rsi
    0x220cf47: mov    rdi,rbx
    0x220cf4a: call   1ef1d50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&)@plt>
    0x220cf4f: lea    rsi,[r15+0x1740]
    0x220cf56: mov    QWORD PTR [rsp+0x110],rsi
    0x220cf5e: mov    rdi,rbx
    0x220cf61: call   1eabbe0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&)@plt>
    0x220cf66: lea    rsi,[r15+0x1758]
    0x220cf6d: mov    QWORD PTR [rsp+0x1f0],rsi
    0x220cf75: mov    rdi,rbx
    0x220cf78: call   1ee1280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&)@plt>
    0x220cf7d: lea    rsi,[r15+0x1770]
    0x220cf84: mov    QWORD PTR [rsp+0x8b0],rsi
    0x220cf8c: mov    rdi,rbx
    0x220cf8f: call   1f7ffc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>&)@plt>
    0x220cf94: lea    rsi,[r15+0x17a0]
    0x220cf9b: mov    QWORD PTR [rsp+0x1e8],rsi
    0x220cfa3: mov    rdi,rbx
    0x220cfa6: call   1f509f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&)@plt>
    0x220cfab: lea    rsi,[r15+0x17b8]
    0x220cfb2: mov    QWORD PTR [rsp+0x8a8],rsi
    0x220cfba: mov    rdi,rbx
    0x220cfbd: call   1ef6d10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>&)@plt>
    0x220cfc2: lea    rsi,[r15+0x17e8]
    0x220cfc9: mov    QWORD PTR [rsp+0x8a0],rsi
    0x220cfd1: mov    rdi,rbx
    0x220cfd4: call   1e4ad40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>&)@plt>
    0x220cfd9: lea    rsi,[r15+0x1800]
    0x220cfe0: mov    QWORD PTR [rsp+0xc0],rsi
    0x220cfe8: mov    rdi,rbx
    0x220cfeb: call   1f07eb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&)@plt>
    0x220cff0: lea    rsi,[r15+0x1830]
    0x220cff7: mov    QWORD PTR [rsp+0x898],rsi
    0x220cfff: mov    rdi,rbx
    0x220d002: call   1effb70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>&)@plt>
    0x220d007: lea    rsi,[r15+0x1860]
    0x220d00e: mov    QWORD PTR [rsp+0x890],rsi
    0x220d016: mov    rdi,rbx
    0x220d019: call   1f21210 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>&)@plt>
    0x220d01e: lea    rsi,[r15+0x1878]
    0x220d025: mov    QWORD PTR [rsp+0x888],rsi
    0x220d02d: mov    rdi,rbx
    0x220d030: call   1f3a460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>&)@plt>
    0x220d035: lea    rsi,[r15+0x18a8]
    0x220d03c: mov    QWORD PTR [rsp+0x118],rsi
    0x220d044: mov    rdi,rbx
    0x220d047: call   1f7a360 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&)@plt>
    0x220d04c: lea    rsi,[r15+0x18c0]
    0x220d053: mov    QWORD PTR [rsp+0x438],rsi
    0x220d05b: mov    rdi,rbx
    0x220d05e: call   1f6de00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&)@plt>
    0x220d063: lea    rsi,[r15+0x18f0]
    0x220d06a: mov    QWORD PTR [rsp+0x428],rsi
    0x220d072: mov    rdi,rbx
    0x220d075: call   1f29610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&)@plt>
    0x220d07a: lea    rsi,[r15+0x1908]
    0x220d081: mov    QWORD PTR [rsp+0x880],rsi
    0x220d089: mov    rdi,rbx
    0x220d08c: call   1e39c50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>&)@plt>
    0x220d091: lea    rsi,[r15+0x1938]
    0x220d098: mov    QWORD PTR [rsp+0x878],rsi
    0x220d0a0: mov    rdi,rbx
    0x220d0a3: call   1e56760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>&)@plt>
    0x220d0a8: lea    rsi,[r15+0x1968]
    0x220d0af: mov    QWORD PTR [rsp+0x870],rsi
    0x220d0b7: mov    rdi,rbx
    0x220d0ba: call   1ee6570 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>&)@plt>
    0x220d0bf: lea    rsi,[r15+0x1998]
    0x220d0c6: mov    QWORD PTR [rsp+0x3e8],rsi
    0x220d0ce: mov    rdi,rbx
    0x220d0d1: call   1e294a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&)@plt>
    0x220d0d6: lea    rsi,[r15+0x19c8]
    0x220d0dd: mov    QWORD PTR [rsp+0x868],rsi
    0x220d0e5: mov    rdi,rbx
    0x220d0e8: call   1e0cd40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>&)@plt>
    0x220d0ed: lea    rsi,[r15+0x19f8]
    0x220d0f4: mov    QWORD PTR [rsp+0x860],rsi
    0x220d0fc: mov    rdi,rbx
    0x220d0ff: call   1f7c1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>&)@plt>
    0x220d104: lea    rsi,[r15+0x1a10]
    0x220d10b: mov    QWORD PTR [rsp+0x858],rsi
    0x220d113: mov    rdi,rbx
    0x220d116: call   1e749c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>&)@plt>
    0x220d11b: lea    rsi,[r15+0x1a40]
    0x220d122: mov    QWORD PTR [rsp+0x850],rsi
    0x220d12a: mov    rdi,rbx
    0x220d12d: call   1e29e10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>&)@plt>
    0x220d132: lea    rsi,[r15+0x1a70]
    0x220d139: mov    QWORD PTR [rsp+0x1f8],rsi
    0x220d141: mov    rdi,rbx
    0x220d144: call   1e40d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&)@plt>
    0x220d149: lea    rsi,[r15+0x1a88]
    0x220d150: mov    QWORD PTR [rsp+0x200],rsi
    0x220d158: mov    rdi,rbx
    0x220d15b: call   1e28ad0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&)@plt>
    0x220d160: lea    rsi,[r15+0x1aa0]
    0x220d167: mov    QWORD PTR [rsp+0x420],rsi
    0x220d16f: mov    rdi,rbx
    0x220d172: call   1f32660 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&)@plt>
    0x220d177: lea    rsi,[r15+0x1ad0]
    0x220d17e: mov    QWORD PTR [rsp+0x618],rsi
    0x220d186: mov    rdi,rbx
    0x220d189: call   1edc440 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&)@plt>
    0x220d18e: lea    rsi,[r15+0x1ae8]
    0x220d195: mov    QWORD PTR [rsp+0x418],rsi
    0x220d19d: mov    rdi,rbx
    0x220d1a0: call   1f6b120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&)@plt>
    0x220d1a5: lea    rsi,[r15+0x1b18]
    0x220d1ac: mov    QWORD PTR [rsp+0x610],rsi
    0x220d1b4: mov    rdi,rbx
    0x220d1b7: call   1efcca0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&)@plt>
    0x220d1bc: lea    rsi,[r15+0x1b30]
    0x220d1c3: mov    QWORD PTR [rsp+0x410],rsi
    0x220d1cb: mov    rdi,rbx
    0x220d1ce: call   1fb7940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&)@plt>
    0x220d1d3: lea    rsi,[r15+0x1b60]
    0x220d1da: mov    QWORD PTR [rsp+0x608],rsi
    0x220d1e2: mov    rdi,rbx
    0x220d1e5: call   1e8ae40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&)@plt>
    0x220d1ea: lea    rsi,[r15+0x1b78]
    0x220d1f1: mov    QWORD PTR [rsp+0x408],rsi
    0x220d1f9: mov    rdi,rbx
    0x220d1fc: call   1f28480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&)@plt>
    0x220d201: lea    rsi,[r15+0x1ba8]
    0x220d208: mov    QWORD PTR [rsp+0x600],rsi
    0x220d210: mov    rdi,rbx
    0x220d213: call   1e90db0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&)@plt>
    0x220d218: lea    rsi,[r15+0x1bc0]
    0x220d21f: mov    QWORD PTR [rsp+0x400],rsi
    0x220d227: mov    rdi,rbx
    0x220d22a: call   1e21280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&)@plt>
    0x220d22f: lea    rsi,[r15+0x1bf0]
    0x220d236: mov    QWORD PTR [rsp+0x5f8],rsi
    0x220d23e: mov    rdi,rbx
    0x220d241: call   1e497f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&)@plt>
    0x220d246: lea    rsi,[r15+0x1c08]
    0x220d24d: mov    QWORD PTR [rsp+0x3f8],rsi
    0x220d255: mov    rdi,rbx
    0x220d258: call   1f0e1f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&)@plt>
    0x220d25d: lea    rsi,[r15+0x1c38]
    0x220d264: mov    QWORD PTR [rsp+0x5f0],rsi
    0x220d26c: mov    rdi,rbx
    0x220d26f: call   1fafe80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&)@plt>
    0x220d274: lea    rsi,[r15+0x1c50]
    0x220d27b: mov    QWORD PTR [rsp+0x3f0],rsi
    0x220d283: mov    rdi,rbx
    0x220d286: call   1f282c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&)@plt>
    0x220d28b: lea    rsi,[r15+0x1c80]
    0x220d292: mov    QWORD PTR [rsp+0x5e8],rsi
    0x220d29a: mov    rdi,rbx
    0x220d29d: call   1ef9510 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&)@plt>
    0x220d2a2: lea    rsi,[r15+0x1c98]
    0x220d2a9: mov    QWORD PTR [rsp+0x848],rsi
    0x220d2b1: mov    rdi,rbx
    0x220d2b4: call   1ef0f30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>&)@plt>
    0x220d2b9: lea    rsi,[r15+0x1cc8]
    0x220d2c0: mov    QWORD PTR [rsp+0x840],rsi
    0x220d2c8: mov    rdi,rbx
    0x220d2cb: call   1f45b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>&)@plt>
    0x220d2d0: lea    rsi,[r15+0x1cf8]
    0x220d2d7: mov    QWORD PTR [rsp+0x3e0],rsi
    0x220d2df: mov    rdi,rbx
    0x220d2e2: call   1f58a00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&)@plt>
    0x220d2e7: lea    rsi,[r15+0x1d10]
    0x220d2ee: mov    QWORD PTR [rsp+0x838],rsi
    0x220d2f6: mov    rdi,rbx
    0x220d2f9: call   1f3e7d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>&)@plt>
    0x220d2fe: lea    rsi,[r15+0x1d40]
    0x220d305: mov    QWORD PTR [rsp+0x90],rsi
    0x220d30d: mov    rdi,rbx
    0x220d310: call   1f3b720 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&)@plt>
    0x220d315: lea    rsi,[r15+0x1d70]
    0x220d31c: mov    QWORD PTR [rsp+0x830],rsi
    0x220d324: mov    rdi,rbx
    0x220d327: call   1e91b90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>&)@plt>
    0x220d32c: lea    rsi,[r15+0x1d88]
    0x220d333: mov    QWORD PTR [rsp+0x430],rsi
    0x220d33b: mov    rdi,rbx
    0x220d33e: call   1fb2e40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&)@plt>
    0x220d343: lea    rsi,[r15+0x1db8]
    0x220d34a: mov    QWORD PTR [rsp+0x5e0],rsi
    0x220d352: mov    rdi,rbx
    0x220d355: call   1f79c90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>&)@plt>
    0x220d35a: lea    rsi,[r15+0x1dd0]
    0x220d361: mov    QWORD PTR [rsp+0x828],rsi
    0x220d369: mov    rdi,rbx
    0x220d36c: call   1e28860 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>&)@plt>
    0x220d371: lea    rsi,[r15+0x1de8]
    0x220d378: mov    QWORD PTR [rsp+0x98],rsi
    0x220d380: mov    rdi,rbx
    0x220d383: call   1f7c7d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&)@plt>
    0x220d388: lea    rsi,[r15+0x1e18]
    0x220d38f: mov    QWORD PTR [rsp+0x460],rsi
    0x220d397: mov    rdi,rbx
    0x220d39a: call   1e1c7b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&)@plt>
    0x220d39f: lea    rsi,[r15+0x1e30]
    0x220d3a6: mov    QWORD PTR [rsp+0x208],rsi
    0x220d3ae: mov    rdi,rbx
    0x220d3b1: call   1e48a80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&)@plt>
    0x220d3b6: lea    rsi,[r15+0x1e48]
    0x220d3bd: mov    QWORD PTR [rsp+0x820],rsi
    0x220d3c5: mov    rdi,rbx
    0x220d3c8: call   1f53200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>&)@plt>
    0x220d3cd: lea    rsi,[r15+0x1e78]
    0x220d3d4: mov    QWORD PTR [rsp+0x478],rsi
    0x220d3dc: mov    rdi,rbx
    0x220d3df: call   1e99620 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&)@plt>
    0x220d3e4: lea    rsi,[r15+0x1e90]
    0x220d3eb: mov    QWORD PTR [rsp+0x818],rsi
    0x220d3f3: mov    rdi,rbx
    0x220d3f6: call   1ecdf00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>&)@plt>
    0x220d3fb: lea    rsi,[r15+0x1ec0]
    0x220d402: mov    QWORD PTR [rsp+0x470],rsi
    0x220d40a: mov    rdi,rbx
    0x220d40d: call   1f77670 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&)@plt>
    0x220d412: lea    rsi,[r15+0x1ef0]
    0x220d419: mov    QWORD PTR [rsp+0x210],rsi
    0x220d421: mov    rdi,rbx
    0x220d424: call   1f81b80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&)@plt>
    0x220d429: lea    rsi,[r15+0x1f08]
    0x220d430: mov    QWORD PTR [rsp+0x1e0],rsi
    0x220d438: mov    rdi,rbx
    0x220d43b: call   1f45630 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&)@plt>
    0x220d440: lea    rsi,[r15+0x1f20]
    0x220d447: mov    QWORD PTR [rsp+0x810],rsi
    0x220d44f: mov    rdi,rbx
    0x220d452: call   1ed6820 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>&)@plt>
    0x220d457: lea    rsi,[r15+0x1f50]
    0x220d45e: mov    QWORD PTR [rsp+0x808],rsi
    0x220d466: mov    rdi,rbx
    0x220d469: call   1f202e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>&)@plt>
    0x220d46e: lea    rsi,[r15+0x1f80]
    0x220d475: mov    QWORD PTR [rsp+0x70],rsi
    0x220d47a: mov    rdi,rbx
    0x220d47d: call   1e65930 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>&)@plt>
    0x220d482: lea    rsi,[r15+0x1fb0]
    0x220d489: mov    QWORD PTR [rsp+0x800],rsi
    0x220d491: mov    rdi,rbx
    0x220d494: call   1f46e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>&)@plt>
    0x220d499: lea    rsi,[r15+0x1fe0]
    0x220d4a0: mov    QWORD PTR [rsp+0x140],rsi
    0x220d4a8: mov    rdi,rbx
    0x220d4ab: call   1e95af0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&)@plt>
    0x220d4b0: lea    rsi,[r15+0x2010]
    0x220d4b7: mov    QWORD PTR [rsp+0x488],rsi
    0x220d4bf: mov    rdi,rbx
    0x220d4c2: call   1ead920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&)@plt>
    0x220d4c7: lea    rsi,[r15+0x2040]
    0x220d4ce: mov    QWORD PTR [rsp+0x7f8],rsi
    0x220d4d6: mov    rdi,rbx
    0x220d4d9: call   1e31d40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>&)@plt>
    0x220d4de: lea    rsi,[r15+0x2058]
    0x220d4e5: mov    QWORD PTR [rsp+0x7f0],rsi
    0x220d4ed: mov    rdi,rbx
    0x220d4f0: call   1f590b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>&)@plt>
    0x220d4f5: lea    rsi,[r15+0x2070]
    0x220d4fc: mov    QWORD PTR [rsp+0x480],rsi
    0x220d504: mov    rdi,rbx
    0x220d507: call   1f7f2a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&)@plt>
    0x220d50c: lea    rsi,[r15+0x20a0]
    0x220d513: mov    QWORD PTR [rsp+0x490],rsi
    0x220d51b: mov    rdi,rbx
    0x220d51e: call   1f7b370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&)@plt>
    0x220d523: lea    rsi,[r15+0x20d0]
    0x220d52a: mov    QWORD PTR [rsp+0x4b8],rsi
    0x220d532: mov    rdi,rbx
    0x220d535: call   1fa6e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&)@plt>
    0x220d53a: lea    rsi,[r15+0x2100]
    0x220d541: mov    QWORD PTR [rsp+0x4a8],rsi
    0x220d549: mov    rdi,rbx
    0x220d54c: call   1e3e4e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&)@plt>
    0x220d551: lea    rsi,[r15+0x2118]
    0x220d558: mov    QWORD PTR [rsp+0x7e8],rsi
    0x220d560: mov    rdi,rbx
    0x220d563: call   1f03550 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>&)@plt>
    0x220d568: lea    rsi,[r15+0x2130]
    0x220d56f: mov    QWORD PTR [rsp+0x7e0],rsi
    0x220d577: mov    rdi,rbx
    0x220d57a: call   1face60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>&)@plt>
    0x220d57f: lea    rsi,[r15+0x2148]
    0x220d586: mov    QWORD PTR [rsp+0x5d8],rsi
    0x220d58e: mov    rdi,rbx
    0x220d591: call   1f57880 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>&)@plt>
    0x220d596: lea    rsi,[r15+0x2160]
    0x220d59d: mov    QWORD PTR [rsp+0x7d8],rsi
    0x220d5a5: mov    rdi,rbx
    0x220d5a8: call   1f9e140 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>&)@plt>
    0x220d5ad: lea    rsi,[r15+0x2178]
    0x220d5b4: mov    QWORD PTR [rsp+0x7d0],rsi
    0x220d5bc: mov    rdi,rbx
    0x220d5bf: call   1e50e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>&)@plt>
    0x220d5c4: lea    rsi,[r15+0x2190]
    0x220d5cb: mov    QWORD PTR [rsp+0x7c8],rsi
    0x220d5d3: mov    rdi,rbx
    0x220d5d6: call   1e6f5e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>&)@plt>
    0x220d5db: lea    rsi,[r15+0x21a8]
    0x220d5e2: mov    QWORD PTR [rsp+0x7c0],rsi
    0x220d5ea: mov    rdi,rbx
    0x220d5ed: call   1f3c2b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>&)@plt>
    0x220d5f2: lea    rsi,[r15+0x21c0]
    0x220d5f9: mov    QWORD PTR [rsp+0x5d0],rsi
    0x220d601: mov    rdi,rbx
    0x220d604: call   1f8fdc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&)@plt>
    0x220d609: lea    rsi,[r15+0x21d8]
    0x220d610: mov    QWORD PTR [rsp+0x5c8],rsi
    0x220d618: mov    rdi,rbx
    0x220d61b: call   1ef4530 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>&)@plt>
    0x220d620: lea    rsi,[r15+0x21f0]
    0x220d627: mov    QWORD PTR [rsp+0x5c0],rsi
    0x220d62f: mov    rdi,rbx
    0x220d632: call   1e27ee0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>&)@plt>
    0x220d637: lea    rsi,[r15+0x2208]
    0x220d63e: mov    QWORD PTR [rsp+0x7b8],rsi
    0x220d646: mov    rdi,rbx
    0x220d649: call   1e632c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>&)@plt>
    0x220d64e: lea    rsi,[r15+0x2238]
    0x220d655: mov    QWORD PTR [rsp+0x2e0],rsi
    0x220d65d: mov    rdi,rbx
    0x220d660: call   1e392c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>&)@plt>
    0x220d665: lea    rsi,[r15+0x2268]
    0x220d66c: mov    QWORD PTR [rsp+0x228],rsi
    0x220d674: mov    rdi,rbx
    0x220d677: call   1ed2dc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&)@plt>
    0x220d67c: lea    rsi,[r15+0x2298]
    0x220d683: mov    QWORD PTR [rsp+0x5b8],rsi
    0x220d68b: mov    rdi,rbx
    0x220d68e: call   1ea8020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>&)@plt>
    0x220d693: lea    rsi,[r15+0x22b0]
    0x220d69a: mov    QWORD PTR [rsp+0x28],rsi
    0x220d69f: mov    rdi,rbx
    0x220d6a2: call   1fa40e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&)@plt>
    0x220d6a7: lea    rsi,[r15+0x22e0]
    0x220d6ae: mov    QWORD PTR [rsp+0x5b0],rsi
    0x220d6b6: mov    rdi,rbx
    0x220d6b9: call   1e03580 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&)@plt>
    0x220d6be: lea    rsi,[r15+0x2310]
    0x220d6c5: mov    QWORD PTR [rsp+0x4d8],rsi
    0x220d6cd: mov    rdi,rbx
    0x220d6d0: call   1f33640 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&)@plt>
    0x220d6d5: lea    rsi,[r15+0x2340]
    0x220d6dc: mov    QWORD PTR [rsp+0x7b0],rsi
    0x220d6e4: mov    rdi,rbx
    0x220d6e7: call   1ebca00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>&)@plt>
    0x220d6ec: lea    rsi,[r15+0x2358]
    0x220d6f3: mov    QWORD PTR [rsp+0x260],rsi
    0x220d6fb: mov    rdi,rbx
    0x220d6fe: call   1f0d010 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&)@plt>
    0x220d703: lea    rsi,[r15+0x2370]
    0x220d70a: mov    QWORD PTR [rsp+0x7a8],rsi
    0x220d712: mov    rdi,rbx
    0x220d715: call   1f02c80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>&)@plt>
    0x220d71a: lea    rsi,[r15+0x2388]
    0x220d721: mov    QWORD PTR [rsp+0x7a0],rsi
    0x220d729: mov    rdi,rbx
    0x220d72c: call   1f995f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>&)@plt>
    0x220d731: lea    rsi,[r15+0x23a0]
    0x220d738: mov    QWORD PTR [rsp+0x468],rsi
    0x220d740: mov    rdi,rbx
    0x220d743: call   1e1f260 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&)@plt>
    0x220d748: lea    rsi,[r15+0x23b8]
    0x220d74f: mov    QWORD PTR [rsp+0x798],rsi
    0x220d757: mov    rdi,rbx
    0x220d75a: call   1e68020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>&)@plt>
    0x220d75f: lea    rsi,[r15+0x23d0]
    0x220d766: mov    QWORD PTR [rsp+0x230],rsi
    0x220d76e: mov    rdi,rbx
    0x220d771: call   1f902b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&)@plt>
    0x220d776: lea    rsi,[r15+0x23e8]
    0x220d77d: mov    QWORD PTR [rsp+0x790],rsi
    0x220d785: mov    rdi,rbx
    0x220d788: call   1e3d710 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>&)@plt>
    0x220d78d: lea    rsi,[r15+0x2418]
    0x220d794: mov    QWORD PTR [rsp+0x788],rsi
    0x220d79c: mov    rdi,rbx
    0x220d79f: call   1f6b500 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>&)@plt>
    0x220d7a4: lea    rsi,[r15+0x2448]
    0x220d7ab: mov    QWORD PTR [rsp+0x4a0],rsi
    0x220d7b3: mov    rdi,rbx
    0x220d7b6: call   1f16060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&)@plt>
    0x220d7bb: lea    rsi,[r15+0x2478]
    0x220d7c2: mov    QWORD PTR [rsp+0x4b0],rsi
    0x220d7ca: mov    rdi,rbx
    0x220d7cd: call   1ecb710 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&)@plt>
    0x220d7d2: lea    rsi,[r15+0x2490]
    0x220d7d9: mov    QWORD PTR [rsp+0x498],rsi
    0x220d7e1: mov    rdi,rbx
    0x220d7e4: call   1ed4480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&)@plt>
    0x220d7e9: lea    rsi,[r15+0x24a8]
    0x220d7f0: mov    QWORD PTR [rsp+0x4d0],rsi
    0x220d7f8: mov    rdi,rbx
    0x220d7fb: call   1e0b310 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&)@plt>
    0x220d800: lea    rsi,[r15+0x24d8]
    0x220d807: mov    QWORD PTR [rsp+0x780],rsi
    0x220d80f: mov    rdi,rbx
    0x220d812: call   1f1ecb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>&)@plt>
    0x220d817: lea    rsi,[r15+0x2508]
    0x220d81e: mov    QWORD PTR [rsp+0x778],rsi
    0x220d826: mov    rdi,rbx
    0x220d829: call   1f76e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>&)@plt>
    0x220d82e: lea    rsi,[r15+0x2520]
    0x220d835: mov    QWORD PTR [rsp+0x4c8],rsi
    0x220d83d: mov    rdi,rbx
    0x220d840: call   1e34a30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&)@plt>
    0x220d845: lea    rsi,[r15+0x2550]
    0x220d84c: mov    QWORD PTR [rsp+0x4c0],rsi
    0x220d854: mov    rdi,rbx
    0x220d857: call   1f5c760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&)@plt>
    0x220d85c: lea    rsi,[r15+0x2580]
    0x220d863: mov    QWORD PTR [rsp+0x770],rsi
    0x220d86b: mov    rdi,rbx
    0x220d86e: call   1e3bd90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>&)@plt>
    0x220d873: lea    rsi,[r15+0x25b0]
    0x220d87a: mov    QWORD PTR [rsp+0x290],rsi
    0x220d882: mov    rdi,rbx
    0x220d885: call   1ea86b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&)@plt>
    0x220d88a: lea    rsi,[r15+0x25e0]
    0x220d891: mov    QWORD PTR [rsp+0x768],rsi
    0x220d899: mov    rdi,rbx
    0x220d89c: call   1f1d5e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>&)@plt>
    0x220d8a1: lea    rsi,[r15+0x2610]
    0x220d8a8: mov    QWORD PTR [rsp+0x120],rsi
    0x220d8b0: mov    rdi,rbx
    0x220d8b3: call   1f73480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&)@plt>
    0x220d8b8: lea    rsi,[r15+0x2628]
    0x220d8bf: mov    QWORD PTR [rsp+0x128],rsi
    0x220d8c7: mov    rdi,rbx
    0x220d8ca: call   1fa38e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&)@plt>
    0x220d8cf: lea    rsi,[r15+0x2640]
    0x220d8d6: mov    QWORD PTR [rsp+0x2c0],rsi
    0x220d8de: mov    rdi,rbx
    0x220d8e1: call   1e38b40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&)@plt>
    0x220d8e6: lea    rsi,[r15+0x2670]
    0x220d8ed: mov    QWORD PTR [rsp+0x130],rsi
    0x220d8f5: mov    rdi,rbx
    0x220d8f8: call   1e0bfb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&)@plt>
    0x220d8fd: lea    rsi,[r15+0x2688]
    0x220d904: mov    QWORD PTR [rsp+0x2d8],rsi
    0x220d90c: mov    rdi,rbx
    0x220d90f: call   1f2a810 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&)@plt>
    0x220d914: lea    rsi,[r15+0x26b8]
    0x220d91b: mov    QWORD PTR [rsp+0x760],rsi
    0x220d923: mov    rdi,rbx
    0x220d926: call   1fa8cd0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>&)@plt>
    0x220d92b: lea    rsi,[r15+0x26e8]
    0x220d932: mov    QWORD PTR [rsp+0x250],rsi
    0x220d93a: mov    rdi,rbx
    0x220d93d: call   1ea5df0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&)@plt>
    0x220d942: lea    rsi,[r15+0x2700]
    0x220d949: mov    QWORD PTR [rsp+0x258],rsi
    0x220d951: mov    rdi,rbx
    0x220d954: call   1e58410 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&)@plt>
    0x220d959: lea    rsi,[r15+0x2718]
    0x220d960: mov    QWORD PTR [rsp+0x78],rsi
    0x220d965: mov    rdi,rbx
    0x220d968: call   1e509a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&)@plt>
    0x220d96d: lea    rsi,[r15+0x2730]
    0x220d974: mov    QWORD PTR [rsp+0xb0],rsi
    0x220d97c: mov    rdi,rbx
    0x220d97f: call   1e6f0a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&)@plt>
    0x220d984: lea    rsi,[r15+0x2748]
    0x220d98b: mov    QWORD PTR [rsp+0xa8],rsi
    0x220d993: mov    rdi,rbx
    0x220d996: call   1f62e90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&)@plt>
    0x220d99b: lea    rsi,[r15+0x2760]
    0x220d9a2: mov    QWORD PTR [rsp+0x4e8],rsi
    0x220d9aa: mov    rdi,rbx
    0x220d9ad: call   1ee62b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&)@plt>
    0x220d9b2: lea    rsi,[r15+0x2790]
    0x220d9b9: mov    QWORD PTR [rsp+0x5a8],rsi
    0x220d9c1: mov    rdi,rbx
    0x220d9c4: call   1efe920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>&)@plt>
    0x220d9c9: lea    rsi,[r15+0x27a8]
    0x220d9d0: mov    QWORD PTR [rsp+0x4f0],rsi
    0x220d9d8: mov    rdi,rbx
    0x220d9db: call   1ef1140 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&)@plt>
    0x220d9e0: lea    rsi,[r15+0x27c0]
    0x220d9e7: mov    QWORD PTR [rsp+0x4e0],rsi
    0x220d9ef: mov    rdi,rbx
    0x220d9f2: call   1f80c60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&)@plt>
    0x220d9f7: lea    rsi,[r15+0x27d8]
    0x220d9fe: mov    QWORD PTR [rsp+0x758],rsi
    0x220da06: mov    rdi,rbx
    0x220da09: call   1f0b0c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>&)@plt>
    0x220da0e: lea    rbp,[r15+0x2808]
    0x220da15: mov    rdi,rbx
    0x220da18: mov    rsi,rbp
    0x220da1b: call   1e20dc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&)@plt>
    0x220da20: lea    rsi,[r15+0x2838]
    0x220da27: mov    QWORD PTR [rsp+0x750],rsi
    0x220da2f: mov    rdi,rbx
    0x220da32: call   1f809b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>&)@plt>
    0x220da37: lea    rsi,[r15+0x2868]
    0x220da3e: mov    QWORD PTR [rsp+0x4f8],rsi
    0x220da46: mov    rdi,rbx
    0x220da49: call   1ef5880 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&)@plt>
    0x220da4e: lea    rsi,[r15+0x2880]
    0x220da55: mov    QWORD PTR [rsp+0x5a0],rsi
    0x220da5d: mov    rdi,rbx
    0x220da60: call   1f55290 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&)@plt>
    0x220da65: lea    r12,[r15+0x2898]
    0x220da6c: mov    rdi,rbx
    0x220da6f: mov    rsi,r12
    0x220da72: mov    QWORD PTR [rsp+0x40],r12
    0x220da77: call   1e47760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&)@plt>
    0x220da7c: lea    rsi,[r15+0x28c8]
    0x220da83: mov    QWORD PTR [rsp+0x518],rsi
    0x220da8b: mov    rdi,rbx
    0x220da8e: call   1f06ae0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&)@plt>
    0x220da93: lea    rsi,[r15+0x28e0]
    0x220da9a: mov    QWORD PTR [rsp+0x500],rsi
    0x220daa2: mov    rdi,rbx
    0x220daa5: call   1f10f20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&)@plt>
    0x220daaa: lea    rsi,[r15+0x2910]
    0x220dab1: mov    QWORD PTR [rsp+0x58],rsi
    0x220dab6: mov    rdi,rbx
    0x220dab9: call   1eddc80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&)@plt>
    0x220dabe: lea    rsi,[r15+0x2940]
    0x220dac5: mov    QWORD PTR [rsp+0x598],rsi
    0x220dacd: mov    rdi,rbx
    0x220dad0: call   1f51030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>&)@plt>
    0x220dad5: lea    rsi,[r15+0x2958]
    0x220dadc: mov    QWORD PTR [rsp+0x288],rsi
    0x220dae4: mov    rdi,rbx
    0x220dae7: call   1e69280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&)@plt>
    0x220daec: lea    rsi,[r15+0x2988]
    0x220daf3: mov    QWORD PTR [rsp+0x510],rsi
    0x220dafb: mov    rdi,rbx
    0x220dafe: call   1ef8d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&)@plt>
    0x220db03: lea    rsi,[r15+0x29a0]
    0x220db0a: mov    QWORD PTR [rsp+0x508],rsi
    0x220db12: mov    rdi,rbx
    0x220db15: call   1eca2d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>&)@plt>
    0x220db1a: lea    rsi,[r15+0x29d0]
    0x220db21: mov    QWORD PTR [rsp+0x748],rsi
    0x220db29: mov    rdi,rbx
    0x220db2c: call   1e9c460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>&)@plt>
    0x220db31: lea    rsi,[r15+0x2a00]
    0x220db38: mov    QWORD PTR [rsp+0x740],rsi
    0x220db40: mov    rdi,rbx
    0x220db43: call   1e42060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>&)@plt>
    0x220db48: lea    rsi,[r15+0x2a30]
    0x220db4f: mov    QWORD PTR [rsp+0x38],rsi
    0x220db54: mov    rdi,rbx
    0x220db57: call   1e7d170 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&)@plt>
    0x220db5c: lea    rsi,[r15+0x2a60]
    0x220db63: mov    QWORD PTR [rsp+0x560],rsi
    0x220db6b: mov    rdi,rbx
    0x220db6e: call   1f81700 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&)@plt>
    0x220db73: lea    rsi,[r15+0x2a78]
    0x220db7a: mov    QWORD PTR [rsp+0x738],rsi
    0x220db82: mov    rdi,rbx
    0x220db85: call   1ec3ff0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>&)@plt>
    0x220db8a: lea    rsi,[r15+0x2aa8]
    0x220db91: mov    QWORD PTR [rsp+0x730],rsi
    0x220db99: mov    rdi,rbx
    0x220db9c: call   1e0fa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>&)@plt>
    0x220dba1: lea    rsi,[r15+0x2ac0]
    0x220dba8: mov    QWORD PTR [rsp+0x728],rsi
    0x220dbb0: mov    rdi,rbx
    0x220dbb3: call   1f2d2b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>&)@plt>
    0x220dbb8: lea    rsi,[r15+0x2af0]
    0x220dbbf: mov    QWORD PTR [rsp+0x590],rsi
    0x220dbc7: mov    rdi,rbx
    0x220dbca: call   1ebfff0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&)@plt>
    0x220dbcf: lea    rsi,[r15+0x2b20]
    0x220dbd6: mov    QWORD PTR [rsp+0x588],rsi
    0x220dbde: mov    rdi,rbx
    0x220dbe1: call   1f417b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&)@plt>
    0x220dbe6: lea    rsi,[r15+0x2b50]
    0x220dbed: mov    QWORD PTR [rsp+0x580],rsi
    0x220dbf5: mov    rdi,rbx
    0x220dbf8: call   1e3c610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>&)@plt>
    0x220dbfd: lea    rsi,[r15+0x2b68]
    0x220dc04: mov    QWORD PTR [rsp+0x268],rsi
    0x220dc0c: mov    rdi,rbx
    0x220dc0f: call   1f82490 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&)@plt>
    0x220dc14: lea    rsi,[r15+0x2b80]
    0x220dc1b: mov    QWORD PTR [rsp+0x570],rsi
    0x220dc23: mov    rdi,rbx
    0x220dc26: call   1e862b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>&)@plt>
    0x220dc2b: lea    rsi,[r15+0x2bb0]
    0x220dc32: mov    QWORD PTR [rsp+0x270],rsi
    0x220dc3a: mov    rdi,rbx
    0x220dc3d: call   1f3e050 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&)@plt>
    0x220dc42: lea    rsi,[r15+0x2bc8]
    0x220dc49: mov    QWORD PTR [rsp+0x2a8],rsi
    0x220dc51: mov    rdi,rbx
    0x220dc54: call   1f8a610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&)@plt>
    0x220dc59: lea    rsi,[r15+0x2bf8]
    0x220dc60: mov    QWORD PTR [rsp+0x558],rsi
    0x220dc68: mov    rdi,rbx
    0x220dc6b: call   1efddf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&)@plt>
    0x220dc70: lea    rsi,[r15+0x2c28]
    0x220dc77: mov    QWORD PTR [rsp+0x720],rsi
    0x220dc7f: mov    rdi,rbx
    0x220dc82: call   1e3ade0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>&)@plt>
    0x220dc87: lea    rsi,[r15+0x2c58]
    0x220dc8e: mov    QWORD PTR [rsp+0x2b0],rsi
    0x220dc96: mov    rdi,rbx
    0x220dc99: call   1eb33a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&)@plt>
    0x220dc9e: lea    rsi,[r15+0x2c88]
    0x220dca5: mov    QWORD PTR [rsp+0x2b8],rsi
    0x220dcad: mov    rdi,rbx
    0x220dcb0: call   1e135e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&)@plt>
    0x220dcb5: lea    rsi,[r15+0x2cb8]
    0x220dcbc: mov    QWORD PTR [rsp+0x550],rsi
    0x220dcc4: mov    rdi,rbx
    0x220dcc7: call   1e25e00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&)@plt>
    0x220dccc: lea    rsi,[r15+0x2cd0]
    0x220dcd3: mov    QWORD PTR [rsp+0x280],rsi
    0x220dcdb: mov    rdi,rbx
    0x220dcde: call   1e6f1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&)@plt>
    0x220dce3: lea    rsi,[r15+0x2d00]
    0x220dcea: mov    QWORD PTR [rsp+0x718],rsi
    0x220dcf2: mov    rdi,rbx
    0x220dcf5: call   1edaef0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>&)@plt>
    0x220dcfa: lea    rsi,[r15+0x2d18]
    0x220dd01: mov    QWORD PTR [rsp+0x138],rsi
    0x220dd09: mov    rdi,rbx
    0x220dd0c: call   1e36ed0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&)@plt>
    0x220dd11: lea    rsi,[r15+0x2d30]
    0x220dd18: mov    QWORD PTR [rsp+0x568],rsi
    0x220dd20: mov    rdi,rbx
    0x220dd23: call   1e3e850 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>&)@plt>
    0x220dd28: lea    rsi,[r15+0x2d60]
    0x220dd2f: mov    QWORD PTR [rsp+0x300],rsi
    0x220dd37: mov    rdi,rbx
    0x220dd3a: call   1e46c00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>&)@plt>
    0x220dd3f: lea    rsi,[r15+0x2d90]
    0x220dd46: mov    QWORD PTR [rsp+0x710],rsi
    0x220dd4e: mov    rdi,rbx
    0x220dd51: call   1f446a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>&)@plt>
    0x220dd56: lea    rsi,[r15+0x2dc0]
    0x220dd5d: mov    QWORD PTR [rsp+0x708],rsi
    0x220dd65: mov    rdi,rbx
    0x220dd68: call   1e2ef10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>&)@plt>
    0x220dd6d: lea    rsi,[r15+0x2df0]
    0x220dd74: mov    QWORD PTR [rsp+0x700],rsi
    0x220dd7c: mov    rdi,rbx
    0x220dd7f: call   1f26030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>&)@plt>
    0x220dd84: lea    rsi,[r15+0x2e20]
    0x220dd8b: mov    QWORD PTR [rsp+0x6f8],rsi
    0x220dd93: mov    rdi,rbx
    0x220dd96: call   1e91660 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>&)@plt>
    0x220dd9b: lea    r14,[r15+0x2e50]
    0x220dda2: mov    rdi,rbx
    0x220dda5: mov    rsi,r14
    0x220dda8: call   1e49c20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&)@plt>
    0x220ddad: mov    rdi,r13
    0x220ddb0: mov    rsi,r15
    0x220ddb3: mov    rdx,QWORD PTR [rsp+0x30]
    0x220ddb8: call   1f8cd90 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ddbd: mov    rdi,r13
    0x220ddc0: mov    rsi,r15
    0x220ddc3: mov    rdx,QWORD PTR [rsp+0x48]
    0x220ddc8: call   1efcef0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ddcd: mov    rdi,r13
    0x220ddd0: mov    rsi,r15
    0x220ddd3: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ddd8: call   1f584b0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220dddd: mov    rdi,r13
    0x220dde0: mov    rsi,r15
    0x220dde3: mov    rbx,QWORD PTR [rsp+0x18]
    0x220dde8: mov    rdx,rbx
    0x220ddeb: call   1fb66b0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ddf0: mov    rdi,r13
    0x220ddf3: mov    rsi,r15
    0x220ddf6: mov    QWORD PTR [rsp+0x8],rbp
    0x220ddfb: mov    rdx,rbp
    0x220ddfe: call   1e6d120 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220de03: mov    rdi,r13
    0x220de06: mov    rsi,r15
    0x220de09: mov    rdx,rbx
    0x220de0c: call   1edea60 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220de11: mov    rdi,r13
    0x220de14: mov    rsi,r15
    0x220de17: mov    rdx,rbp
    0x220de1a: call   1ee0c50 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220de1f: mov    rdi,r13
    0x220de22: mov    rsi,r15
    0x220de25: mov    rdx,r12
    0x220de28: call   1e52090 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220de2d: mov    rdi,r13
    0x220de30: mov    rsi,r15
    0x220de33: mov    rdx,r14
    0x220de36: call   1e35880 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220de3b: mov    rdi,r13
    0x220de3e: mov    rsi,QWORD PTR [rsp+0x2a0]
    0x220de46: mov    rdx,r14
    0x220de49: call   1e4dc60 <GameCore::Definition::ResolveReferences_Adjacent_AppealYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220de4e: mov    rdi,r13
    0x220de51: mov    r12,QWORD PTR [rsp+0xb8]
    0x220de59: mov    rsi,r12
    0x220de5c: mov    rdx,r12
    0x220de5f: call   1f0ad10 <GameCore::Definition::ResolveReferences_AgendaFirstExclusions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220de64: mov    rdi,r13
    0x220de67: mov    rsi,r12
    0x220de6a: mov    rbp,QWORD PTR [rsp+0x140]
    0x220de72: mov    rdx,rbp
    0x220de75: call   1f4d1e0 <GameCore::Definition::ResolveReferences_AgendaRandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220de7a: mov    rdi,r13
    0x220de7d: mov    rsi,r12
    0x220de80: mov    rdx,r12
    0x220de83: call   1e84bf0 <GameCore::Definition::ResolveReferences_AgendaSecondExclusions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220de88: mov    rdi,r13
    0x220de8b: mov    rsi,r12
    0x220de8e: mov    rdx,QWORD PTR [rsp+0x58]
    0x220de93: call   1f5cdf0 <GameCore::Definition::ResolveReferences_AgendaTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220de98: mov    rdi,r13
    0x220de9b: mov    rbx,QWORD PTR [rsp+0x298]
    0x220dea3: mov    rsi,rbx
    0x220dea6: mov    rdx,QWORD PTR [rsp+0xc0]
    0x220deae: call   1e9aca0 <GameCore::Definition::ResolveReferences_AgendaPreferredLeaderLeaderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220deb3: mov    rdi,r13
    0x220deb6: mov    rsi,rbx
    0x220deb9: mov    rdx,rbp
    0x220debc: call   1f803d0 <GameCore::Definition::ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220dec1: mov    rdi,r13
    0x220dec4: mov    rsi,QWORD PTR [rsp+0x2c8]
    0x220decc: mov    rdx,r12
    0x220decf: call   1e4ad70 <GameCore::Definition::ResolveReferences_AgendaTagRandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ded4: mov    rdi,r13
    0x220ded7: mov    rbx,QWORD PTR [rsp+0x538]
    0x220dedf: mov    rsi,rbx
    0x220dee2: mov    QWORD PTR [rsp+0x10],r14
    0x220dee7: mov    rdx,r14
    0x220deea: call   1e83e50 <GameCore::Definition::ResolveReferences_AiBuildSpecializationPriorityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220deef: mov    rdi,r13
    0x220def2: mov    rsi,rbx
    0x220def5: mov    rdx,r14
    0x220def8: call   1e14450 <GameCore::Definition::ResolveReferences_AiBuildSpecializationYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220defd: mov    rdi,r13
    0x220df00: mov    rbp,QWORD PTR [rsp+0x530]
    0x220df08: mov    rsi,rbp
    0x220df0b: mov    rbx,QWORD PTR [rsp+0xa0]
    0x220df13: mov    rdx,rbx
    0x220df16: call   1ec3c20 <GameCore::Definition::ResolveReferences_AiListMaxDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df1b: mov    rdi,r13
    0x220df1e: mov    rsi,rbp
    0x220df21: mov    rdx,rbx
    0x220df24: call   1eb6480 <GameCore::Definition::ResolveReferences_AiListMinDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df29: mov    rdi,r13
    0x220df2c: mov    rsi,QWORD PTR [rsp+0x148]
    0x220df34: mov    rdx,QWORD PTR [rsp+0x1c8]
    0x220df3c: call   1f57d70 <GameCore::Definition::ResolveReferences_AllianceActionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x220df41: mov    rdi,r13
    0x220df44: mov    r14,QWORD PTR [rsp+0x528]
    0x220df4c: mov    rsi,r14
    0x220df4f: mov    rdx,rbx
    0x220df52: call   1e9e5a0 <GameCore::Definition::ResolveReferences_BarbarianAttackForceMaxDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df57: mov    rdi,r13
    0x220df5a: mov    rsi,r14
    0x220df5d: mov    rdx,rbx
    0x220df60: call   1f8d9c0 <GameCore::Definition::ResolveReferences_BarbarianAttackForceMinDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df65: mov    rdi,r13
    0x220df68: mov    rbx,QWORD PTR [rsp+0x520]
    0x220df70: mov    rsi,rbx
    0x220df73: mov    rdx,r14
    0x220df76: call   1e2bdc0 <GameCore::Definition::ResolveReferences_BarbarianTribeAttackCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> const&)@plt>
    0x220df7b: mov    rdi,r13
    0x220df7e: mov    rsi,rbx
    0x220df81: mov    rdx,QWORD PTR [rsp+0x28]
    0x220df86: call   1ea10b0 <GameCore::Definition::ResolveReferences_BarbarianTribeRequiredResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220df8b: mov    rdi,r13
    0x220df8e: mov    rsi,rbx
    0x220df91: mov    r12,QWORD PTR [rsp+0x548]
    0x220df99: mov    rdx,r12
    0x220df9c: call   1e3a510 <GameCore::Definition::ResolveReferences_BarbarianTribeTribeNames(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> const&)@plt>
    0x220dfa1: mov    rdi,r13
    0x220dfa4: mov    rsi,QWORD PTR [rsp+0x6e8]
    0x220dfac: mov    rbp,QWORD PTR [rsp+0x540]
    0x220dfb4: mov    rdx,rbp
    0x220dfb7: call   1ef3b70 <GameCore::Definition::ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> const&)@plt>
    0x220dfbc: mov    rdi,r13
    0x220dfbf: mov    rsi,rbp
    0x220dfc2: mov    rdx,rbx
    0x220dfc5: call   1f4c510 <GameCore::Definition::ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> const&)@plt>
    0x220dfca: mov    rdi,r13
    0x220dfcd: mov    rsi,r12
    0x220dfd0: mov    rdx,r14
    0x220dfd3: call   1fa8a60 <GameCore::Definition::ResolveReferences_BarbarianTribeNameAttackCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> const&)@plt>
    0x220dfd8: mov    rdi,r13
    0x220dfdb: mov    rsi,r12
    0x220dfde: mov    rdx,rbx
    0x220dfe1: call   1f05a20 <GameCore::Definition::ResolveReferences_BarbarianTribeNameTribeTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> const&)@plt>
    0x220dfe6: mov    rdi,r13
    0x220dfe9: mov    rsi,QWORD PTR [rsp+0x2d0]
    0x220dff1: mov    rdx,QWORD PTR [rsp+0x288]
    0x220dff9: call   1f43f30 <GameCore::Definition::ResolveReferences_BehaviorTreeTriggerCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> const&)@plt>
    0x220dffe: mov    rdi,r13
    0x220e001: mov    rsi,QWORD PTR [rsp+0x6e0]
    0x220e009: mov    rdx,QWORD PTR [rsp+0x6d8]
    0x220e011: call   1e027d0 <GameCore::Definition::ResolveReferences_BeliefBeliefClassTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> const&)@plt>
    0x220e016: mov    rdi,r13
    0x220e019: mov    rbx,QWORD PTR [rsp+0xc8]
    0x220e021: mov    rsi,rbx
    0x220e024: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220e02c: call   1f8f750 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220e031: mov    rdi,r13
    0x220e034: mov    rsi,rbx
    0x220e037: mov    rdx,QWORD PTR [rsp+0x20]
    0x220e03c: call   1e38e10 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e041: mov    rdi,r13
    0x220e044: mov    rsi,rbx
    0x220e047: mov    rdx,QWORD PTR [rsp+0x38]
    0x220e04c: call   1e38c20 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e051: mov    rdi,r13
    0x220e054: mov    rbp,QWORD PTR [rsp+0xf8]
    0x220e05c: mov    rsi,rbp
    0x220e05f: mov    rbx,QWORD PTR [rsp+0x18]
    0x220e064: mov    rdx,rbx
    0x220e067: call   1e35f10 <GameCore::Definition::ResolveReferences_BoostBoostingCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e06c: mov    rdi,r13
    0x220e06f: mov    rsi,rbp
    0x220e072: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e077: call   1e99560 <GameCore::Definition::ResolveReferences_BoostBoostingTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e07c: mov    rdi,r13
    0x220e07f: mov    rsi,rbp
    0x220e082: mov    rdx,QWORD PTR [rsp+0x278]
    0x220e08a: call   1ee2ac0 <GameCore::Definition::ResolveReferences_BoostBoostReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> const&)@plt>
    0x220e08f: mov    rdi,r13
    0x220e092: mov    rsi,rbp
    0x220e095: mov    rdx,QWORD PTR [rsp+0x50]
    0x220e09a: call   1ef74a0 <GameCore::Definition::ResolveReferences_BoostBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e09f: mov    rdi,r13
    0x220e0a2: mov    rsi,rbp
    0x220e0a5: mov    rdx,rbx
    0x220e0a8: call   1faf920 <GameCore::Definition::ResolveReferences_BoostCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e0ad: mov    rdi,r13
    0x220e0b0: mov    rsi,rbp
    0x220e0b3: mov    rdx,QWORD PTR [rsp+0x30]
    0x220e0b8: call   1f04610 <GameCore::Definition::ResolveReferences_BoostDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e0bd: mov    rdi,r13
    0x220e0c0: mov    rsi,rbp
    0x220e0c3: mov    rdx,QWORD PTR [rsp+0x2e8]
    0x220e0cb: call   1ed3bf0 <GameCore::Definition::ResolveReferences_BoostGovernmentTierReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> const&)@plt>
    0x220e0d0: mov    rdi,r13
    0x220e0d3: mov    rsi,rbp
    0x220e0d6: mov    r12,QWORD PTR [rsp+0x60]
    0x220e0db: mov    rdx,r12
    0x220e0de: call   1f37740 <GameCore::Definition::ResolveReferences_BoostImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220e0e3: mov    rdi,r13
    0x220e0e6: mov    rsi,rbp
    0x220e0e9: mov    r14,QWORD PTR [rsp+0x28]
    0x220e0ee: mov    rdx,r14
    0x220e0f1: call   1ea3900 <GameCore::Definition::ResolveReferences_BoostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e0f6: mov    rdi,r13
    0x220e0f9: mov    rsi,rbp
    0x220e0fc: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e101: call   1f744a0 <GameCore::Definition::ResolveReferences_BoostTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e106: mov    rdi,r13
    0x220e109: mov    rsi,rbp
    0x220e10c: mov    rbx,QWORD PTR [rsp+0x38]
    0x220e111: mov    rdx,rbx
    0x220e114: call   1eeba00 <GameCore::Definition::ResolveReferences_BoostUnit1Reference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e119: mov    rdi,r13
    0x220e11c: mov    rsi,rbp
    0x220e11f: mov    rdx,rbx
    0x220e122: call   1e9c100 <GameCore::Definition::ResolveReferences_BoostUnit2Reference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e127: mov    rdi,r13
    0x220e12a: mov    rsi,QWORD PTR [rsp+0x6d0]
    0x220e132: mov    rdx,QWORD PTR [rsp+0x278]
    0x220e13a: call   1f534e0 <GameCore::Definition::ResolveReferences_BoostHandlerBoostTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> const&)@plt>
    0x220e13f: mov    rdi,r13
    0x220e142: mov    rbp,QWORD PTR [rsp+0x50]
    0x220e147: mov    rsi,rbp
    0x220e14a: mov    rbx,QWORD PTR [rsp+0x30]
    0x220e14f: mov    rdx,rbx
    0x220e152: call   1e55a50 <GameCore::Definition::ResolveReferences_BuildingAdjacentDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e157: mov    rdi,r13
    0x220e15a: mov    rsi,rbp
    0x220e15d: mov    rdx,r12
    0x220e160: call   1e29cf0 <GameCore::Definition::ResolveReferences_BuildingAdjacentImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220e165: mov    rdi,r13
    0x220e168: mov    rsi,rbp
    0x220e16b: mov    rdx,r14
    0x220e16e: call   1f53ce0 <GameCore::Definition::ResolveReferences_BuildingAdjacentResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e173: mov    rdi,r13
    0x220e176: mov    rsi,rbp
    0x220e179: mov    rdx,QWORD PTR [rsp+0x248]
    0x220e181: call   1ee5cc0 <GameCore::Definition::ResolveReferences_BuildingCitizenYieldChangesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> const&)@plt>
    0x220e186: mov    rdi,r13
    0x220e189: mov    rsi,rbp
    0x220e18c: mov    r14,QWORD PTR [rsp+0x40]
    0x220e191: mov    rdx,r14
    0x220e194: call   1e4c770 <GameCore::Definition::ResolveReferences_BuildingCityAdjacentTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220e199: mov    rdi,r13
    0x220e19c: mov    rsi,rbp
    0x220e19f: mov    rdx,rbp
    0x220e1a2: call   1ead800 <GameCore::Definition::ResolveReferences_BuildingDependentBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e1a7: mov    rdi,r13
    0x220e1aa: mov    rsi,rbp
    0x220e1ad: mov    rdx,QWORD PTR [rsp+0x240]
    0x220e1b5: call   1f962d0 <GameCore::Definition::ResolveReferences_BuildingGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> const&)@plt>
    0x220e1ba: mov    rdi,r13
    0x220e1bd: mov    rsi,rbp
    0x220e1c0: mov    r12,rbp
    0x220e1c3: mov    rdx,QWORD PTR [rsp+0x238]
    0x220e1cb: call   1e4f0c0 <GameCore::Definition::ResolveReferences_BuildingGreatWorkCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> const&)@plt>
    0x220e1d0: mov    rdi,r13
    0x220e1d3: mov    rsi,r12
    0x220e1d6: mov    rdx,QWORD PTR [rsp+0x1f8]
    0x220e1de: call   1ecdd80 <GameCore::Definition::ResolveReferences_BuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> const&)@plt>
    0x220e1e3: mov    rdi,r13
    0x220e1e6: mov    rsi,r12
    0x220e1e9: mov    rdx,r12
    0x220e1ec: call   1f5f650 <GameCore::Definition::ResolveReferences_BuildingPrereqBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e1f1: mov    rdi,r13
    0x220e1f4: mov    rsi,r12
    0x220e1f7: mov    rdx,QWORD PTR [rsp+0x18]
    0x220e1fc: call   1e7c690 <GameCore::Definition::ResolveReferences_BuildingPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e201: mov    rdi,r13
    0x220e204: mov    rsi,r12
    0x220e207: mov    rdx,rbx
    0x220e20a: call   1e41ed0 <GameCore::Definition::ResolveReferences_BuildingPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e20f: mov    rdi,r13
    0x220e212: mov    rsi,r12
    0x220e215: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e21a: call   1e19660 <GameCore::Definition::ResolveReferences_BuildingPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e21f: mov    rdi,r13
    0x220e222: mov    rsi,r12
    0x220e225: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e22a: call   1f18290 <GameCore::Definition::ResolveReferences_BuildingPurchaseYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e22f: mov    rdi,r13
    0x220e232: mov    rsi,r12
    0x220e235: mov    rbx,QWORD PTR [rsp+0x218]
    0x220e23d: mov    rdx,rbx
    0x220e240: call   1e94030 <GameCore::Definition::ResolveReferences_BuildingReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> const&)@plt>
    0x220e245: mov    rdi,r13
    0x220e248: mov    rsi,r12
    0x220e24b: mov    rdx,rbx
    0x220e24e: call   1f3e730 <GameCore::Definition::ResolveReferences_BuildingReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> const&)@plt>
    0x220e253: mov    rdi,r13
    0x220e256: mov    rsi,r12
    0x220e259: mov    rbx,QWORD PTR [rsp+0x48]
    0x220e25e: mov    rdx,rbx
    0x220e261: call   1e0c7a0 <GameCore::Definition::ResolveReferences_BuildingRequiredFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220e266: mov    rdi,r13
    0x220e269: mov    rsi,r12
    0x220e26c: mov    rdx,QWORD PTR [rsp+0x78]
    0x220e271: call   1f73f00 <GameCore::Definition::ResolveReferences_BuildingStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220e276: mov    rdi,r13
    0x220e279: mov    rsi,r12
    0x220e27c: mov    rdx,QWORD PTR [rsp+0x58]
    0x220e281: call   1e4a980 <GameCore::Definition::ResolveReferences_BuildingTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e286: mov    rdi,r13
    0x220e289: mov    rsi,r12
    0x220e28c: mov    rdx,QWORD PTR [rsp+0x38]
    0x220e291: call   1eec170 <GameCore::Definition::ResolveReferences_BuildingUnitsPermittedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e296: mov    rdi,r13
    0x220e299: mov    rsi,r12
    0x220e29c: mov    rdx,rbx
    0x220e29f: call   1ed05c0 <GameCore::Definition::ResolveReferences_BuildingValidFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220e2a4: mov    rdi,r13
    0x220e2a7: mov    rsi,r12
    0x220e2aa: mov    rdx,r14
    0x220e2ad: call   1f631d0 <GameCore::Definition::ResolveReferences_BuildingValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220e2b2: mov    rdi,r13
    0x220e2b5: mov    rsi,r12
    0x220e2b8: mov    r14,QWORD PTR [rsp+0x448]
    0x220e2c0: mov    rdx,r14
    0x220e2c3: call   1f1bc20 <GameCore::Definition::ResolveReferences_BuildingYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> const&)@plt>
    0x220e2c8: mov    rdi,r13
    0x220e2cb: mov    rsi,r12
    0x220e2ce: mov    rdx,QWORD PTR [rsp+0x220]
    0x220e2d6: call   1e05e80 <GameCore::Definition::ResolveReferences_BuildingYieldDistrictCopyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> const&)@plt>
    0x220e2db: mov    rdi,r13
    0x220e2de: mov    rsi,r12
    0x220e2e1: mov    rdx,QWORD PTR [rsp+0x6c0]
    0x220e2e9: call   1e68990 <GameCore::Definition::ResolveReferences_BuildingYieldsPerEra(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> const&)@plt>
    0x220e2ee: mov    rdi,r13
    0x220e2f1: mov    rsi,QWORD PTR [rsp+0x248]
    0x220e2f9: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e2fe: call   1f8d710 <GameCore::Definition::ResolveReferences_Building_CitizenYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e303: mov    rdi,r13
    0x220e306: mov    rbp,QWORD PTR [rsp+0x240]
    0x220e30e: mov    rsi,rbp
    0x220e311: mov    rdx,r12
    0x220e314: call   1fa9c90 <GameCore::Definition::ResolveReferences_Building_GreatPersonPointBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e319: mov    rdi,r13
    0x220e31c: mov    rsi,rbp
    0x220e31f: mov    rdx,QWORD PTR [rsp+0x68]
    0x220e324: call   1ea8480 <GameCore::Definition::ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220e329: mov    rdi,r13
    0x220e32c: mov    rsi,QWORD PTR [rsp+0x238]
    0x220e334: mov    rdx,QWORD PTR [rsp+0xd0]
    0x220e33c: call   1fb04d0 <GameCore::Definition::ResolveReferences_Building_GreatWorkValidObjectTypes(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220e341: mov    rdi,r13
    0x220e344: mov    rbp,QWORD PTR [rsp+0x458]
    0x220e34c: mov    rsi,rbp
    0x220e34f: mov    rdx,r12
    0x220e352: call   1f1b090 <GameCore::Definition::ResolveReferences_Building_ResourceCostBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e357: mov    rdi,r13
    0x220e35a: mov    rsi,rbp
    0x220e35d: mov    rbx,QWORD PTR [rsp+0x28]
    0x220e362: mov    rdx,rbx
    0x220e365: call   1ed8490 <GameCore::Definition::ResolveReferences_Building_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e36a: mov    rdi,r13
    0x220e36d: mov    rsi,QWORD PTR [rsp+0x6c8]
    0x220e375: mov    rdx,r12
    0x220e378: call   1ef8080 <GameCore::Definition::ResolveReferences_Building_TourismBomb_XP2BuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e37d: mov    rdi,r13
    0x220e380: mov    rbp,QWORD PTR [rsp+0x450]
    0x220e388: mov    rsi,rbp
    0x220e38b: mov    rdx,r12
    0x220e38e: call   1efd560 <GameCore::Definition::ResolveReferences_Building_XP2BuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e393: mov    rdi,r13
    0x220e396: mov    rsi,rbp
    0x220e399: mov    rdx,rbx
    0x220e39c: call   1e5cef0 <GameCore::Definition::ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e3a1: mov    rdi,r13
    0x220e3a4: mov    rsi,r14
    0x220e3a7: mov    r14,QWORD PTR [rsp+0x10]
    0x220e3ac: mov    rdx,r14
    0x220e3af: call   1e51d10 <GameCore::Definition::ResolveReferences_Building_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3b4: mov    rdi,r13
    0x220e3b7: mov    rsi,QWORD PTR [rsp+0x6b0]
    0x220e3bf: mov    rdx,r14
    0x220e3c2: call   1f1b730 <GameCore::Definition::ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3c7: mov    rdi,r13
    0x220e3ca: mov    rbx,QWORD PTR [rsp+0x220]
    0x220e3d2: mov    rsi,rbx
    0x220e3d5: mov    rdx,r12
    0x220e3d8: call   1e01ff0 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e3dd: mov    rdi,r13
    0x220e3e0: mov    rsi,rbx
    0x220e3e3: mov    rdx,r14
    0x220e3e6: call   1e2f7f0 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3eb: mov    rdi,r13
    0x220e3ee: mov    rsi,rbx
    0x220e3f1: mov    rdx,r14
    0x220e3f4: call   1ead440 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3f9: mov    rdi,r13
    0x220e3fc: mov    rsi,QWORD PTR [rsp+0x6b8]
    0x220e404: mov    rdx,r12
    0x220e407: call   1e7a780 <GameCore::Definition::ResolveReferences_BuildingConditionBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e40c: mov    rdi,r13
    0x220e40f: mov    rbx,QWORD PTR [rsp+0x440]
    0x220e417: mov    rsi,rbx
    0x220e41a: mov    rdx,r12
    0x220e41d: call   1e82940 <GameCore::Definition::ResolveReferences_BuildingPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e422: mov    rdi,r13
    0x220e425: mov    rsi,rbx
    0x220e428: mov    rdx,r12
    0x220e42b: call   1e5ece0 <GameCore::Definition::ResolveReferences_BuildingPrereqPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e430: mov    rdi,r13
    0x220e433: mov    rbx,QWORD PTR [rsp+0x218]
    0x220e43b: mov    rsi,rbx
    0x220e43e: mov    rdx,r12
    0x220e441: call   1e20340 <GameCore::Definition::ResolveReferences_BuildingReplaceBaseBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e446: mov    rdi,r13
    0x220e449: mov    rsi,rbx
    0x220e44c: mov    rdx,r12
    0x220e44f: call   1f40dd0 <GameCore::Definition::ResolveReferences_BuildingReplaceReplacementBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e454: mov    rdi,r13
    0x220e457: mov    rbp,QWORD PTR [rsp+0x18]
    0x220e45c: mov    rsi,rbp
    0x220e45f: mov    rdx,QWORD PTR [rsp+0xf8]
    0x220e467: call   1f62750 <GameCore::Definition::ResolveReferences_CivicBoostCollectionRef(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> const&)@plt>
    0x220e46c: mov    rdi,r13
    0x220e46f: mov    rsi,rbp
    0x220e472: mov    rdx,r12
    0x220e475: call   1fa31e0 <GameCore::Definition::ResolveReferences_CivicBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e47a: mov    rdi,r13
    0x220e47d: mov    rsi,rbp
    0x220e480: mov    rdx,QWORD PTR [rsp+0x30]
    0x220e485: call   1ea60f0 <GameCore::Definition::ResolveReferences_CivicDistrictCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e48a: mov    rdi,r13
    0x220e48d: mov    rsi,rbp
    0x220e490: mov    r12,QWORD PTR [rsp+0x20]
    0x220e495: mov    rdx,r12
    0x220e498: call   1e45e40 <GameCore::Definition::ResolveReferences_CivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e49d: mov    rdi,r13
    0x220e4a0: mov    rsi,rbp
    0x220e4a3: mov    rdx,QWORD PTR [rsp+0xe0]
    0x220e4ab: call   1f2a1d0 <GameCore::Definition::ResolveReferences_CivicGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220e4b0: mov    rdi,r13
    0x220e4b3: mov    rsi,rbp
    0x220e4b6: mov    rdx,QWORD PTR [rsp+0x88]
    0x220e4be: call   1e1cba0 <GameCore::Definition::ResolveReferences_CivicImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220e4c3: mov    rdi,r13
    0x220e4c6: mov    rsi,rbp
    0x220e4c9: mov    r14,QWORD PTR [rsp+0x38]
    0x220e4ce: mov    rdx,r14
    0x220e4d1: call   1e1e110 <GameCore::Definition::ResolveReferences_CivicMandatoryObsoleteCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e4d6: mov    rdi,r13
    0x220e4d9: mov    rsi,rbp
    0x220e4dc: mov    rdx,r14
    0x220e4df: call   1ee05e0 <GameCore::Definition::ResolveReferences_CivicObsoleteCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e4e4: mov    rdi,r13
    0x220e4e7: mov    rsi,rbp
    0x220e4ea: mov    rdx,QWORD PTR [rsp+0x90]
    0x220e4f2: call   1faab30 <GameCore::Definition::ResolveReferences_CivicPolicyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220e4f7: mov    rdi,r13
    0x220e4fa: mov    rsi,rbp
    0x220e4fd: mov    rbx,QWORD PTR [rsp+0x3d0]
    0x220e505: mov    rdx,rbx
    0x220e508: call   1e21190 <GameCore::Definition::ResolveReferences_CivicPrereqCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> const&)@plt>
    0x220e50d: mov    rdi,r13
    0x220e510: mov    rsi,rbp
    0x220e513: mov    rdx,QWORD PTR [rsp+0xb0]
    0x220e51b: call   1fa9440 <GameCore::Definition::ResolveReferences_CivicStartingCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> const&)@plt>
    0x220e520: mov    rdi,r13
    0x220e523: mov    rsi,rbp
    0x220e526: mov    rdx,r14
    0x220e529: call   1f52790 <GameCore::Definition::ResolveReferences_CivicUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e52e: mov    rdi,r13
    0x220e531: mov    rsi,rbx
    0x220e534: mov    rdx,rbp
    0x220e537: call   1e0d000 <GameCore::Definition::ResolveReferences_CivicPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e53c: mov    rdi,r13
    0x220e53f: mov    rsi,rbx
    0x220e542: mov    rdx,rbp
    0x220e545: call   1dff730 <GameCore::Definition::ResolveReferences_CivicPrereqPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e54a: mov    rdi,r13
    0x220e54d: mov    rsi,QWORD PTR [rsp+0x6a0]
    0x220e555: mov    rdx,rbp
    0x220e558: mov    r14,rbp
    0x220e55b: call   1ecc310 <GameCore::Definition::ResolveReferences_CivicRandomCostCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e560: mov    rdi,r13
    0x220e563: mov    rbx,QWORD PTR [rsp+0x80]
    0x220e56b: mov    rsi,rbx
    0x220e56e: mov    rdx,QWORD PTR [rsp+0x698]
    0x220e576: call   1f78f80 <GameCore::Definition::ResolveReferences_CivilizationCitizenNameCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> const&)@plt>
    0x220e57b: mov    rdi,r13
    0x220e57e: mov    rsi,rbx
    0x220e581: mov    rdx,QWORD PTR [rsp+0x6a8]
    0x220e589: call   1e0f840 <GameCore::Definition::ResolveReferences_CivilizationCityNameCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> const&)@plt>
    0x220e58e: mov    rdi,r13
    0x220e591: mov    rsi,rbx
    0x220e594: mov    rdx,QWORD PTR [rsp+0x2e0]
    0x220e59c: call   1f47940 <GameCore::Definition::ResolveReferences_CivilizationReligionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&)@plt>
    0x220e5a1: mov    rdi,r13
    0x220e5a4: mov    rsi,rbx
    0x220e5a7: mov    rdx,QWORD PTR [rsp+0x120]
    0x220e5af: call   1e485e0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasFeatureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> const&)@plt>
    0x220e5b4: mov    rdi,r13
    0x220e5b7: mov    rsi,rbx
    0x220e5ba: mov    rdx,QWORD PTR [rsp+0x128]
    0x220e5c2: call   1e902c0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> const&)@plt>
    0x220e5c7: mov    rdi,r13
    0x220e5ca: mov    rsi,rbx
    0x220e5cd: mov    rdx,QWORD PTR [rsp+0x2c0]
    0x220e5d5: call   1e1fad0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasRiverCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> const&)@plt>
    0x220e5da: mov    rdi,r13
    0x220e5dd: mov    rsi,rbx
    0x220e5e0: mov    rdx,QWORD PTR [rsp+0x130]
    0x220e5e8: call   1e87320 <GameCore::Definition::ResolveReferences_CivilizationStartBiasTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> const&)@plt>
    0x220e5ed: mov    rdi,r13
    0x220e5f0: mov    rsi,rbx
    0x220e5f3: mov    rdx,QWORD PTR [rsp+0x58]
    0x220e5f8: call   1f57960 <GameCore::Definition::ResolveReferences_CivilizationTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e5fd: mov    rdi,r13
    0x220e600: mov    rsi,QWORD PTR [rsp+0xd8]
    0x220e608: mov    rdx,QWORD PTR [rsp+0x1d0]
    0x220e610: call   1e08ad0 <GameCore::Definition::ResolveReferences_CivilizationLevelDiplomaticStartCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> const&)@plt>
    0x220e615: mov    rdi,r13
    0x220e618: mov    rbp,QWORD PTR [rsp+0x1c0]
    0x220e620: mov    rsi,rbp
    0x220e623: mov    rdx,QWORD PTR [rsp+0x690]
    0x220e62b: call   1e703c0 <GameCore::Definition::ResolveReferences_CommemorationTypeCommemorationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> const&)@plt>
    0x220e630: mov    rdi,r13
    0x220e633: mov    rsi,rbp
    0x220e636: mov    rdx,QWORD PTR [rsp+0x688]
    0x220e63e: call   1fb51d0 <GameCore::Definition::ResolveReferences_CommemorationTypeComplimentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> const&)@plt>
    0x220e643: mov    rdi,r13
    0x220e646: mov    rsi,rbp
    0x220e649: mov    rbx,r12
    0x220e64c: mov    rdx,rbx
    0x220e64f: call   1f16930 <GameCore::Definition::ResolveReferences_CommemorationTypeMaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e654: mov    rdi,r13
    0x220e657: mov    rsi,rbp
    0x220e65a: mov    r12,rbp
    0x220e65d: mov    rdx,rbx
    0x220e660: call   1eb5800 <GameCore::Definition::ResolveReferences_CommemorationTypeMinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e665: mov    rdi,r13
    0x220e668: mov    rbp,QWORD PTR [rsp+0xf0]
    0x220e670: mov    rsi,rbp
    0x220e673: mov    rdx,QWORD PTR [rsp+0xe8]
    0x220e67b: call   1efde10 <GameCore::Definition::ResolveReferences_CongressAiChangeDiscussionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> const&)@plt>
    0x220e680: mov    rdi,r13
    0x220e683: mov    rsi,rbp
    0x220e686: mov    rdx,QWORD PTR [rsp+0x70]
    0x220e68b: call   1ecbc40 <GameCore::Definition::ResolveReferences_CongressAiChangePseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220e690: mov    rdi,r13
    0x220e693: mov    rsi,rbp
    0x220e696: mov    rdx,QWORD PTR [rsp+0x228]
    0x220e69e: call   1e11b50 <GameCore::Definition::ResolveReferences_CongressAiChangeResolutionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> const&)@plt>
    0x220e6a3: mov    rdi,r13
    0x220e6a6: mov    rsi,rbp
    0x220e6a9: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e6ae: call   1f54f80 <GameCore::Definition::ResolveReferences_CongressAiChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e6b3: mov    rdi,r13
    0x220e6b6: mov    rbp,QWORD PTR [rsp+0x1c8]
    0x220e6be: mov    rsi,rbp
    0x220e6c1: mov    rdx,r14
    0x220e6c4: call   1e36610 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6c9: mov    rdi,r13
    0x220e6cc: mov    rsi,rbp
    0x220e6cf: mov    rdx,r14
    0x220e6d2: call   1e419f0 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6d7: mov    rdi,r13
    0x220e6da: mov    rsi,rbp
    0x220e6dd: mov    rbx,QWORD PTR [rsp+0x8]
    0x220e6e2: mov    rdx,rbx
    0x220e6e5: call   1e03060 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e6ea: mov    rdi,r13
    0x220e6ed: mov    rsi,rbp
    0x220e6f0: mov    rdx,r14
    0x220e6f3: call   1e33660 <GameCore::Definition::ResolveReferences_DiplomaticActionTargetPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6f8: mov    rdi,r13
    0x220e6fb: mov    rsi,rbp
    0x220e6fe: mov    rdx,rbx
    0x220e701: call   1e96030 <GameCore::Definition::ResolveReferences_DiplomaticActionTargetPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e706: mov    rdi,r13
    0x220e709: mov    rsi,rbp
    0x220e70c: mov    r14,rbp
    0x220e70f: mov    rbx,QWORD PTR [rsp+0x378]
    0x220e717: mov    rdx,rbx
    0x220e71a: call   1fa16c0 <GameCore::Definition::ResolveReferences_DiplomaticActionValidStates(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e71f: mov    rdi,r13
    0x220e722: mov    rbp,QWORD PTR [rsp+0x3c8]
    0x220e72a: mov    rsi,rbp
    0x220e72d: mov    rdx,QWORD PTR [rsp+0x148]
    0x220e735: call   1e4d340 <GameCore::Definition::ResolveReferences_DiplomaticAction_XP1AllianceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> const&)@plt>
    0x220e73a: mov    rdi,r13
    0x220e73d: mov    rsi,rbp
    0x220e740: mov    rdx,r12
    0x220e743: call   1f4c2a0 <GameCore::Definition::ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> const&)@plt>
    0x220e748: mov    rdi,r13
    0x220e74b: mov    rbp,QWORD PTR [rsp+0x1d0]
    0x220e753: mov    rsi,rbp
    0x220e756: mov    rdx,rbx
    0x220e759: mov    r12,rbx
    0x220e75c: call   1e9e600 <GameCore::Definition::ResolveReferences_DiplomaticStartStateDiplomaticStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e761: mov    rdi,r13
    0x220e764: mov    rsi,rbp
    0x220e767: mov    rbx,rbp
    0x220e76a: mov    rbp,QWORD PTR [rsp+0xd8]
    0x220e772: mov    rdx,rbp
    0x220e775: call   1e49800 <GameCore::Definition::ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e77a: mov    rdi,r13
    0x220e77d: mov    rsi,rbx
    0x220e780: mov    rdx,rbp
    0x220e783: call   1ec5300 <GameCore::Definition::ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e788: mov    rdi,r13
    0x220e78b: mov    rbp,r12
    0x220e78e: mov    rsi,rbp
    0x220e791: mov    rbx,QWORD PTR [rsp+0x3c0]
    0x220e799: mov    rdx,rbx
    0x220e79c: call   1f8d300 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionActionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> const&)@plt>
    0x220e7a1: mov    rdi,r13
    0x220e7a4: mov    rsi,rbp
    0x220e7a7: mov    r12,QWORD PTR [rsp+0x3b8]
    0x220e7af: mov    rdx,r12
    0x220e7b2: call   1e14b80 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionsOut(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> const&)@plt>
    0x220e7b7: mov    rdi,r13
    0x220e7ba: mov    rsi,rbp
    0x220e7bd: mov    rdx,rbx
    0x220e7c0: call   1f309e0 <GameCore::Definition::ResolveReferences_DiplomaticStateValidActions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> const&)@plt>
    0x220e7c5: mov    rdi,r13
    0x220e7c8: mov    rsi,rbx
    0x220e7cb: mov    rdx,r14
    0x220e7ce: call   1e7a050 <GameCore::Definition::ResolveReferences_DiplomaticStateActionDiplomaticActionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x220e7d3: mov    rdi,r13
    0x220e7d6: mov    rsi,rbx
    0x220e7d9: mov    rdx,rbp
    0x220e7dc: call   1f51020 <GameCore::Definition::ResolveReferences_DiplomaticStateActionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7e1: mov    rdi,r13
    0x220e7e4: mov    rsi,r12
    0x220e7e7: mov    rdx,rbp
    0x220e7ea: call   1f75180 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionBaseStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7ef: mov    rdi,r13
    0x220e7f2: mov    rsi,r12
    0x220e7f5: mov    rdx,rbp
    0x220e7f8: call   1e11c80 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7fd: mov    rdi,r13
    0x220e800: mov    r14,QWORD PTR [rsp+0x3a8]
    0x220e808: mov    rsi,r14
    0x220e80b: mov    rdx,rbp
    0x220e80e: mov    r12,rbp
    0x220e811: call   1f08620 <GameCore::Definition::ResolveReferences_DiplomaticTriggerRequiredStateCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e816: mov    rdi,r13
    0x220e819: mov    rbx,QWORD PTR [rsp+0x3b0]
    0x220e821: mov    rsi,rbx
    0x220e824: mov    rbp,QWORD PTR [rsp+0xd8]
    0x220e82c: mov    rdx,rbp
    0x220e82f: call   1e030b0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e834: mov    rdi,r13
    0x220e837: mov    rsi,rbx
    0x220e83a: mov    rdx,rbp
    0x220e83d: call   1f0c0d0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e842: mov    rdi,r13
    0x220e845: mov    rsi,rbx
    0x220e848: mov    rdx,r12
    0x220e84b: call   1f293a0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e850: mov    rdi,r13
    0x220e853: mov    rsi,rbx
    0x220e856: mov    rdx,r14
    0x220e859: call   1eee050 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> const&)@plt>
    0x220e85e: mov    rdi,r13
    0x220e861: mov    rsi,QWORD PTR [rsp+0x680]
    0x220e869: mov    rdx,r12
    0x220e86c: call   1efa2d0 <GameCore::Definition::ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e871: mov    rdi,r13
    0x220e874: mov    rbx,QWORD PTR [rsp+0x3a0]
    0x220e87c: mov    rsi,rbx
    0x220e87f: mov    rdx,QWORD PTR [rsp+0x1a0]
    0x220e887: call   1f8a210 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&)@plt>
    0x220e88c: mov    rdi,r13
    0x220e88f: mov    rsi,rbx
    0x220e892: mov    rbp,QWORD PTR [rsp+0x8]
    0x220e897: mov    rdx,rbp
    0x220e89a: call   1e18c40 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e89f: mov    rdi,r13
    0x220e8a2: mov    rsi,rbx
    0x220e8a5: mov    r14,QWORD PTR [rsp+0x58]
    0x220e8aa: mov    rdx,r14
    0x220e8ad: call   1f9aad0 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourceTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e8b2: mov    rdi,r13
    0x220e8b5: mov    rsi,QWORD PTR [rsp+0x678]
    0x220e8bd: mov    rdx,r14
    0x220e8c0: call   1ed14e0 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e8c5: mov    rdi,r13
    0x220e8c8: mov    rbx,QWORD PTR [rsp+0xe8]
    0x220e8d0: mov    rsi,rbx
    0x220e8d3: mov    rdx,QWORD PTR [rsp+0xf0]
    0x220e8db: call   1fa0f20 <GameCore::Definition::ResolveReferences_DiscussionAiChangeCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> const&)@plt>
    0x220e8e0: mov    rdi,r13
    0x220e8e3: mov    rsi,rbx
    0x220e8e6: mov    rdx,QWORD PTR [rsp+0x150]
    0x220e8ee: call   1f219f0 <GameCore::Definition::ResolveReferences_DiscussionEmergencyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220e8f3: mov    rdi,r13
    0x220e8f6: mov    rbx,QWORD PTR [rsp+0x30]
    0x220e8fb: mov    rsi,rbx
    0x220e8fe: mov    rdx,QWORD PTR [rsp+0x2a0]
    0x220e906: call   1f98c30 <GameCore::Definition::ResolveReferences_DistrictAdjacencyAppealYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> const&)@plt>
    0x220e90b: mov    rdi,r13
    0x220e90e: mov    rsi,rbx
    0x220e911: mov    r12,QWORD PTR [rsp+0x318]
    0x220e919: mov    rdx,r12
    0x220e91c: call   1f7d850 <GameCore::Definition::ResolveReferences_DistrictAdjacencyYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> const&)@plt>
    0x220e921: mov    rdi,r13
    0x220e924: mov    rsi,rbx
    0x220e927: mov    rdx,QWORD PTR [rsp+0x6f0]
    0x220e92f: call   1e954b0 <GameCore::Definition::ResolveReferences_DistrictAppealHousingChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> const&)@plt>
    0x220e934: mov    rdi,r13
    0x220e937: mov    rsi,rbx
    0x220e93a: mov    rdx,QWORD PTR [rsp+0x50]
    0x220e93f: call   1e79fc0 <GameCore::Definition::ResolveReferences_DistrictBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e944: mov    rdi,r13
    0x220e947: mov    rsi,rbx
    0x220e94a: mov    rdx,QWORD PTR [rsp+0x178]
    0x220e952: call   1f27630 <GameCore::Definition::ResolveReferences_DistrictCitizenGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> const&)@plt>
    0x220e957: mov    rdi,r13
    0x220e95a: mov    rsi,rbx
    0x220e95d: mov    rdx,QWORD PTR [rsp+0x170]
    0x220e965: call   1f4e630 <GameCore::Definition::ResolveReferences_DistrictCitizenYieldChangesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> const&)@plt>
    0x220e96a: mov    rdi,r13
    0x220e96d: mov    rsi,rbx
    0x220e970: mov    rdx,QWORD PTR [rsp+0x2f0]
    0x220e978: call   1e30910 <GameCore::Definition::ResolveReferences_DistrictExclusionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> const&)@plt>
    0x220e97d: mov    rdi,r13
    0x220e980: mov    rsi,rbx
    0x220e983: mov    rdx,QWORD PTR [rsp+0x168]
    0x220e98b: call   1f16b50 <GameCore::Definition::ResolveReferences_DistrictGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> const&)@plt>
    0x220e990: mov    rdi,r13
    0x220e993: mov    rsi,rbx
    0x220e996: mov    rdx,QWORD PTR [rsp+0x200]
    0x220e99e: call   1f3fec0 <GameCore::Definition::ResolveReferences_DistrictMutuallyExclusiveDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> const&)@plt>
    0x220e9a3: mov    rdi,r13
    0x220e9a6: mov    rsi,rbx
    0x220e9a9: mov    rdx,QWORD PTR [rsp+0x18]
    0x220e9ae: call   1e08510 <GameCore::Definition::ResolveReferences_DistrictPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e9b3: mov    rdi,r13
    0x220e9b6: mov    rsi,rbx
    0x220e9b9: mov    rdx,rbp
    0x220e9bc: call   1e01790 <GameCore::Definition::ResolveReferences_DistrictPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e9c1: mov    rdi,r13
    0x220e9c4: mov    rsi,rbx
    0x220e9c7: mov    rdx,QWORD PTR [rsp+0x98]
    0x220e9cf: call   1f04310 <GameCore::Definition::ResolveReferences_DistrictProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220e9d4: mov    rdi,r13
    0x220e9d7: mov    rsi,rbx
    0x220e9da: mov    rbp,QWORD PTR [rsp+0x158]
    0x220e9e2: mov    rdx,rbp
    0x220e9e5: call   1ee6d60 <GameCore::Definition::ResolveReferences_DistrictReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> const&)@plt>
    0x220e9ea: mov    rdi,r13
    0x220e9ed: mov    rsi,rbx
    0x220e9f0: mov    rdx,rbp
    0x220e9f3: call   1edef70 <GameCore::Definition::ResolveReferences_DistrictReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> const&)@plt>
    0x220e9f8: mov    rdi,r13
    0x220e9fb: mov    rsi,rbx
    0x220e9fe: mov    rdx,QWORD PTR [rsp+0x48]
    0x220ea03: call   1f47910 <GameCore::Definition::ResolveReferences_DistrictRequiredFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ea08: mov    rdi,r13
    0x220ea0b: mov    rsi,rbx
    0x220ea0e: mov    rdx,QWORD PTR [rsp+0x78]
    0x220ea13: call   1f97120 <GameCore::Definition::ResolveReferences_DistrictStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220ea18: mov    rdi,r13
    0x220ea1b: mov    rsi,rbx
    0x220ea1e: mov    rdx,QWORD PTR [rsp+0x160]
    0x220ea26: call   1f5b3a0 <GameCore::Definition::ResolveReferences_DistrictTradeRouteYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> const&)@plt>
    0x220ea2b: mov    rdi,r13
    0x220ea2e: mov    rsi,rbx
    0x220ea31: mov    rdx,r14
    0x220ea34: call   1f13460 <GameCore::Definition::ResolveReferences_DistrictTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ea39: mov    rdi,r13
    0x220ea3c: mov    rsi,rbx
    0x220ea3f: mov    rbp,rbx
    0x220ea42: mov    rdx,QWORD PTR [rsp+0x40]
    0x220ea47: call   1faa0f0 <GameCore::Definition::ResolveReferences_DistrictValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ea4c: mov    rdi,r13
    0x220ea4f: mov    rsi,r12
    0x220ea52: mov    rdx,r15
    0x220ea55: call   1f07370 <GameCore::Definition::ResolveReferences_District_AdjacencyYieldChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> const&)@plt>
    0x220ea5a: mov    rdi,r13
    0x220ea5d: mov    rbx,QWORD PTR [rsp+0x178]
    0x220ea65: mov    rsi,rbx
    0x220ea68: mov    rdx,rbp
    0x220ea6b: call   1ee9be0 <GameCore::Definition::ResolveReferences_District_CitizenGreatPersonPointDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ea70: mov    rdi,r13
    0x220ea73: mov    rsi,rbx
    0x220ea76: mov    r12,QWORD PTR [rsp+0x68]
    0x220ea7b: mov    rdx,r12
    0x220ea7e: call   1f98360 <GameCore::Definition::ResolveReferences_District_CitizenGreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220ea83: mov    rdi,r13
    0x220ea86: mov    rbx,QWORD PTR [rsp+0x170]
    0x220ea8e: mov    rsi,rbx
    0x220ea91: mov    rdx,rbp
    0x220ea94: call   1e07b60 <GameCore::Definition::ResolveReferences_District_CitizenYieldChangeDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ea99: mov    rdi,r13
    0x220ea9c: mov    rsi,rbx
    0x220ea9f: mov    r14,QWORD PTR [rsp+0x10]
    0x220eaa4: mov    rdx,r14
    0x220eaa7: call   1e84270 <GameCore::Definition::ResolveReferences_District_CitizenYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eaac: mov    rdi,r13
    0x220eaaf: mov    rbx,QWORD PTR [rsp+0x168]
    0x220eab7: mov    rsi,rbx
    0x220eaba: mov    rdx,rbp
    0x220eabd: call   1e195e0 <GameCore::Definition::ResolveReferences_District_GreatPersonPointDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eac2: mov    rdi,r13
    0x220eac5: mov    rsi,rbx
    0x220eac8: mov    rdx,r12
    0x220eacb: call   1ee81c0 <GameCore::Definition::ResolveReferences_District_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220ead0: mov    rdi,r13
    0x220ead3: mov    rbx,QWORD PTR [rsp+0x160]
    0x220eadb: mov    rsi,rbx
    0x220eade: mov    rdx,rbp
    0x220eae1: call   1f85ae0 <GameCore::Definition::ResolveReferences_District_TradeRouteYieldDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eae6: mov    rdi,r13
    0x220eae9: mov    rsi,rbx
    0x220eaec: mov    rdx,r14
    0x220eaef: call   1e60350 <GameCore::Definition::ResolveReferences_District_TradeRouteYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eaf4: mov    rdi,r13
    0x220eaf7: mov    rbx,QWORD PTR [rsp+0x158]
    0x220eaff: mov    rsi,rbx
    0x220eb02: mov    rdx,rbp
    0x220eb05: call   1ed13e0 <GameCore::Definition::ResolveReferences_DistrictReplaceBaseDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eb0a: mov    rdi,r13
    0x220eb0d: mov    rsi,rbx
    0x220eb10: mov    rdx,rbp
    0x220eb13: call   1f26510 <GameCore::Definition::ResolveReferences_DistrictReplaceReplacementDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eb18: mov    rdi,r13
    0x220eb1b: mov    rbp,QWORD PTR [rsp+0x150]
    0x220eb23: mov    rsi,rbp
    0x220eb26: mov    r14,QWORD PTR [rsp+0x308]
    0x220eb2e: mov    rdx,r14
    0x220eb31: call   1e1fd30 <GameCore::Definition::ResolveReferences_EmergencyAllianceEffects(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> const&)@plt>
    0x220eb36: mov    rdi,r13
    0x220eb39: mov    rsi,rbp
    0x220eb3c: mov    rdx,QWORD PTR [rsp+0x660]
    0x220eb44: call   1f94750 <GameCore::Definition::ResolveReferences_EmergencyAllianceEmergencyTextBlock(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> const&)@plt>
    0x220eb49: mov    rdi,r13
    0x220eb4c: mov    rsi,rbp
    0x220eb4f: mov    rdx,QWORD PTR [rsp+0x670]
    0x220eb57: call   1e66d20 <GameCore::Definition::ResolveReferences_EmergencyAllianceGoalTextBlock(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> const&)@plt>
    0x220eb5c: mov    rdi,r13
    0x220eb5f: mov    rsi,rbp
    0x220eb62: mov    rdx,QWORD PTR [rsp+0x668]
    0x220eb6a: call   1f175f0 <GameCore::Definition::ResolveReferences_EmergencyAllianceRewards(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> const&)@plt>
    0x220eb6f: mov    rdi,r13
    0x220eb72: mov    rbx,QWORD PTR [rsp+0x310]
    0x220eb7a: mov    rsi,rbx
    0x220eb7d: mov    rdx,QWORD PTR [rsp+0xe8]
    0x220eb85: call   1fb09b0 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> const&)@plt>
    0x220eb8a: mov    rdi,r13
    0x220eb8d: mov    rsi,rbx
    0x220eb90: mov    rdx,rbp
    0x220eb93: call   1f05bf0 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2EmergencyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220eb98: mov    rdi,r13
    0x220eb9b: mov    rsi,rbx
    0x220eb9e: mov    rdx,QWORD PTR [rsp+0x2f8]
    0x220eba6: call   1e51f00 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2ScoreSources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> const&)@plt>
    0x220ebab: mov    rdi,r13
    0x220ebae: mov    rsi,r14
    0x220ebb1: mov    rdx,rbp
    0x220ebb4: call   1ef0d70 <GameCore::Definition::ResolveReferences_EmergencyBuffEmergencyRef(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220ebb9: mov    rdi,r13
    0x220ebbc: mov    rbx,QWORD PTR [rsp+0x20]
    0x220ebc1: mov    rsi,rbx
    0x220ebc4: mov    rdx,QWORD PTR [rsp+0xc8]
    0x220ebcc: call   1e12a90 <GameCore::Definition::ResolveReferences_EraBonusMinorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> const&)@plt>
    0x220ebd1: mov    rdi,r13
    0x220ebd4: mov    rsi,rbx
    0x220ebd7: mov    r14,QWORD PTR [rsp+0x18]
    0x220ebdc: mov    rdx,r14
    0x220ebdf: call   1ea2560 <GameCore::Definition::ResolveReferences_EraCivicCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ebe4: mov    rdi,r13
    0x220ebe7: mov    rsi,rbx
    0x220ebea: mov    rdx,QWORD PTR [rsp+0x118]
    0x220ebf2: call   1f903b0 <GameCore::Definition::ResolveReferences_EraMajorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> const&)@plt>
    0x220ebf7: mov    rdi,r13
    0x220ebfa: mov    rsi,rbx
    0x220ebfd: mov    rdx,QWORD PTR [rsp+0x78]
    0x220ec02: call   1e8a7a0 <GameCore::Definition::ResolveReferences_EraStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220ec07: mov    rdi,r13
    0x220ec0a: mov    rsi,rbx
    0x220ec0d: mov    rdx,QWORD PTR [rsp+0x250]
    0x220ec15: call   1fb6c20 <GameCore::Definition::ResolveReferences_EraStartingCivicBoostedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> const&)@plt>
    0x220ec1a: mov    rdi,r13
    0x220ec1d: mov    rsi,rbx
    0x220ec20: mov    rdx,QWORD PTR [rsp+0xb0]
    0x220ec28: call   1f29f40 <GameCore::Definition::ResolveReferences_EraStartingCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> const&)@plt>
    0x220ec2d: mov    rdi,r13
    0x220ec30: mov    rsi,rbx
    0x220ec33: mov    rdx,QWORD PTR [rsp+0x2d8]
    0x220ec3b: call   1e73890 <GameCore::Definition::ResolveReferences_EraStartingEraCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> const&)@plt>
    0x220ec40: mov    rdi,r13
    0x220ec43: mov    rsi,rbx
    0x220ec46: mov    rdx,QWORD PTR [rsp+0xa8]
    0x220ec4e: call   1f14380 <GameCore::Definition::ResolveReferences_EraStartingGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> const&)@plt>
    0x220ec53: mov    rdi,r13
    0x220ec56: mov    rsi,rbx
    0x220ec59: mov    rdx,QWORD PTR [rsp+0x258]
    0x220ec61: call   1e35f60 <GameCore::Definition::ResolveReferences_EraStartingTechnologyBoostedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> const&)@plt>
    0x220ec66: mov    rdi,r13
    0x220ec69: mov    rsi,rbx
    0x220ec6c: mov    rdx,QWORD PTR [rsp+0x8]
    0x220ec71: call   1ece620 <GameCore::Definition::ResolveReferences_EraTechCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220ec76: mov    rdi,r13
    0x220ec79: mov    rsi,QWORD PTR [rsp+0x658]
    0x220ec81: mov    rbx,QWORD PTR [rsp+0x58]
    0x220ec86: mov    rdx,rbx
    0x220ec89: call   1f354d0 <GameCore::Definition::ResolveReferences_ExcludedAdjacencyTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ec8e: mov    rdi,r13
    0x220ec91: mov    rsi,QWORD PTR [rsp+0x2f0]
    0x220ec99: mov    rdx,rbx
    0x220ec9c: call   1f8e380 <GameCore::Definition::ResolveReferences_ExcludedDistrictTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220eca1: mov    rdi,r13
    0x220eca4: mov    rsi,QWORD PTR [rsp+0x180]
    0x220ecac: mov    rdx,rbx
    0x220ecaf: call   1e80690 <GameCore::Definition::ResolveReferences_ExcludedGreatPersonClassTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ecb4: mov    rdi,r13
    0x220ecb7: mov    rbx,QWORD PTR [rsp+0x320]
    0x220ecbf: mov    rsi,rbx
    0x220ecc2: mov    rbp,QWORD PTR [rsp+0xb8]
    0x220ecca: mov    rdx,rbp
    0x220eccd: call   1eef4d0 <GameCore::Definition::ResolveReferences_ExclusiveAgendaAgendaOneReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ecd2: mov    rdi,r13
    0x220ecd5: mov    rsi,rbx
    0x220ecd8: mov    rdx,rbp
    0x220ecdb: call   1e055d0 <GameCore::Definition::ResolveReferences_ExclusiveAgendaAgendaTwoReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ece0: mov    rdi,r13
    0x220ece3: mov    rbx,QWORD PTR [rsp+0x48]
    0x220ece8: mov    rsi,rbx
    0x220eceb: mov    rdx,r14
    0x220ecee: call   1f9b700 <GameCore::Definition::ResolveReferences_FeatureAddCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ecf3: mov    rdi,r13
    0x220ecf6: mov    rsi,rbx
    0x220ecf9: mov    rdx,rbx
    0x220ecfc: call   1f82970 <GameCore::Definition::ResolveReferences_FeatureAdjacentFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ed01: mov    rdi,r13
    0x220ed04: mov    rsi,rbx
    0x220ed07: mov    rbp,QWORD PTR [rsp+0x40]
    0x220ed0c: mov    rdx,rbp
    0x220ed0f: call   1fae600 <GameCore::Definition::ResolveReferences_FeatureAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed14: mov    rdi,r13
    0x220ed17: mov    rsi,rbx
    0x220ed1a: mov    r12,QWORD PTR [rsp+0x328]
    0x220ed22: mov    rdx,r12
    0x220ed25: call   1f316d0 <GameCore::Definition::ResolveReferences_FeatureAdjacentYields(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> const&)@plt>
    0x220ed2a: mov    rdi,r13
    0x220ed2d: mov    rsi,rbx
    0x220ed30: mov    rdx,QWORD PTR [rsp+0x188]
    0x220ed38: call   1e80fe0 <GameCore::Definition::ResolveReferences_FeatureFeatureRemoveCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> const&)@plt>
    0x220ed3d: mov    rdi,r13
    0x220ed40: mov    rsi,rbx
    0x220ed43: mov    rdx,rbp
    0x220ed46: call   1edc420 <GameCore::Definition::ResolveReferences_FeatureNotAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed4b: mov    rdi,r13
    0x220ed4e: mov    rsi,rbx
    0x220ed51: mov    rdx,rbx
    0x220ed54: call   1f0a0b0 <GameCore::Definition::ResolveReferences_FeatureNotNearFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ed59: mov    rdi,r13
    0x220ed5c: mov    rsi,rbx
    0x220ed5f: mov    rdx,QWORD PTR [rsp+0x8]
    0x220ed64: call   1fa39e0 <GameCore::Definition::ResolveReferences_FeatureRemoveTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220ed69: mov    rdi,r13
    0x220ed6c: mov    rsi,rbx
    0x220ed6f: mov    rdx,QWORD PTR [rsp+0x120]
    0x220ed77: call   1f9d440 <GameCore::Definition::ResolveReferences_FeatureStartBiasFeatureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> const&)@plt>
    0x220ed7c: mov    rdi,r13
    0x220ed7f: mov    rsi,rbx
    0x220ed82: mov    rdx,QWORD PTR [rsp+0x650]
    0x220ed8a: call   1e07e90 <GameCore::Definition::ResolveReferences_FeatureUnitMovements(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> const&)@plt>
    0x220ed8f: mov    rdi,r13
    0x220ed92: mov    rsi,rbx
    0x220ed95: mov    rdx,rbp
    0x220ed98: call   1e9fdb0 <GameCore::Definition::ResolveReferences_FeatureValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed9d: mov    rdi,r13
    0x220eda0: mov    rsi,rbx
    0x220eda3: mov    r14,rbx
    0x220eda6: mov    rbp,QWORD PTR [rsp+0x348]
    0x220edae: mov    rdx,rbp
    0x220edb1: call   1f721a0 <GameCore::Definition::ResolveReferences_FeatureYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> const&)@plt>
    0x220edb6: mov    rdi,r13
    0x220edb9: mov    rsi,r12
    0x220edbc: mov    r12,QWORD PTR [rsp+0x10]
    0x220edc1: mov    rdx,r12
    0x220edc4: call   1f708a0 <GameCore::Definition::ResolveReferences_Feature_AdjacentYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220edc9: mov    rdi,r13
    0x220edcc: mov    rbx,QWORD PTR [rsp+0x188]
    0x220edd4: mov    rsi,rbx
    0x220edd7: mov    rdx,r14
    0x220edda: call   1e747e0 <GameCore::Definition::ResolveReferences_Feature_RemoveFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220eddf: mov    rdi,r13
    0x220ede2: mov    rsi,rbx
    0x220ede5: mov    rdx,r12
    0x220ede8: call   1e47b70 <GameCore::Definition::ResolveReferences_Feature_RemoveYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eded: mov    rdi,r13
    0x220edf0: mov    rsi,rbp
    0x220edf3: mov    rdx,r12
    0x220edf6: call   1eb5a60 <GameCore::Definition::ResolveReferences_Feature_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220edfb: mov    rdi,r13
    0x220edfe: mov    r14,QWORD PTR [rsp+0x368]
    0x220ee06: mov    rsi,r14
    0x220ee09: mov    rbp,QWORD PTR [rsp+0x350]
    0x220ee11: mov    rdx,rbp
    0x220ee14: call   1e91aa0 <GameCore::Definition::ResolveReferences_GameSpeedGameSpeedScalingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> const&)@plt>
    0x220ee19: mov    rdi,r13
    0x220ee1c: mov    rsi,r14
    0x220ee1f: mov    rbx,QWORD PTR [rsp+0x358]
    0x220ee27: mov    rdx,rbx
    0x220ee2a: call   1f68460 <GameCore::Definition::ResolveReferences_GameSpeedGameSpeedTurnCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> const&)@plt>
    0x220ee2f: mov    rdi,r13
    0x220ee32: mov    rsi,rbp
    0x220ee35: mov    rdx,QWORD PTR [rsp+0x648]
    0x220ee3d: call   1ea5fe0 <GameCore::Definition::ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> const&)@plt>
    0x220ee42: mov    rdi,r13
    0x220ee45: mov    rsi,rbx
    0x220ee48: mov    rdx,r14
    0x220ee4b: call   1e1adb0 <GameCore::Definition::ResolveReferences_GameSpeed_TurnGameSpeedReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&)@plt>
    0x220ee50: mov    rdi,r13
    0x220ee53: mov    rbx,QWORD PTR [rsp+0x360]
    0x220ee5b: mov    rsi,rbx
    0x220ee5e: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ee63: call   1ec7ba0 <GameCore::Definition::ResolveReferences_GoodyHutImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220ee68: mov    rdi,r13
    0x220ee6b: mov    rsi,rbx
    0x220ee6e: mov    rdx,QWORD PTR [rsp+0x640]
    0x220ee76: call   1f54030 <GameCore::Definition::ResolveReferences_GoodyHutSubTypeGoodyHutCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> const&)@plt>
    0x220ee7b: mov    rdi,r13
    0x220ee7e: mov    rbx,QWORD PTR [rsp+0xe0]
    0x220ee86: mov    rsi,rbx
    0x220ee89: mov    rbp,QWORD PTR [rsp+0x340]
    0x220ee91: mov    rdx,rbp
    0x220ee94: call   1e1d8c0 <GameCore::Definition::ResolveReferences_GovernmentGovernmentSlotsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> const&)@plt>
    0x220ee99: mov    rdi,r13
    0x220ee9c: mov    rsi,rbx
    0x220ee9f: mov    rdx,QWORD PTR [rsp+0x90]
    0x220eea7: call   1e83530 <GameCore::Definition::ResolveReferences_GovernmentPolicyToUnlockReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220eeac: mov    rdi,r13
    0x220eeaf: mov    rsi,rbx
    0x220eeb2: mov    rdx,QWORD PTR [rsp+0x18]
    0x220eeb7: call   1ebbf20 <GameCore::Definition::ResolveReferences_GovernmentPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220eebc: mov    rdi,r13
    0x220eebf: mov    rsi,rbx
    0x220eec2: mov    rdx,QWORD PTR [rsp+0xa8]
    0x220eeca: call   1ee1830 <GameCore::Definition::ResolveReferences_GovernmentStartingGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> const&)@plt>
    0x220eecf: mov    rdi,r13
    0x220eed2: mov    rsi,rbp
    0x220eed5: mov    rdx,rbx
    0x220eed8: call   1e60620 <GameCore::Definition::ResolveReferences_Government_SlotCountGovernmentReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220eedd: mov    rdi,r13
    0x220eee0: mov    rsi,rbp
    0x220eee3: mov    rdx,QWORD PTR [rsp+0x198]
    0x220eeeb: call   1ef81f0 <GameCore::Definition::ResolveReferences_Government_SlotCountSlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&)@plt>
    0x220eef0: mov    rdi,r13
    0x220eef3: mov    rsi,QWORD PTR [rsp+0x2e8]
    0x220eefb: mov    rdx,rbx
    0x220eefe: call   1f63cf0 <GameCore::Definition::ResolveReferences_GovernmentTierGovernmentsOfTier(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220ef03: mov    rdi,r13
    0x220ef06: mov    rbx,QWORD PTR [rsp+0x190]
    0x220ef0e: mov    rsi,rbx
    0x220ef11: mov    rbp,QWORD PTR [rsp+0x330]
    0x220ef19: mov    rdx,rbp
    0x220ef1c: call   1efe550 <GameCore::Definition::ResolveReferences_GovernorPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef21: mov    rdi,r13
    0x220ef24: mov    rsi,rbx
    0x220ef27: mov    rdx,QWORD PTR [rsp+0x290]
    0x220ef2f: call   1e98ab0 <GameCore::Definition::ResolveReferences_GovernorSecretSocietyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> const&)@plt>
    0x220ef34: mov    rdi,r13
    0x220ef37: mov    rsi,rbp
    0x220ef3a: mov    rdx,rbx
    0x220ef3d: mov    r14,rbx
    0x220ef40: call   1ecbc60 <GameCore::Definition::ResolveReferences_GovernorPromotionGovernorCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220ef45: mov    rdi,r13
    0x220ef48: mov    rsi,rbp
    0x220ef4b: mov    rdx,rbp
    0x220ef4e: call   1e68b20 <GameCore::Definition::ResolveReferences_GovernorPromotionPrereqGovernorPromotions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef53: mov    rdi,r13
    0x220ef56: mov    rsi,QWORD PTR [rsp+0x638]
    0x220ef5e: mov    rdx,QWORD PTR [rsp+0x20]
    0x220ef63: call   1e87890 <GameCore::Definition::ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220ef68: mov    rdi,r13
    0x220ef6b: mov    rsi,QWORD PTR [rsp+0x630]
    0x220ef73: mov    rdx,rbp
    0x220ef76: call   1e33380 <GameCore::Definition::ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef7b: mov    rdi,r13
    0x220ef7e: mov    rbx,QWORD PTR [rsp+0x338]
    0x220ef86: mov    rsi,rbx
    0x220ef89: mov    rbp,r14
    0x220ef8c: mov    rdx,rbp
    0x220ef8f: call   1f9b4a0 <GameCore::Definition::ResolveReferences_GovernorReplaceBaseGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220ef94: mov    rdi,r13
    0x220ef97: mov    rsi,rbx
    0x220ef9a: mov    rdx,rbp
    0x220ef9d: call   1e77220 <GameCore::Definition::ResolveReferences_GovernorReplaceReplacementGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220efa2: mov    rdi,r13
    0x220efa5: mov    r14,QWORD PTR [rsp+0x68]
    0x220efaa: mov    rsi,r14
    0x220efad: mov    rbp,QWORD PTR [rsp+0x30]
    0x220efb2: mov    rdx,rbp
    0x220efb5: call   1f39e40 <GameCore::Definition::ResolveReferences_GreatPersonClassDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220efba: mov    rdi,r13
    0x220efbd: mov    rsi,r14
    0x220efc0: mov    rdx,QWORD PTR [rsp+0x180]
    0x220efc8: call   1e59090 <GameCore::Definition::ResolveReferences_GreatPersonClassExclusionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> const&)@plt>
    0x220efcd: mov    rdi,r13
    0x220efd0: mov    rsi,r14
    0x220efd3: mov    rdx,QWORD PTR [rsp+0x70]
    0x220efd8: call   1f748e0 <GameCore::Definition::ResolveReferences_GreatPersonClassPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220efdd: mov    rdi,r13
    0x220efe0: mov    rsi,r14
    0x220efe3: mov    rdx,QWORD PTR [rsp+0x38]
    0x220efe8: call   1e793c0 <GameCore::Definition::ResolveReferences_GreatPersonClassUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220efed: mov    rdi,r13
    0x220eff0: mov    rbx,QWORD PTR [rsp+0x1a0]
    0x220eff8: mov    rsi,rbx
    0x220effb: mov    rdx,QWORD PTR [rsp+0xd0]
    0x220f003: call   1f11c30 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f008: mov    rdi,r13
    0x220f00b: mov    rsi,rbx
    0x220f00e: mov    rdx,rbp
    0x220f011: call   1f7a650 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f016: mov    rdi,r13
    0x220f019: mov    rsi,rbx
    0x220f01c: mov    r12,QWORD PTR [rsp+0x50]
    0x220f021: mov    rdx,r12
    0x220f024: call   1e2d2d0 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f029: mov    rdi,r13
    0x220f02c: mov    rsi,rbx
    0x220f02f: mov    rdx,QWORD PTR [rsp+0x48]
    0x220f034: call   1e67210 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f039: mov    rdi,r13
    0x220f03c: mov    rsi,rbx
    0x220f03f: mov    rbp,QWORD PTR [rsp+0x20]
    0x220f044: mov    rdx,rbp
    0x220f047: call   1f42c10 <GameCore::Definition::ResolveReferences_GreatPersonIndividualEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f04c: mov    rdi,r13
    0x220f04f: mov    rsi,rbx
    0x220f052: mov    rdx,r14
    0x220f055: call   1e2f090 <GameCore::Definition::ResolveReferences_GreatPersonIndividualGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f05a: mov    rdi,r13
    0x220f05d: mov    rsi,rbx
    0x220f060: mov    r14,rbx
    0x220f063: mov    rbx,QWORD PTR [rsp+0x370]
    0x220f06b: mov    rdx,rbx
    0x220f06e: call   1e8dc70 <GameCore::Definition::ResolveReferences_GreatPersonIndividualGreatWorkCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> const&)@plt>
    0x220f073: mov    rdi,r13
    0x220f076: mov    rsi,rbx
    0x220f079: mov    rdx,r12
    0x220f07c: call   1e34440 <GameCore::Definition::ResolveReferences_GreatWorkBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f081: mov    rdi,r13
    0x220f084: mov    rsi,rbx
    0x220f087: mov    rdx,rbp
    0x220f08a: call   1f5b1c0 <GameCore::Definition::ResolveReferences_GreatWorkEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f08f: mov    rdi,r13
    0x220f092: mov    rsi,rbx
    0x220f095: mov    rdx,r14
    0x220f098: call   1f98750 <GameCore::Definition::ResolveReferences_GreatWorkGreatPersonReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&)@plt>
    0x220f09d: mov    rdi,r13
    0x220f0a0: mov    rsi,rbx
    0x220f0a3: mov    r14,QWORD PTR [rsp+0xd0]
    0x220f0ab: mov    rdx,r14
    0x220f0ae: call   1e5f2a0 <GameCore::Definition::ResolveReferences_GreatWorkGreatWorkObjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f0b3: mov    rdi,r13
    0x220f0b6: mov    rsi,rbx
    0x220f0b9: mov    rbp,QWORD PTR [rsp+0x388]
    0x220f0c1: mov    rdx,rbp
    0x220f0c4: call   1e6ea50 <GameCore::Definition::ResolveReferences_GreatWorkYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> const&)@plt>
    0x220f0c9: mov    rdi,r13
    0x220f0cc: mov    rbx,QWORD PTR [rsp+0x398]
    0x220f0d4: mov    rsi,rbx
    0x220f0d7: mov    rdx,r14
    0x220f0da: call   1e44180 <GameCore::Definition::ResolveReferences_GreatWork_ValidSubTypeObjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f0df: mov    rdi,r13
    0x220f0e2: mov    rsi,rbx
    0x220f0e5: mov    rdx,QWORD PTR [rsp+0x628]
    0x220f0ed: call   1f65650 <GameCore::Definition::ResolveReferences_GreatWork_ValidSubTypeSlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> const&)@plt>
    0x220f0f2: mov    rdi,r13
    0x220f0f5: mov    rsi,rbp
    0x220f0f8: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f0fd: call   1f0b6a0 <GameCore::Definition::ResolveReferences_GreatWork_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f102: mov    rdi,r13
    0x220f105: mov    rsi,r14
    0x220f108: mov    rdx,r12
    0x220f10b: call   1f8abb0 <GameCore::Definition::ResolveReferences_GreatWorkObjectTypeBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f110: mov    rdi,r13
    0x220f113: mov    rsi,r14
    0x220f116: mov    rdx,QWORD PTR [rsp+0x70]
    0x220f11b: call   1f24190 <GameCore::Definition::ResolveReferences_GreatWorkObjectTypePseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220f120: mov    rdi,r13
    0x220f123: mov    rbx,QWORD PTR [rsp+0x380]
    0x220f12b: mov    rsi,rbx
    0x220f12e: mov    rdx,QWORD PTR [rsp+0x20]
    0x220f133: call   1f20640 <GameCore::Definition::ResolveReferences_HeroClassDiscoveryMinEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f138: mov    rdi,r13
    0x220f13b: mov    rsi,rbx
    0x220f13e: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f143: call   1e39ab0 <GameCore::Definition::ResolveReferences_HeroClassUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f148: mov    rdi,r13
    0x220f14b: mov    rsi,QWORD PTR [rsp+0x620]
    0x220f153: mov    rdx,rbx
    0x220f156: call   1fa9480 <GameCore::Definition::ResolveReferences_HeroClassProgressionHeroClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&)@plt>
    0x220f15b: mov    rdi,r13
    0x220f15e: mov    rbp,QWORD PTR [rsp+0x390]
    0x220f166: mov    rsi,rbp
    0x220f169: mov    rdx,rbx
    0x220f16c: call   1e8d020 <GameCore::Definition::ResolveReferences_HeroClassUnitCommandHeroClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&)@plt>
    0x220f171: mov    rdi,r13
    0x220f174: mov    rsi,rbp
    0x220f177: mov    rdx,QWORD PTR [rsp+0x2a8]
    0x220f17f: call   1e5a2a0 <GameCore::Definition::ResolveReferences_HeroClassUnitCommandUnitCommandReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> const&)@plt>
    0x220f184: mov    rdi,r13
    0x220f187: mov    rbp,QWORD PTR [rsp+0x60]
    0x220f18c: mov    rsi,rbp
    0x220f18f: mov    rax,QWORD PTR [rsp+0x1b0]
    0x220f197: mov    rdx,rax
    0x220f19a: call   1eefc40 <GameCore::Definition::ResolveReferences_ImprovementAdjacencyYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> const&)@plt>
    0x220f19f: mov    rdi,r13
    0x220f1a2: mov    rsi,rbp
    0x220f1a5: mov    rdx,QWORD PTR [rsp+0x1a8]
    0x220f1ad: call   1efe320 <GameCore::Definition::ResolveReferences_ImprovementBonusYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> const&)@plt>
    0x220f1b2: mov    rdi,r13
    0x220f1b5: mov    rsi,rbp
    0x220f1b8: mov    rdx,QWORD PTR [rsp+0x1d8]
    0x220f1c0: call   1dffea0 <GameCore::Definition::ResolveReferences_ImprovementInvalidAdjacentFeature(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> const&)@plt>
    0x220f1c5: mov    rdi,r13
    0x220f1c8: mov    rsi,rbp
    0x220f1cb: mov    r14,QWORD PTR [rsp+0x18]
    0x220f1d0: mov    rdx,r14
    0x220f1d3: call   1e4c720 <GameCore::Definition::ResolveReferences_ImprovementPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f1d8: mov    rdi,r13
    0x220f1db: mov    rsi,rbp
    0x220f1de: mov    rdx,QWORD PTR [rsp+0x8]
    0x220f1e3: call   1f9db40 <GameCore::Definition::ResolveReferences_ImprovementPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f1e8: mov    rdi,r13
    0x220f1eb: mov    rsi,rbp
    0x220f1ee: mov    rdx,QWORD PTR [rsp+0x88]
    0x220f1f6: call   1f97f20 <GameCore::Definition::ResolveReferences_ImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220f1fb: mov    rdi,r13
    0x220f1fe: mov    rsi,rbp
    0x220f201: mov    rdx,QWORD PTR [rsp+0x58]
    0x220f206: call   1ee80a0 <GameCore::Definition::ResolveReferences_ImprovementTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220f20b: mov    rdi,r13
    0x220f20e: mov    rsi,rbp
    0x220f211: mov    rdx,QWORD PTR [rsp+0x100]
    0x220f219: call   1f36190 <GameCore::Definition::ResolveReferences_ImprovementValidAdjacentResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> const&)@plt>
    0x220f21e: mov    rdi,r13
    0x220f221: mov    rsi,rbp
    0x220f224: mov    rdx,QWORD PTR [rsp+0x108]
    0x220f22c: call   1eb2180 <GameCore::Definition::ResolveReferences_ImprovementValidAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> const&)@plt>
    0x220f231: mov    rdi,r13
    0x220f234: mov    rsi,rbp
    0x220f237: mov    rax,QWORD PTR [rsp+0x1b8]
    0x220f23f: mov    rdx,rax
    0x220f242: call   1e30790 <GameCore::Definition::ResolveReferences_ImprovementValidBuildUnits(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> const&)@plt>
    0x220f247: mov    rdi,r13
    0x220f24a: mov    rsi,rbp
    0x220f24d: mov    rdx,QWORD PTR [rsp+0x48]
    0x220f252: call   1f53a40 <GameCore::Definition::ResolveReferences_ImprovementValidFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f257: mov    rdi,r13
    0x220f25a: mov    rsi,rbp
    0x220f25d: mov    rdx,QWORD PTR [rsp+0x110]
    0x220f265: call   1e5adc0 <GameCore::Definition::ResolveReferences_ImprovementValidResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> const&)@plt>
    0x220f26a: mov    rdi,r13
    0x220f26d: mov    rsi,rbp
    0x220f270: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f275: call   1e678b0 <GameCore::Definition::ResolveReferences_ImprovementValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f27a: mov    rdi,r13
    0x220f27d: mov    rsi,rbp
    0x220f280: mov    rdx,QWORD PTR [rsp+0x1e8]
    0x220f288: call   1eeebb0 <GameCore::Definition::ResolveReferences_ImprovementYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> const&)@plt>
    0x220f28d: mov    rdi,r13
    0x220f290: mov    rsi,rbp
    0x220f293: mov    r12,QWORD PTR [rsp+0x10]
    0x220f298: mov    rdx,r12
    0x220f29b: call   1efce90 <GameCore::Definition::ResolveReferences_ImprovementYieldFromAppealReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f2a0: mov    rdi,r13
    0x220f2a3: mov    rsi,QWORD PTR [rsp+0x1b0]
    0x220f2ab: mov    rdx,r15
    0x220f2ae: call   1f28960 <GameCore::Definition::ResolveReferences_Improvement_AdjacencyYieldChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> const&)@plt>
    0x220f2b3: mov    rdi,r13
    0x220f2b6: mov    rbx,QWORD PTR [rsp+0x1a8]
    0x220f2be: mov    rsi,rbx
    0x220f2c1: mov    rdx,rbp
    0x220f2c4: call   1eaf7f0 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f2c9: mov    rdi,r13
    0x220f2cc: mov    rsi,rbx
    0x220f2cf: mov    rdx,r14
    0x220f2d2: call   1f00340 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f2d7: mov    rdi,r13
    0x220f2da: mov    rsi,rbx
    0x220f2dd: mov    rdx,QWORD PTR [rsp+0x8]
    0x220f2e2: call   1ef5b40 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f2e7: mov    rdi,r13
    0x220f2ea: mov    rsi,rbx
    0x220f2ed: mov    rdx,r12
    0x220f2f0: call   1e48520 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f2f5: mov    rdi,r13
    0x220f2f8: mov    rbx,QWORD PTR [rsp+0x1d8]
    0x220f300: mov    rsi,rbx
    0x220f303: mov    r12,QWORD PTR [rsp+0x48]
    0x220f308: mov    rdx,r12
    0x220f30b: call   1e34990 <GameCore::Definition::ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f310: mov    rdi,r13
    0x220f313: mov    rsi,rbx
    0x220f316: mov    rdx,rbp
    0x220f319: call   1f0e090 <GameCore::Definition::ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f31e: mov    rdi,r13
    0x220f321: mov    rbx,QWORD PTR [rsp+0x88]
    0x220f329: mov    rsi,rbx
    0x220f32c: mov    rdx,rbp
    0x220f32f: call   1e0ac90 <GameCore::Definition::ResolveReferences_Improvement_TourismImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f334: mov    rdi,r13
    0x220f337: mov    rsi,rbx
    0x220f33a: mov    rdx,r14
    0x220f33d: call   1e2aab0 <GameCore::Definition::ResolveReferences_Improvement_TourismPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f342: mov    rdi,r13
    0x220f345: mov    rsi,rbx
    0x220f348: mov    r14,QWORD PTR [rsp+0x8]
    0x220f34d: mov    rdx,r14
    0x220f350: call   1f35c90 <GameCore::Definition::ResolveReferences_Improvement_TourismPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f355: mov    rdi,r13
    0x220f358: mov    rbx,QWORD PTR [rsp+0x100]
    0x220f360: mov    rsi,rbx
    0x220f363: mov    rdx,rbp
    0x220f366: call   1e9c070 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f36b: mov    rdi,r13
    0x220f36e: mov    rsi,rbx
    0x220f371: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f376: call   1efce10 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f37b: mov    rdi,r13
    0x220f37e: mov    rbx,QWORD PTR [rsp+0x108]
    0x220f386: mov    rsi,rbx
    0x220f389: mov    rdx,rbp
    0x220f38c: call   1e43e60 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f391: mov    rdi,r13
    0x220f394: mov    rsi,rbx
    0x220f397: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f39c: call   1f038f0 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f3a1: mov    rdi,r13
    0x220f3a4: mov    rsi,QWORD PTR [rsp+0x1b8]
    0x220f3ac: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f3b1: call   1f66ae0 <GameCore::Definition::ResolveReferences_Improvement_ValidBuildUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f3b6: mov    rdi,r13
    0x220f3b9: mov    rbx,QWORD PTR [rsp+0x3d8]
    0x220f3c1: mov    rsi,rbx
    0x220f3c4: mov    rdx,r12
    0x220f3c7: call   1e02370 <GameCore::Definition::ResolveReferences_Improvement_ValidFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f3cc: mov    rdi,r13
    0x220f3cf: mov    rsi,rbx
    0x220f3d2: mov    r12,QWORD PTR [rsp+0x18]
    0x220f3d7: mov    rdx,r12
    0x220f3da: call   1e7f5e0 <GameCore::Definition::ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f3df: mov    rdi,r13
    0x220f3e2: mov    rsi,rbx
    0x220f3e5: mov    rdx,r14
    0x220f3e8: call   1e32be0 <GameCore::Definition::ResolveReferences_Improvement_ValidFeaturePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f3ed: mov    rdi,r13
    0x220f3f0: mov    rbx,QWORD PTR [rsp+0x110]
    0x220f3f8: mov    rsi,rbx
    0x220f3fb: mov    rdx,rbp
    0x220f3fe: call   1ed18d0 <GameCore::Definition::ResolveReferences_Improvement_ValidResourceImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f403: mov    rdi,r13
    0x220f406: mov    rsi,rbx
    0x220f409: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f40e: call   1e1e030 <GameCore::Definition::ResolveReferences_Improvement_ValidResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f413: mov    rdi,r13
    0x220f416: mov    rbx,QWORD PTR [rsp+0x1f0]
    0x220f41e: mov    rsi,rbx
    0x220f421: mov    rdx,rbp
    0x220f424: call   1e3baa0 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f429: mov    rdi,r13
    0x220f42c: mov    rsi,rbx
    0x220f42f: mov    rdx,r12
    0x220f432: call   1f60180 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f437: mov    rdi,r13
    0x220f43a: mov    rsi,rbx
    0x220f43d: mov    rdx,r14
    0x220f440: call   1f34860 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f445: mov    rdi,r13
    0x220f448: mov    rsi,rbx
    0x220f44b: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f450: call   1eb7a80 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f455: mov    rdi,r13
    0x220f458: mov    rbx,QWORD PTR [rsp+0x1e8]
    0x220f460: mov    rsi,rbx
    0x220f463: mov    rdx,rbp
    0x220f466: call   1fab500 <GameCore::Definition::ResolveReferences_Improvement_YieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f46b: mov    rdi,r13
    0x220f46e: mov    rsi,rbx
    0x220f471: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f476: call   1e201b0 <GameCore::Definition::ResolveReferences_Improvement_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f47b: mov    rdi,r13
    0x220f47e: mov    rbx,QWORD PTR [rsp+0xc0]
    0x220f486: mov    rsi,rbx
    0x220f489: mov    rdx,QWORD PTR [rsp+0x80]
    0x220f491: call   1e37790 <GameCore::Definition::ResolveReferences_LeaderCivilizationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f496: mov    rdi,r13
    0x220f499: mov    rsi,rbx
    0x220f49c: mov    rdx,rbx
    0x220f49f: call   1f70d00 <GameCore::Definition::ResolveReferences_LeaderInheritLeaderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220f4a4: mov    rdi,r13
    0x220f4a7: mov    rsi,rbx
    0x220f4aa: mov    rdx,QWORD PTR [rsp+0x298]
    0x220f4b2: call   1e9c3a0 <GameCore::Definition::ResolveReferences_LeaderPreferredAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> const&)@plt>
    0x220f4b7: mov    rdi,r13
    0x220f4ba: mov    rsi,rbx
    0x220f4bd: mov    rdx,QWORD PTR [rsp+0x2e0]
    0x220f4c5: call   1e6fc00 <GameCore::Definition::ResolveReferences_LeaderReligionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&)@plt>
    0x220f4ca: mov    rdi,r13
    0x220f4cd: mov    rsi,rbx
    0x220f4d0: mov    rdx,QWORD PTR [rsp+0x58]
    0x220f4d5: call   1f50710 <GameCore::Definition::ResolveReferences_LeaderTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220f4da: mov    rdi,r13
    0x220f4dd: mov    rbx,QWORD PTR [rsp+0x118]
    0x220f4e5: mov    rsi,rbx
    0x220f4e8: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220f4f0: call   1e21fe0 <GameCore::Definition::ResolveReferences_MajorStartingUnitDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220f4f5: mov    rdi,r13
    0x220f4f8: mov    rsi,rbx
    0x220f4fb: mov    r12,QWORD PTR [rsp+0x20]
    0x220f500: mov    rdx,r12
    0x220f503: call   1ed39c0 <GameCore::Definition::ResolveReferences_MajorStartingUnitEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f508: mov    rdi,r13
    0x220f50b: mov    rsi,rbx
    0x220f50e: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f513: call   1edb6f0 <GameCore::Definition::ResolveReferences_MajorStartingUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f518: mov    rdi,r13
    0x220f51b: mov    rbx,QWORD PTR [rsp+0x438]
    0x220f523: mov    rsi,rbx
    0x220f526: mov    rbp,QWORD PTR [rsp+0x428]
    0x220f52e: mov    rdx,rbp
    0x220f531: call   1e62220 <GameCore::Definition::ResolveReferences_MapGreatPersonClassesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> const&)@plt>
    0x220f536: mov    rdi,r13
    0x220f539: mov    rsi,rbp
    0x220f53c: mov    r14,QWORD PTR [rsp+0x68]
    0x220f541: mov    rdx,r14
    0x220f544: call   1ead210 <GameCore::Definition::ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f549: mov    rdi,r13
    0x220f54c: mov    rsi,rbp
    0x220f54f: mov    rdx,rbx
    0x220f552: call   1f03c80 <GameCore::Definition::ResolveReferences_Map_GreatPersonClassMapSizeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&)@plt>
    0x220f557: mov    rdi,r13
    0x220f55a: mov    rbx,QWORD PTR [rsp+0x3e8]
    0x220f562: mov    rsi,rbx
    0x220f565: mov    rdx,QWORD PTR [rsp+0x1c0]
    0x220f56d: call   1f4d8e0 <GameCore::Definition::ResolveReferences_MomentCommemorationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> const&)@plt>
    0x220f572: mov    rdi,r13
    0x220f575: mov    rsi,rbx
    0x220f578: mov    rdx,r12
    0x220f57b: call   1f58950 <GameCore::Definition::ResolveReferences_MomentMaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f580: mov    rdi,r13
    0x220f583: mov    rsi,rbx
    0x220f586: mov    rdx,r12
    0x220f589: call   1f12470 <GameCore::Definition::ResolveReferences_MomentMinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f58e: mov    rdi,r13
    0x220f591: mov    rsi,rbx
    0x220f594: mov    rdx,r12
    0x220f597: call   1ea93e0 <GameCore::Definition::ResolveReferences_MomentObsoleteEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f59c: mov    rdi,r13
    0x220f59f: mov    rbx,QWORD PTR [rsp+0x1f8]
    0x220f5a7: mov    rsi,rbx
    0x220f5aa: mov    rbp,QWORD PTR [rsp+0x50]
    0x220f5af: mov    rdx,rbp
    0x220f5b2: call   1e1e810 <GameCore::Definition::ResolveReferences_MutuallyExclusiveBuildingBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f5b7: mov    rdi,r13
    0x220f5ba: mov    rsi,rbx
    0x220f5bd: mov    rdx,rbp
    0x220f5c0: call   1e915e0 <GameCore::Definition::ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f5c5: mov    rdi,r13
    0x220f5c8: mov    rbx,QWORD PTR [rsp+0x200]
    0x220f5d0: mov    rsi,rbx
    0x220f5d3: mov    rbp,QWORD PTR [rsp+0x30]
    0x220f5d8: mov    rdx,rbp
    0x220f5db: call   1e182e0 <GameCore::Definition::ResolveReferences_MutuallyExclusiveDistrictDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f5e0: mov    rdi,r13
    0x220f5e3: mov    rsi,rbx
    0x220f5e6: mov    rdx,rbp
    0x220f5e9: call   1ed4600 <GameCore::Definition::ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f5ee: mov    rdi,r13
    0x220f5f1: mov    rbx,QWORD PTR [rsp+0x420]
    0x220f5f9: mov    rsi,rbx
    0x220f5fc: mov    rbp,QWORD PTR [rsp+0x80]
    0x220f604: mov    rdx,rbp
    0x220f607: call   1ee0d10 <GameCore::Definition::ResolveReferences_NamedDesertDesertCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f60c: mov    rdi,r13
    0x220f60f: mov    rsi,QWORD PTR [rsp+0x618]
    0x220f617: mov    rdx,rbx
    0x220f61a: call   1ed8300 <GameCore::Definition::ResolveReferences_NamedDesertCivilizationNamedDesertReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> const&)@plt>
    0x220f61f: mov    rdi,r13
    0x220f622: mov    rbx,QWORD PTR [rsp+0x418]
    0x220f62a: mov    rsi,rbx
    0x220f62d: mov    rdx,rbp
    0x220f630: call   1e205c0 <GameCore::Definition::ResolveReferences_NamedLakeLakeCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f635: mov    rdi,r13
    0x220f638: mov    rsi,QWORD PTR [rsp+0x610]
    0x220f640: mov    rdx,rbx
    0x220f643: call   1ede3b0 <GameCore::Definition::ResolveReferences_NamedLakeCivilizationNamedLakeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> const&)@plt>
    0x220f648: mov    rdi,r13
    0x220f64b: mov    rbx,QWORD PTR [rsp+0x410]
    0x220f653: mov    rsi,rbx
    0x220f656: mov    rdx,rbp
    0x220f659: call   1ec3aa0 <GameCore::Definition::ResolveReferences_NamedMountainMountainCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f65e: mov    rdi,r13
    0x220f661: mov    rsi,QWORD PTR [rsp+0x608]
    0x220f669: mov    rdx,rbx
    0x220f66c: call   1f40410 <GameCore::Definition::ResolveReferences_NamedMountainCivilizationNamedMountainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> const&)@plt>
    0x220f671: mov    rdi,r13
    0x220f674: mov    rbx,QWORD PTR [rsp+0x408]
    0x220f67c: mov    rsi,rbx
    0x220f67f: mov    rdx,rbp
    0x220f682: call   1f4fc60 <GameCore::Definition::ResolveReferences_NamedOceanOceanCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f687: mov    rdi,r13
    0x220f68a: mov    rsi,QWORD PTR [rsp+0x600]
    0x220f692: mov    rdx,rbx
    0x220f695: call   1e984f0 <GameCore::Definition::ResolveReferences_NamedOceanCivilizationNamedOceanReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> const&)@plt>
    0x220f69a: mov    rdi,r13
    0x220f69d: mov    rbx,QWORD PTR [rsp+0x400]
    0x220f6a5: mov    rsi,rbx
    0x220f6a8: mov    rdx,rbp
    0x220f6ab: call   1fa2c90 <GameCore::Definition::ResolveReferences_NamedRiverRiverCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f6b0: mov    rdi,r13
    0x220f6b3: mov    rsi,QWORD PTR [rsp+0x5f8]
    0x220f6bb: mov    rdx,rbx
    0x220f6be: call   1f9c0e0 <GameCore::Definition::ResolveReferences_NamedRiverCivilizationNamedRiverReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> const&)@plt>
    0x220f6c3: mov    rdi,r13
    0x220f6c6: mov    rbx,QWORD PTR [rsp+0x3f8]
    0x220f6ce: mov    rsi,rbx
    0x220f6d1: mov    rdx,rbp
    0x220f6d4: call   1e37c20 <GameCore::Definition::ResolveReferences_NamedSeaSeaCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f6d9: mov    rdi,r13
    0x220f6dc: mov    rsi,QWORD PTR [rsp+0x5f0]
    0x220f6e4: mov    rdx,rbx
    0x220f6e7: call   1ea7520 <GameCore::Definition::ResolveReferences_NamedSeaCivilizationNamedSeaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> const&)@plt>
    0x220f6ec: mov    rdi,r13
    0x220f6ef: mov    rbx,QWORD PTR [rsp+0x3f0]
    0x220f6f7: mov    rsi,rbx
    0x220f6fa: mov    rdx,rbp
    0x220f6fd: call   1ef2f00 <GameCore::Definition::ResolveReferences_NamedVolcanoVolcanoCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f702: mov    rdi,r13
    0x220f705: mov    rsi,QWORD PTR [rsp+0x5e8]
    0x220f70d: mov    rdx,rbx
    0x220f710: call   1ef20b0 <GameCore::Definition::ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> const&)@plt>
    0x220f715: mov    rdi,r13
    0x220f718: mov    rbx,QWORD PTR [rsp+0x3e0]
    0x220f720: mov    rsi,rbx
    0x220f723: mov    rbp,QWORD PTR [rsp+0x90]
    0x220f72b: mov    rdx,rbp
    0x220f72e: call   1ea42b0 <GameCore::Definition::ResolveReferences_ObsoletePolicyObsoletePolicyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220f733: mov    rdi,r13
    0x220f736: mov    rsi,rbx
    0x220f739: mov    rdx,rbp
    0x220f73c: call   1f93ae0 <GameCore::Definition::ResolveReferences_ObsoletePolicyPolicyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220f741: mov    rdi,r13
    0x220f744: mov    rsi,rbx
    0x220f747: mov    rdx,r14
    0x220f74a: call   1eccf60 <GameCore::Definition::ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f74f: mov    rdi,r13
    0x220f752: mov    rsi,rbp
    0x220f755: mov    rdx,QWORD PTR [rsp+0x5e0]
    0x220f75d: call   1e06f60 <GameCore::Definition::ResolveReferences_PolicyPolicyModifiers(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> const&)@plt>
    0x220f762: mov    rdi,r13
    0x220f765: mov    rsi,rbp
    0x220f768: mov    r12,QWORD PTR [rsp+0x18]
    0x220f76d: mov    rdx,r12
    0x220f770: call   1f04e00 <GameCore::Definition::ResolveReferences_PolicyPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f775: mov    rdi,r13
    0x220f778: mov    rsi,rbp
    0x220f77b: mov    r14,QWORD PTR [rsp+0x8]
    0x220f780: mov    rdx,r14
    0x220f783: call   1e2fcf0 <GameCore::Definition::ResolveReferences_PolicyPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f788: mov    rdi,r13
    0x220f78b: mov    rsi,rbp
    0x220f78e: mov    rdx,QWORD PTR [rsp+0x198]
    0x220f796: call   1e0a8d0 <GameCore::Definition::ResolveReferences_PolicySlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&)@plt>
    0x220f79b: mov    rdi,r13
    0x220f79e: mov    rbx,QWORD PTR [rsp+0x430]
    0x220f7a6: mov    rsi,rbx
    0x220f7a9: mov    rbp,QWORD PTR [rsp+0x20]
    0x220f7ae: mov    rdx,rbp
    0x220f7b1: call   1f25710 <GameCore::Definition::ResolveReferences_Policy_XP1MaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f7b6: mov    rdi,r13
    0x220f7b9: mov    rsi,rbx
    0x220f7bc: mov    rdx,rbp
    0x220f7bf: call   1e43d40 <GameCore::Definition::ResolveReferences_Policy_XP1MinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f7c4: mov    rdi,r13
    0x220f7c7: mov    rbx,QWORD PTR [rsp+0x98]
    0x220f7cf: mov    rsi,rbx
    0x220f7d2: mov    rbp,QWORD PTR [rsp+0x1e0]
    0x220f7da: mov    rdx,rbp
    0x220f7dd: call   1fa5080 <GameCore::Definition::ResolveReferences_ProjectAntecedantProjectCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> const&)@plt>
    0x220f7e2: mov    rdi,r13
    0x220f7e5: mov    rsi,rbx
    0x220f7e8: mov    rdx,QWORD PTR [rsp+0x208]
    0x220f7f0: call   1e6e540 <GameCore::Definition::ResolveReferences_ProjectGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> const&)@plt>
    0x220f7f5: mov    rdi,r13
    0x220f7f8: mov    rsi,rbx
    0x220f7fb: mov    rdx,r12
    0x220f7fe: call   1e8fe50 <GameCore::Definition::ResolveReferences_ProjectPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f803: mov    rdi,r13
    0x220f806: mov    rsi,rbx
    0x220f809: mov    rdx,QWORD PTR [rsp+0x30]
    0x220f80e: call   1f2d960 <GameCore::Definition::ResolveReferences_ProjectPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f813: mov    rdi,r13
    0x220f816: mov    rsi,rbx
    0x220f819: mov    rdx,rbp
    0x220f81c: call   1f329a0 <GameCore::Definition::ResolveReferences_ProjectPrereqProjectCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> const&)@plt>
    0x220f821: mov    rdi,r13
    0x220f824: mov    rsi,rbx
    0x220f827: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f82c: call   1fb07a0 <GameCore::Definition::ResolveReferences_ProjectPrereqResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f831: mov    rdi,r13
    0x220f834: mov    rsi,rbx
    0x220f837: mov    rdx,r14
    0x220f83a: call   1e79690 <GameCore::Definition::ResolveReferences_ProjectPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f83f: mov    rdi,r13
    0x220f842: mov    rsi,rbx
    0x220f845: mov    rbp,QWORD PTR [rsp+0x50]
    0x220f84a: mov    rdx,rbp
    0x220f84d: call   1f641b0 <GameCore::Definition::ResolveReferences_ProjectRequiredBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f852: mov    rdi,r13
    0x220f855: mov    rsi,rbx
    0x220f858: mov    rdx,rbp
    0x220f85b: call   1e3f0b0 <GameCore::Definition::ResolveReferences_ProjectVisualBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f860: mov    rdi,r13
    0x220f863: mov    rsi,rbx
    0x220f866: mov    r12,rbx
    0x220f869: mov    rdx,QWORD PTR [rsp+0x210]
    0x220f871: call   1f02960 <GameCore::Definition::ResolveReferences_ProjectYieldConversionsCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> const&)@plt>
    0x220f876: mov    rdi,r13
    0x220f879: mov    r14,QWORD PTR [rsp+0x460]
    0x220f881: mov    rsi,r14
    0x220f884: mov    rdx,rbp
    0x220f887: call   1f0aa10 <GameCore::Definition::ResolveReferences_Project_BuildingCostConsumedBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f88c: mov    rdi,r13
    0x220f88f: mov    rsi,r14
    0x220f892: mov    rdx,r12
    0x220f895: call   1f29df0 <GameCore::Definition::ResolveReferences_Project_BuildingCostProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f89a: mov    rdi,r13
    0x220f89d: mov    rbx,QWORD PTR [rsp+0x208]
    0x220f8a5: mov    rsi,rbx
    0x220f8a8: mov    rdx,QWORD PTR [rsp+0x68]
    0x220f8ad: call   1eba0c0 <GameCore::Definition::ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f8b2: mov    rdi,r13
    0x220f8b5: mov    rsi,rbx
    0x220f8b8: mov    rdx,r12
    0x220f8bb: call   1ece5c0 <GameCore::Definition::ResolveReferences_Project_GreatPersonPointProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f8c0: mov    rdi,r13
    0x220f8c3: mov    rbx,QWORD PTR [rsp+0x478]
    0x220f8cb: mov    rsi,rbx
    0x220f8ce: mov    rdx,r12
    0x220f8d1: call   1f57ae0 <GameCore::Definition::ResolveReferences_Project_ResourceCostProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f8d6: mov    rdi,r13
    0x220f8d9: mov    rsi,rbx
    0x220f8dc: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f8e1: call   1ee2000 <GameCore::Definition::ResolveReferences_Project_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f8e6: mov    rdi,r13
    0x220f8e9: mov    rbx,QWORD PTR [rsp+0x470]
    0x220f8f1: mov    rsi,rbx
    0x220f8f4: mov    rdx,r14
    0x220f8f7: call   1f661e0 <GameCore::Definition::ResolveReferences_Project_XP2BuildingCostCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> const&)@plt>
    0x220f8fc: mov    rdi,r13
    0x220f8ff: mov    rsi,rbx
    0x220f902: mov    rdx,rbp
    0x220f905: call   1fb83c0 <GameCore::Definition::ResolveReferences_Project_XP2CreateBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f90a: mov    rdi,r13
    0x220f90d: mov    rsi,rbx
    0x220f910: mov    rdx,QWORD PTR [rsp+0x2f8]
    0x220f918: call   1e887a0 <GameCore::Definition::ResolveReferences_Project_XP2EmergencyScoreCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> const&)@plt>
    0x220f91d: mov    rdi,r13
    0x220f920: mov    rsi,rbx
    0x220f923: mov    rdx,rbp
    0x220f926: call   1e8bba0 <GameCore::Definition::ResolveReferences_Project_XP2RequiredBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f92b: mov    rdi,r13
    0x220f92e: mov    rbx,QWORD PTR [rsp+0x210]
    0x220f936: mov    rsi,rbx
    0x220f939: mov    rdx,r12
    0x220f93c: call   1ee6ab0 <GameCore::Definition::ResolveReferences_Project_YieldConversionProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f941: mov    rdi,r13
    0x220f944: mov    rsi,rbx
    0x220f947: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f94c: call   1ea0140 <GameCore::Definition::ResolveReferences_Project_YieldConversionYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f951: mov    rdi,r13
    0x220f954: mov    rbx,QWORD PTR [rsp+0x1e0]
    0x220f95c: mov    rsi,rbx
    0x220f95f: mov    rdx,r12
    0x220f962: call   1e6d6d0 <GameCore::Definition::ResolveReferences_ProjectPrereqPrereqProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f967: mov    rdi,r13
    0x220f96a: mov    rsi,rbx
    0x220f96d: mov    rdx,r12
    0x220f970: call   1e04cd0 <GameCore::Definition::ResolveReferences_ProjectPrereqProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f975: mov    rdi,r13
    0x220f978: mov    r14,QWORD PTR [rsp+0x140]
    0x220f980: mov    rsi,r14
    0x220f983: mov    rbp,QWORD PTR [rsp+0xb8]
    0x220f98b: mov    rdx,rbp
    0x220f98e: call   1e3e970 <GameCore::Definition::ResolveReferences_RandomAgendaAgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220f993: mov    rdi,r13
    0x220f996: mov    rsi,r14
    0x220f999: mov    rdx,QWORD PTR [rsp+0xc0]
    0x220f9a1: call   1f878c0 <GameCore::Definition::ResolveReferences_RandomAgendaLeaderCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220f9a6: mov    rdi,r13
    0x220f9a9: mov    rbx,QWORD PTR [rsp+0x488]
    0x220f9b1: mov    rsi,rbx
    0x220f9b4: mov    rdx,rbp
    0x220f9b7: call   1f0e2d0 <GameCore::Definition::ResolveReferences_RandomAgenda_XP2AgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220f9bc: mov    rdi,r13
    0x220f9bf: mov    rsi,rbx
    0x220f9c2: mov    rdx,r14
    0x220f9c5: call   1f689f0 <GameCore::Definition::ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220f9ca: mov    rdi,r13
    0x220f9cd: mov    rbx,QWORD PTR [rsp+0x480]
    0x220f9d5: mov    rsi,rbx
    0x220f9d8: mov    r14,QWORD PTR [rsp+0x2c8]
    0x220f9e0: mov    rdx,r14
    0x220f9e3: call   1e81e10 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicAgendaTagCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> const&)@plt>
    0x220f9e8: mov    rdi,r13
    0x220f9eb: mov    rsi,rbx
    0x220f9ee: mov    r12,QWORD PTR [rsp+0x18]
    0x220f9f3: mov    rdx,r12
    0x220f9f6: call   1e775e0 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f9fb: mov    rdi,r13
    0x220f9fe: mov    rsi,rbx
    0x220fa01: mov    rbp,QWORD PTR [rsp+0x300]
    0x220fa09: mov    rdx,rbp
    0x220fa0c: call   1ea7090 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicVisibilityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> const&)@plt>
    0x220fa11: mov    rdi,r13
    0x220fa14: mov    rbx,QWORD PTR [rsp+0x490]
    0x220fa1c: mov    rsi,rbx
    0x220fa1f: mov    rdx,r14
    0x220fa22: call   1f43d50 <GameCore::Definition::ResolveReferences_RandomAgendaInEraAgendaTagCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> const&)@plt>
    0x220fa27: mov    rdi,r13
    0x220fa2a: mov    rsi,rbx
    0x220fa2d: mov    rdx,QWORD PTR [rsp+0x20]
    0x220fa32: call   1e10c00 <GameCore::Definition::ResolveReferences_RandomAgendaInEraEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fa37: mov    rdi,r13
    0x220fa3a: mov    rsi,rbx
    0x220fa3d: mov    rdx,rbp
    0x220fa40: call   1f59530 <GameCore::Definition::ResolveReferences_RandomAgendaInEraVisibilityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> const&)@plt>
    0x220fa45: mov    rdi,r13
    0x220fa48: mov    rbx,QWORD PTR [rsp+0x4b8]
    0x220fa50: mov    rsi,rbx
    0x220fa53: mov    rbp,QWORD PTR [rsp+0x4a8]
    0x220fa5b: mov    rdx,rbp
    0x220fa5e: call   1e6dcb0 <GameCore::Definition::ResolveReferences_RandomEventDamageCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> const&)@plt>
    0x220fa63: mov    rdi,r13
    0x220fa66: mov    rsi,rbx
    0x220fa69: mov    rdx,QWORD PTR [rsp+0x5d8]
    0x220fa71: call   1e29700 <GameCore::Definition::ResolveReferences_RandomEventFrequencyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> const&)@plt>
    0x220fa76: mov    rdi,r13
    0x220fa79: mov    rsi,rbx
    0x220fa7c: mov    rdx,QWORD PTR [rsp+0x48]
    0x220fa81: call   1e104d0 <GameCore::Definition::ResolveReferences_RandomEventNaturalWonderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220fa86: mov    rdi,r13
    0x220fa89: mov    rsi,rbx
    0x220fa8c: mov    rdx,QWORD PTR [rsp+0x5d0]
    0x220fa94: call   1e15b40 <GameCore::Definition::ResolveReferences_RandomEventPillagedImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> const&)@plt>
    0x220fa99: mov    rdi,r13
    0x220fa9c: mov    rsi,rbx
    0x220fa9f: mov    rdx,QWORD PTR [rsp+0x5c8]
    0x220faa7: call   1ed71f0 <GameCore::Definition::ResolveReferences_RandomEventTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> const&)@plt>
    0x220faac: mov    rdi,r13
    0x220faaf: mov    rsi,rbx
    0x220fab2: mov    rdx,QWORD PTR [rsp+0x5c0]
    0x220faba: call   1ebd950 <GameCore::Definition::ResolveReferences_RandomEventYieldCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> const&)@plt>
    0x220fabf: mov    rdi,r13
    0x220fac2: mov    rsi,rbp
    0x220fac5: mov    rdx,rbx
    0x220fac8: call   1f5c810 <GameCore::Definition::ResolveReferences_RandomEvent_DamageRandomEventReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&)@plt>
    0x220facd: mov    rdi,r13
    0x220fad0: mov    rbx,QWORD PTR [rsp+0x228]
    0x220fad8: mov    rsi,rbx
    0x220fadb: mov    rdx,QWORD PTR [rsp+0xf0]
    0x220fae3: call   1e3ef50 <GameCore::Definition::ResolveReferences_ResolutionAiChangeCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> const&)@plt>
    0x220fae8: mov    rdi,r13
    0x220faeb: mov    rsi,rbx
    0x220faee: mov    rdx,QWORD PTR [rsp+0x5b8]
    0x220faf6: call   1f1cc40 <GameCore::Definition::ResolveReferences_ResolutionEffects(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> const&)@plt>
    0x220fafb: mov    rdi,r13
    0x220fafe: mov    rbx,QWORD PTR [rsp+0x28]
    0x220fb03: mov    rsi,rbx
    0x220fb06: mov    rdx,QWORD PTR [rsp+0x260]
    0x220fb0e: call   1fac310 <GameCore::Definition::ResolveReferences_ResourceHarvests(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> const&)@plt>
    0x220fb13: mov    rdi,r13
    0x220fb16: mov    rsi,rbx
    0x220fb19: mov    rdx,QWORD PTR [rsp+0x100]
    0x220fb21: call   1f76550 <GameCore::Definition::ResolveReferences_ResourceImprovementAdjacentResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> const&)@plt>
    0x220fb26: mov    rdi,r13
    0x220fb29: mov    rsi,rbx
    0x220fb2c: mov    rdx,QWORD PTR [rsp+0x110]
    0x220fb34: call   1f86c10 <GameCore::Definition::ResolveReferences_ResourceImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> const&)@plt>
    0x220fb39: mov    rdi,r13
    0x220fb3c: mov    rsi,rbx
    0x220fb3f: mov    rdx,r12
    0x220fb42: call   1f41c20 <GameCore::Definition::ResolveReferences_ResourcePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fb47: mov    rdi,r13
    0x220fb4a: mov    rsi,rbx
    0x220fb4d: mov    rdx,QWORD PTR [rsp+0x8]
    0x220fb52: call   1e755a0 <GameCore::Definition::ResolveReferences_ResourcePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fb57: mov    rdi,r13
    0x220fb5a: mov    rsi,rbx
    0x220fb5d: mov    rdx,QWORD PTR [rsp+0x98]
    0x220fb65: call   1e34690 <GameCore::Definition::ResolveReferences_ResourceResourceProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220fb6a: mov    rdi,r13
    0x220fb6d: mov    rsi,rbx
    0x220fb70: mov    rdx,QWORD PTR [rsp+0x128]
    0x220fb78: call   1e27150 <GameCore::Definition::ResolveReferences_ResourceStartBiasResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> const&)@plt>
    0x220fb7d: mov    rdi,r13
    0x220fb80: mov    rsi,rbx
    0x220fb83: mov    rdx,QWORD PTR [rsp+0x38]
    0x220fb88: call   1f3f300 <GameCore::Definition::ResolveReferences_ResourceStrategicUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220fb8d: mov    rdi,r13
    0x220fb90: mov    rsi,rbx
    0x220fb93: mov    r12,QWORD PTR [rsp+0x468]
    0x220fb9b: mov    rdx,r12
    0x220fb9e: call   1ef9b10 <GameCore::Definition::ResolveReferences_ResourceTradeRouteYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> const&)@plt>
    0x220fba3: mov    rdi,r13
    0x220fba6: mov    rsi,rbx
    0x220fba9: mov    rdx,QWORD PTR [rsp+0x40]
    0x220fbae: call   1f11fc0 <GameCore::Definition::ResolveReferences_ResourceValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220fbb3: mov    rdi,r13
    0x220fbb6: mov    rsi,rbx
    0x220fbb9: mov    r14,QWORD PTR [rsp+0x230]
    0x220fbc1: mov    rdx,r14
    0x220fbc4: call   1e312f0 <GameCore::Definition::ResolveReferences_ResourceYieldChangeCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> const&)@plt>
    0x220fbc9: mov    rdi,r13
    0x220fbcc: mov    rsi,QWORD PTR [rsp+0x5b0]
    0x220fbd4: mov    rdx,rbx
    0x220fbd7: call   1e647a0 <GameCore::Definition::ResolveReferences_Resource_ConditionResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fbdc: mov    rdi,r13
    0x220fbdf: mov    rbp,QWORD PTR [rsp+0x4d8]
    0x220fbe7: mov    rsi,rbp
    0x220fbea: mov    rdx,rbx
    0x220fbed: call   1f14480 <GameCore::Definition::ResolveReferences_Resource_ConsumptionResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fbf2: mov    rdi,r13
    0x220fbf5: mov    rsi,rbp
    0x220fbf8: mov    rbp,QWORD PTR [rsp+0x8]
    0x220fbfd: mov    rdx,rbp
    0x220fc00: call   1e014e0 <GameCore::Definition::ResolveReferences_Resource_ConsumptionTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fc05: mov    rdi,r13
    0x220fc08: mov    rbx,QWORD PTR [rsp+0x260]
    0x220fc10: mov    rsi,rbx
    0x220fc13: mov    rdx,rbp
    0x220fc16: call   1e038a0 <GameCore::Definition::ResolveReferences_Resource_HarvestPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fc1b: mov    rdi,r13
    0x220fc1e: mov    rsi,rbx
    0x220fc21: mov    rbx,QWORD PTR [rsp+0x10]
    0x220fc26: mov    rdx,rbx
    0x220fc29: call   1ea35c0 <GameCore::Definition::ResolveReferences_Resource_HarvestYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc2e: mov    rdi,r13
    0x220fc31: mov    rsi,r12
    0x220fc34: mov    rdx,rbx
    0x220fc37: call   1f57250 <GameCore::Definition::ResolveReferences_Resource_TradeRouteYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc3c: mov    rdi,r13
    0x220fc3f: mov    rsi,r14
    0x220fc42: mov    rdx,rbx
    0x220fc45: call   1ec39d0 <GameCore::Definition::ResolveReferences_Resource_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc4a: mov    rdi,r13
    0x220fc4d: mov    rbp,QWORD PTR [rsp+0x4a0]
    0x220fc55: mov    rsi,rbp
    0x220fc58: mov    rdx,QWORD PTR [rsp+0x20]
    0x220fc5d: call   1e51090 <GameCore::Definition::ResolveReferences_RoutePrereqEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fc62: mov    rdi,r13
    0x220fc65: mov    rsi,rbp
    0x220fc68: mov    r14,QWORD PTR [rsp+0x498]
    0x220fc70: mov    rdx,r14
    0x220fc73: call   1f33e30 <GameCore::Definition::ResolveReferences_RouteValidBuildUnits(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> const&)@plt>
    0x220fc78: mov    rdi,r13
    0x220fc7b: mov    rbx,QWORD PTR [rsp+0x4b0]
    0x220fc83: mov    rsi,rbx
    0x220fc86: mov    r12,QWORD PTR [rsp+0x28]
    0x220fc8b: mov    rdx,r12
    0x220fc8e: call   1e46290 <GameCore::Definition::ResolveReferences_Route_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fc93: mov    rdi,r13
    0x220fc96: mov    rsi,rbx
    0x220fc99: mov    rdx,rbp
    0x220fc9c: call   1ebba00 <GameCore::Definition::ResolveReferences_Route_ResourceCostRouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fca1: mov    rdi,r13
    0x220fca4: mov    rsi,r14
    0x220fca7: mov    rdx,rbp
    0x220fcaa: call   1f6e0e0 <GameCore::Definition::ResolveReferences_Route_ValidBuildUnitRouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fcaf: mov    rdi,r13
    0x220fcb2: mov    rsi,r14
    0x220fcb5: mov    rdx,QWORD PTR [rsp+0x38]
    0x220fcba: call   1e4d0a0 <GameCore::Definition::ResolveReferences_Route_ValidBuildUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220fcbf: mov    rdi,r13
    0x220fcc2: mov    rbx,QWORD PTR [rsp+0x4d0]
    0x220fcca: mov    rsi,rbx
    0x220fccd: mov    r14,QWORD PTR [rsp+0x8]
    0x220fcd2: mov    rdx,r14
    0x220fcd5: call   1fa5a30 <GameCore::Definition::ResolveReferences_Route_XP2PrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fcda: mov    rdi,r13
    0x220fcdd: mov    rsi,rbx
    0x220fce0: mov    rdx,rbp
    0x220fce3: call   1f3f330 <GameCore::Definition::ResolveReferences_Route_XP2RouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fce8: mov    rdi,r13
    0x220fceb: mov    rbx,QWORD PTR [rsp+0x4c8]
    0x220fcf3: mov    rsi,rbx
    0x220fcf6: mov    rbp,QWORD PTR [rsp+0x4c0]
    0x220fcfe: mov    rdx,rbp
    0x220fd01: call   1fb5420 <GameCore::Definition::ResolveReferences_ScoringCategoryScoringLineItemCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> const&)@plt>
    0x220fd06: mov    rdi,r13
    0x220fd09: mov    rsi,rbp
    0x220fd0c: mov    rdx,rbx
    0x220fd0f: call   1e60f90 <GameCore::Definition::ResolveReferences_ScoringLineItemCategoryReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> const&)@plt>
    0x220fd14: mov    rdi,r13
    0x220fd17: mov    rsi,QWORD PTR [rsp+0x290]
    0x220fd1f: mov    rdx,QWORD PTR [rsp+0x190]
    0x220fd27: call   1f37af0 <GameCore::Definition::ResolveReferences_SecretSocietyGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220fd2c: mov    rdi,r13
    0x220fd2f: mov    rbx,QWORD PTR [rsp+0x120]
    0x220fd37: mov    rsi,rbx
    0x220fd3a: mov    rbp,QWORD PTR [rsp+0x80]
    0x220fd42: mov    rdx,rbp
    0x220fd45: call   1f4ed60 <GameCore::Definition::ResolveReferences_StartBiasFeatureCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd4a: mov    rdi,r13
    0x220fd4d: mov    rsi,rbx
    0x220fd50: mov    rdx,QWORD PTR [rsp+0x48]
    0x220fd55: call   1f6c3a0 <GameCore::Definition::ResolveReferences_StartBiasFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220fd5a: mov    rdi,r13
    0x220fd5d: mov    rbx,QWORD PTR [rsp+0x128]
    0x220fd65: mov    rsi,rbx
    0x220fd68: mov    rdx,rbp
    0x220fd6b: call   1e72740 <GameCore::Definition::ResolveReferences_StartBiasResourceCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd70: mov    rdi,r13
    0x220fd73: mov    rsi,rbx
    0x220fd76: mov    rdx,r12
    0x220fd79: call   1ebc580 <GameCore::Definition::ResolveReferences_StartBiasResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fd7e: mov    rdi,r13
    0x220fd81: mov    rsi,QWORD PTR [rsp+0x2c0]
    0x220fd89: mov    rdx,rbp
    0x220fd8c: call   1f7cfd0 <GameCore::Definition::ResolveReferences_StartBiasRiverCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd91: mov    rdi,r13
    0x220fd94: mov    rbx,QWORD PTR [rsp+0x130]
    0x220fd9c: mov    rsi,rbx
    0x220fd9f: mov    rdx,rbp
    0x220fda2: call   1e0a450 <GameCore::Definition::ResolveReferences_StartBiasTerrainCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fda7: mov    rdi,r13
    0x220fdaa: mov    rsi,rbx
    0x220fdad: mov    rdx,QWORD PTR [rsp+0x40]
    0x220fdb2: call   1ec8930 <GameCore::Definition::ResolveReferences_StartBiasTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220fdb7: mov    rdi,r13
    0x220fdba: mov    rsi,QWORD PTR [rsp+0x2d8]
    0x220fdc2: mov    rbp,QWORD PTR [rsp+0x20]
    0x220fdc7: mov    rdx,rbp
    0x220fdca: call   1ea1260 <GameCore::Definition::ResolveReferences_StartEraEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fdcf: mov    rdi,r13
    0x220fdd2: mov    rbx,QWORD PTR [rsp+0x250]
    0x220fdda: mov    rsi,rbx
    0x220fddd: mov    r12,QWORD PTR [rsp+0x18]
    0x220fde2: mov    rdx,r12
    0x220fde5: call   1f1cfd0 <GameCore::Definition::ResolveReferences_StartingBoostedCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fdea: mov    rdi,r13
    0x220fded: mov    rsi,rbx
    0x220fdf0: mov    rdx,rbp
    0x220fdf3: call   1f4cad0 <GameCore::Definition::ResolveReferences_StartingBoostedCivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fdf8: mov    rdi,r13
    0x220fdfb: mov    rbx,QWORD PTR [rsp+0x258]
    0x220fe03: mov    rsi,rbx
    0x220fe06: mov    rdx,rbp
    0x220fe09: call   1f3b6a0 <GameCore::Definition::ResolveReferences_StartingBoostedTechnologyEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe0e: mov    rdi,r13
    0x220fe11: mov    rsi,rbx
    0x220fe14: mov    rdx,r14
    0x220fe17: call   1e6b650 <GameCore::Definition::ResolveReferences_StartingBoostedTechnologyTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fe1c: mov    rdi,r13
    0x220fe1f: mov    rbx,QWORD PTR [rsp+0x78]
    0x220fe24: mov    rsi,rbx
    0x220fe27: mov    rdx,QWORD PTR [rsp+0x50]
    0x220fe2c: call   1f86490 <GameCore::Definition::ResolveReferences_StartingBuildingBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220fe31: mov    rdi,r13
    0x220fe34: mov    rsi,rbx
    0x220fe37: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220fe3f: call   1e6e930 <GameCore::Definition::ResolveReferences_StartingBuildingDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220fe44: mov    rdi,r13
    0x220fe47: mov    rsi,rbx
    0x220fe4a: mov    r14,QWORD PTR [rsp+0x30]
    0x220fe4f: mov    rdx,r14
    0x220fe52: call   1e03df0 <GameCore::Definition::ResolveReferences_StartingBuildingDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220fe57: mov    rdi,r13
    0x220fe5a: mov    rsi,rbx
    0x220fe5d: mov    rdx,rbp
    0x220fe60: call   1f3b6c0 <GameCore::Definition::ResolveReferences_StartingBuildingEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe65: mov    rdi,r13
    0x220fe68: mov    rbx,QWORD PTR [rsp+0xb0]
    0x220fe70: mov    rsi,rbx
    0x220fe73: mov    rdx,r12
    0x220fe76: call   1e6db90 <GameCore::Definition::ResolveReferences_StartingCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fe7b: mov    rdi,r13
    0x220fe7e: mov    rsi,rbx
    0x220fe81: mov    rdx,rbp
    0x220fe84: call   1fa9ee0 <GameCore::Definition::ResolveReferences_StartingCivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe89: mov    rdi,r13
    0x220fe8c: mov    rbx,QWORD PTR [rsp+0xa8]
    0x220fe94: mov    rsi,rbx
    0x220fe97: mov    rdx,rbp
    0x220fe9a: call   1e404d0 <GameCore::Definition::ResolveReferences_StartingGovernmentEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe9f: mov    rdi,r13
    0x220fea2: mov    rsi,rbx
    0x220fea5: mov    rdx,QWORD PTR [rsp+0xe0]
    0x220fead: call   1f45870 <GameCore::Definition::ResolveReferences_StartingGovernmentGovernmentReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220feb2: mov    rdi,r13
    0x220feb5: mov    rbp,QWORD PTR [rsp+0x4e8]
    0x220febd: mov    rsi,rbp
    0x220fec0: mov    r12,QWORD PTR [rsp+0x4e0]
    0x220fec8: mov    rdx,r12
    0x220fecb: call   1f233d0 <GameCore::Definition::ResolveReferences_StrategyConditionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> const&)@plt>
    0x220fed0: mov    rdi,r13
    0x220fed3: mov    rsi,rbp
    0x220fed6: mov    rdx,QWORD PTR [rsp+0x5a8]
    0x220fede: call   1ea8e10 <GameCore::Definition::ResolveReferences_StrategyPriorityCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> const&)@plt>
    0x220fee3: mov    rdi,r13
    0x220fee6: mov    rsi,rbp
    0x220fee9: mov    rdx,QWORD PTR [rsp+0x568]
    0x220fef1: call   1f3d630 <GameCore::Definition::ResolveReferences_StrategyVictoryReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&)@plt>
    0x220fef6: mov    rdi,r13
    0x220fef9: mov    rsi,rbp
    0x220fefc: mov    rbx,QWORD PTR [rsp+0x4f0]
    0x220ff04: mov    rdx,rbx
    0x220ff07: call   1f19920 <GameCore::Definition::ResolveReferences_StrategyYieldCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> const&)@plt>
    0x220ff0c: mov    rdi,r13
    0x220ff0f: mov    rsi,rbx
    0x220ff12: mov    rdx,QWORD PTR [rsp+0x70]
    0x220ff17: call   1e76db0 <GameCore::Definition::ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220ff1c: mov    rdi,r13
    0x220ff1f: mov    rsi,rbx
    0x220ff22: mov    rdx,QWORD PTR [rsp+0x10]
    0x220ff27: call   1ec6cf0 <GameCore::Definition::ResolveReferences_Strategy_YieldPriorityYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220ff2c: mov    rdi,r13
    0x220ff2f: mov    rsi,r12
    0x220ff32: mov    rdx,rbp
    0x220ff35: call   1f7a460 <GameCore::Definition::ResolveReferences_StrategyConditionStrategyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&)@plt>
    0x220ff3a: mov    rdi,r13
    0x220ff3d: mov    rbx,QWORD PTR [rsp+0x8]
    0x220ff42: mov    rsi,rbx
    0x220ff45: mov    rdx,QWORD PTR [rsp+0xf8]
    0x220ff4d: call   1f2c1f0 <GameCore::Definition::ResolveReferences_TechnologyBoostCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> const&)@plt>
    0x220ff52: mov    rdi,r13
    0x220ff55: mov    rsi,rbx
    0x220ff58: mov    rdx,QWORD PTR [rsp+0x50]
    0x220ff5d: call   1f6c2f0 <GameCore::Definition::ResolveReferences_TechnologyBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220ff62: mov    rdi,r13
    0x220ff65: mov    rsi,rbx
    0x220ff68: mov    rdx,r14
    0x220ff6b: call   1e836c0 <GameCore::Definition::ResolveReferences_TechnologyDistrictCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ff70: mov    rdi,r13
    0x220ff73: mov    rsi,rbx
    0x220ff76: mov    r14,QWORD PTR [rsp+0x38]
    0x220ff7b: mov    rdx,r14
    0x220ff7e: call   1e67b90 <GameCore::Definition::ResolveReferences_TechnologyEmbarkUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ff83: mov    rdi,r13
    0x220ff86: mov    rsi,rbx
    0x220ff89: mov    rdx,QWORD PTR [rsp+0x20]
    0x220ff8e: call   1e67b60 <GameCore::Definition::ResolveReferences_TechnologyEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220ff93: mov    rdi,r13
    0x220ff96: mov    rsi,rbx
    0x220ff99: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ff9e: call   1f77730 <GameCore::Definition::ResolveReferences_TechnologyImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220ffa3: mov    rdi,r13
    0x220ffa6: mov    rsi,rbx
    0x220ffa9: mov    rdx,QWORD PTR [rsp+0x88]
    0x220ffb1: call   1e50b00 <GameCore::Definition::ResolveReferences_TechnologyImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220ffb6: mov    rdi,r13
    0x220ffb9: mov    rsi,rbx
    0x220ffbc: mov    rdx,r14
    0x220ffbf: call   1eeabc0 <GameCore::Definition::ResolveReferences_TechnologyMandatoryObsoleteTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ffc4: mov    rdi,r13
    0x220ffc7: mov    rsi,rbx
    0x220ffca: mov    rdx,r14
    0x220ffcd: call   1ecf460 <GameCore::Definition::ResolveReferences_TechnologyObsoleteTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ffd2: mov    rdi,r13
    0x220ffd5: mov    rsi,rbx
    0x220ffd8: mov    rdx,QWORD PTR [rsp+0x90]
    0x220ffe0: call   1f52060 <GameCore::Definition::ResolveReferences_TechnologyPolicyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220ffe5: mov    rdi,r13
    0x220ffe8: mov    rsi,rbx
    0x220ffeb: mov    rbp,QWORD PTR [rsp+0x4f8]
    0x220fff3: mov    rdx,rbp
    0x220fff6: call   1f83100 <GameCore::Definition::ResolveReferences_TechnologyPrereqTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> const&)@plt>
    0x220fffb: mov    rdi,r13
    0x220fffe: mov    rsi,rbx
    0x2210001: mov    rdx,QWORD PTR [rsp+0x98]
    0x2210009: call   1e5bce0 <GameCore::Definition::ResolveReferences_TechnologyProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x221000e: mov    rdi,r13
    0x2210011: mov    rsi,rbx
    0x2210014: mov    rdx,r14
    0x2210017: call   1f1a600 <GameCore::Definition::ResolveReferences_TechnologyUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x221001c: mov    rdi,r13
    0x221001f: mov    rsi,rbp
    0x2210022: mov    rdx,rbx
    0x2210025: call   1f9cc70 <GameCore::Definition::ResolveReferences_TechnologyPrereqPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x221002a: mov    rdi,r13
    0x221002d: mov    rsi,rbp
    0x2210030: mov    rdx,rbx
    0x2210033: call   1f0ee30 <GameCore::Definition::ResolveReferences_TechnologyPrereqTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210038: mov    rdi,r13
    0x221003b: mov    rsi,QWORD PTR [rsp+0x5a0]
    0x2210043: mov    rdx,rbx
    0x2210046: mov    r12,rbx
    0x2210049: call   1fa92c0 <GameCore::Definition::ResolveReferences_TechnologyRandomCostTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x221004e: mov    rdi,r13
    0x2210051: mov    rbx,QWORD PTR [rsp+0x40]
    0x2210056: mov    rsi,rbx
    0x2210059: mov    rdx,QWORD PTR [rsp+0x108]
    0x2210061: call   1f89cd0 <GameCore::Definition::ResolveReferences_TerrainImprovementAdjacentTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> const&)@plt>
    0x2210066: mov    rdi,r13
    0x2210069: mov    rsi,rbx
    0x221006c: mov    rdx,QWORD PTR [rsp+0x1f0]
    0x2210074: call   1f046a0 <GameCore::Definition::ResolveReferences_TerrainImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> const&)@plt>
    0x2210079: mov    rdi,r13
    0x221007c: mov    rsi,rbx
    0x221007f: mov    rdx,QWORD PTR [rsp+0x130]
    0x2210087: call   1eae6b0 <GameCore::Definition::ResolveReferences_TerrainStartBiasTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> const&)@plt>
    0x221008c: mov    rdi,r13
    0x221008f: mov    rsi,rbx
    0x2210092: mov    rbp,QWORD PTR [rsp+0x500]
    0x221009a: mov    rdx,rbp
    0x221009d: call   1f32900 <GameCore::Definition::ResolveReferences_TerrainTerrainClasses(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&)@plt>
    0x22100a2: mov    rdi,r13
    0x22100a5: mov    rsi,rbx
    0x22100a8: mov    rdx,QWORD PTR [rsp+0x28]
    0x22100ad: call   1e3d630 <GameCore::Definition::ResolveReferences_TerrainValidResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x22100b2: mov    rdi,r13
    0x22100b5: mov    rsi,QWORD PTR [rsp+0x518]
    0x22100bd: mov    rdx,QWORD PTR [rsp+0x10]
    0x22100c2: call   1f94570 <GameCore::Definition::ResolveReferences_Terrain_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x22100c7: mov    rdi,r13
    0x22100ca: mov    rsi,rbp
    0x22100cd: mov    rdx,rbx
    0x22100d0: call   1f491d0 <GameCore::Definition::ResolveReferences_TerrainClassTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x22100d5: mov    rdi,r13
    0x22100d8: mov    rsi,QWORD PTR [rsp+0x58]
    0x22100dd: mov    rdx,QWORD PTR [rsp+0x598]
    0x22100e5: call   1ed4cb0 <GameCore::Definition::ResolveReferences_TraitModifierCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> const&)@plt>
    0x22100ea: mov    rdi,r13
    0x22100ed: mov    rbx,QWORD PTR [rsp+0x288]
    0x22100f5: mov    rsi,rbx
    0x22100f8: mov    rdx,QWORD PTR [rsp+0x578]
    0x2210100: call   1f2b810 <GameCore::Definition::ResolveReferences_TriggeredBehaviorTreeEventReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> const&)@plt>
    0x2210105: mov    rdi,r13
    0x2210108: mov    rsi,rbx
    0x221010b: mov    rdx,QWORD PTR [rsp+0x2d0]
    0x2210113: call   1f2a1c0 <GameCore::Definition::ResolveReferences_TriggeredBehaviorTreeTreeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> const&)@plt>
    0x2210118: mov    rdi,r13
    0x221011b: mov    rbp,QWORD PTR [rsp+0x510]
    0x2210123: mov    rsi,rbp
    0x2210126: mov    rbx,QWORD PTR [rsp+0x508]
    0x221012e: mov    rdx,rbx
    0x2210131: call   1e34c40 <GameCore::Definition::ResolveReferences_TurnPhaseActiveSegment(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> const&)@plt>
    0x2210136: mov    rdi,r13
    0x2210139: mov    rsi,rbp
    0x221013c: mov    rdx,rbx
    0x221013f: call   1f70710 <GameCore::Definition::ResolveReferences_TurnPhaseInactiveSegment(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> const&)@plt>
    0x2210144: mov    rdi,r13
    0x2210147: mov    rbx,r14
    0x221014a: mov    rsi,rbx
    0x221014d: mov    rdx,QWORD PTR [rsp+0x268]
    0x2210155: call   1ec01d0 <GameCore::Definition::ResolveReferences_UnitAiInfoCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> const&)@plt>
    0x221015a: mov    rdi,r13
    0x221015d: mov    rsi,rbx
    0x2210160: mov    rax,QWORD PTR [rsp+0x138]
    0x2210168: mov    rdx,rax
    0x221016b: call   1e304d0 <GameCore::Definition::ResolveReferences_UnitBaseUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> const&)@plt>
    0x2210170: mov    rdi,r13
    0x2210173: mov    rsi,rbx
    0x2210176: mov    rdx,QWORD PTR [rsp+0xc8]
    0x221017e: call   1f51da0 <GameCore::Definition::ResolveReferences_UnitBonusMinorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> const&)@plt>
    0x2210183: mov    rdi,r13
    0x2210186: mov    rsi,rbx
    0x2210189: mov    rdx,QWORD PTR [rsp+0x270]
    0x2210191: call   1ecc8a0 <GameCore::Definition::ResolveReferences_UnitCaptureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> const&)@plt>
    0x2210196: mov    rdi,r13
    0x2210199: mov    rsi,rbx
    0x221019c: mov    rdx,QWORD PTR [rsp+0x118]
    0x22101a4: call   1e79180 <GameCore::Definition::ResolveReferences_UnitMajorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> const&)@plt>
    0x22101a9: mov    rdi,r13
    0x22101ac: mov    rsi,rbx
    0x22101af: mov    rbp,QWORD PTR [rsp+0x18]
    0x22101b4: mov    rdx,rbp
    0x22101b7: call   1fabb70 <GameCore::Definition::ResolveReferences_UnitMandatoryObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x22101bc: mov    rdi,r13
    0x22101bf: mov    rsi,rbx
    0x22101c2: mov    r14,r12
    0x22101c5: mov    rdx,r14
    0x22101c8: call   1e57de0 <GameCore::Definition::ResolveReferences_UnitMandatoryObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x22101cd: mov    rdi,r13
    0x22101d0: mov    rsi,rbx
    0x22101d3: mov    rdx,rbp
    0x22101d6: call   1e0f2a0 <GameCore::Definition::ResolveReferences_UnitObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x22101db: mov    rdi,r13
    0x22101de: mov    rsi,rbx
    0x22101e1: mov    rdx,r14
    0x22101e4: call   1f4c810 <GameCore::Definition::ResolveReferences_UnitObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x22101e9: mov    rdi,r13
    0x22101ec: mov    rsi,rbx
    0x22101ef: mov    r12,QWORD PTR [rsp+0x50]
    0x22101f4: mov    rdx,r12
    0x22101f7: call   1e8ce70 <GameCore::Definition::ResolveReferences_UnitPrereqBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x22101fc: mov    rdi,r13
    0x22101ff: mov    rsi,rbx
    0x2210202: mov    rdx,rbp
    0x2210205: call   1e113d0 <GameCore::Definition::ResolveReferences_UnitPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x221020a: mov    rdi,r13
    0x221020d: mov    rsi,rbx
    0x2210210: mov    rdx,QWORD PTR [rsp+0x30]
    0x2210215: call   1f09d40 <GameCore::Definition::ResolveReferences_UnitPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x221021a: mov    rdi,r13
    0x221021d: mov    rsi,rbx
    0x2210220: mov    rdx,r14
    0x2210223: call   1e14660 <GameCore::Definition::ResolveReferences_UnitPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210228: mov    rdi,r13
    0x221022b: mov    rsi,rbx
    0x221022e: mov    rdx,QWORD PTR [rsp+0x2b8]
    0x2210236: call   1e9cb20 <GameCore::Definition::ResolveReferences_UnitPromotionClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x221023b: mov    rdi,r13
    0x221023e: mov    rsi,rbx
    0x2210241: mov    rdx,QWORD PTR [rsp+0x70]
    0x2210246: call   1f1cb10 <GameCore::Definition::ResolveReferences_UnitPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x221024b: mov    rdi,r13
    0x221024e: mov    rsi,rbx
    0x2210251: mov    rbp,QWORD PTR [rsp+0x280]
    0x2210259: mov    rdx,rbp
    0x221025c: call   1e4bda0 <GameCore::Definition::ResolveReferences_UnitReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> const&)@plt>
    0x2210261: mov    rdi,r13
    0x2210264: mov    rsi,rbx
    0x2210267: mov    rdx,rbp
    0x221026a: call   1ec4190 <GameCore::Definition::ResolveReferences_UnitReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> const&)@plt>
    0x221026f: mov    rdi,r13
    0x2210272: mov    rsi,rbx
    0x2210275: mov    rbp,QWORD PTR [rsp+0x28]
    0x221027a: mov    rdx,rbp
    0x221027d: call   1f2f600 <GameCore::Definition::ResolveReferences_UnitStrategicResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x2210282: mov    rdi,r13
    0x2210285: mov    rsi,rbx
    0x2210288: mov    rdx,QWORD PTR [rsp+0x58]
    0x221028d: call   1fac670 <GameCore::Definition::ResolveReferences_UnitTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x2210292: mov    rdi,r13
    0x2210295: mov    rsi,rbx
    0x2210298: mov    rdx,QWORD PTR [rsp+0x138]
    0x22102a0: call   1f97620 <GameCore::Definition::ResolveReferences_UnitUpgradeUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> const&)@plt>
    0x22102a5: mov    rdi,r13
    0x22102a8: mov    rsi,rbx
    0x22102ab: mov    r14,rbx
    0x22102ae: mov    rdx,QWORD PTR [rsp+0x10]
    0x22102b3: call   1eae2b0 <GameCore::Definition::ResolveReferences_UnitYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x22102b8: mov    rdi,r13
    0x22102bb: mov    rbx,QWORD PTR [rsp+0x560]
    0x22102c3: mov    rsi,rbx
    0x22102c6: mov    rdx,r12
    0x22102c9: call   1fa1750 <GameCore::Definition::ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x22102ce: mov    rdi,r13
    0x22102d1: mov    rsi,rbx
    0x22102d4: mov    r12,r14
    0x22102d7: mov    rdx,r12
    0x22102da: call   1fa1f30 <GameCore::Definition::ResolveReferences_Unit_BuildingPrereqUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x22102df: mov    rdi,r13
    0x22102e2: mov    rsi,QWORD PTR [rsp+0x590]
    0x22102ea: mov    rdx,rbp
    0x22102ed: call   1f53a20 <GameCore::Definition::ResolveReferences_Unit_XP2ResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x22102f2: mov    rdi,r13
    0x22102f5: mov    rsi,QWORD PTR [rsp+0x588]
    0x22102fd: mov    rdx,QWORD PTR [rsp+0x580]
    0x2210305: call   1eb0fc0 <GameCore::Definition::ResolveReferences_UnitAbilityUnitAbilityModifierCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> const&)@plt>
    0x221030a: mov    rdi,r13
    0x221030d: mov    rsi,QWORD PTR [rsp+0x268]
    0x2210315: mov    rdx,QWORD PTR [rsp+0x570]
    0x221031d: call   1e86e90 <GameCore::Definition::ResolveReferences_UnitAiInfoUnitAiTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> const&)@plt>
    0x2210322: mov    rdi,r13
    0x2210325: mov    rsi,QWORD PTR [rsp+0x270]
    0x221032d: mov    rdx,r12
    0x2210330: call   1eae290 <GameCore::Definition::ResolveReferences_UnitCaptureBecomeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210335: mov    rdi,r13
    0x2210338: mov    rbx,QWORD PTR [rsp+0x2a8]
    0x2210340: mov    rsi,rbx
    0x2210343: mov    r14,QWORD PTR [rsp+0x18]
    0x2210348: mov    rdx,r14
    0x221034b: call   1e7e170 <GameCore::Definition::ResolveReferences_UnitCommandPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2210350: mov    rdi,r13
    0x2210353: mov    rsi,rbx
    0x2210356: mov    rbx,QWORD PTR [rsp+0x8]
    0x221035b: mov    rdx,rbx
    0x221035e: call   1f9ab60 <GameCore::Definition::ResolveReferences_UnitCommandPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210363: mov    rdi,r13
    0x2210366: mov    rbp,QWORD PTR [rsp+0x558]
    0x221036e: mov    rsi,rbp
    0x2210371: mov    rdx,r14
    0x2210374: call   1ec46a0 <GameCore::Definition::ResolveReferences_UnitOperationPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2210379: mov    rdi,r13
    0x221037c: mov    rsi,rbp
    0x221037f: mov    rdx,rbx
    0x2210382: call   1eae020 <GameCore::Definition::ResolveReferences_UnitOperationPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210387: mov    rdi,r13
    0x221038a: mov    rsi,rbp
    0x221038d: mov    rdx,QWORD PTR [rsp+0x30]
    0x2210392: call   1fafa50 <GameCore::Definition::ResolveReferences_UnitOperationTargetDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2210397: mov    rdi,r13
    0x221039a: mov    rbp,QWORD PTR [rsp+0x2b0]
    0x22103a2: mov    rsi,rbp
    0x22103a5: mov    r14,QWORD PTR [rsp+0x550]
    0x22103ad: mov    rdx,r14
    0x22103b0: call   1eb4fe0 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> const&)@plt>
    0x22103b5: mov    rdi,r13
    0x22103b8: mov    rsi,rbp
    0x22103bb: mov    rbx,QWORD PTR [rsp+0x2b8]
    0x22103c3: mov    rdx,rbx
    0x22103c6: call   1e48e00 <GameCore::Definition::ResolveReferences_UnitPromotionPromotionClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x22103cb: mov    rdi,r13
    0x22103ce: mov    rsi,rbx
    0x22103d1: mov    rdx,rbp
    0x22103d4: call   1f21490 <GameCore::Definition::ResolveReferences_UnitPromotionClassPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x22103d9: mov    rdi,r13
    0x22103dc: mov    rsi,rbx
    0x22103df: mov    rdx,r12
    0x22103e2: call   1f9eac0 <GameCore::Definition::ResolveReferences_UnitPromotionClassUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x22103e7: mov    rdi,r13
    0x22103ea: mov    rsi,r14
    0x22103ed: mov    rbx,QWORD PTR [rsp+0x2b0]
    0x22103f5: mov    rdx,rbx
    0x22103f8: call   1f8a2a0 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x22103fd: mov    rdi,r13
    0x2210400: mov    rsi,r14
    0x2210403: mov    rdx,rbx
    0x2210406: call   1fa3170 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqUnitPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x221040b: mov    rdi,r13
    0x221040e: mov    rbx,QWORD PTR [rsp+0x280]
    0x2210416: mov    rsi,rbx
    0x2210419: mov    rdx,r12
    0x221041c: call   1e69eb0 <GameCore::Definition::ResolveReferences_UnitReplaceBaseUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210421: mov    rdi,r13
    0x2210424: mov    rsi,rbx
    0x2210427: mov    rdx,r12
    0x221042a: call   1e5ec10 <GameCore::Definition::ResolveReferences_UnitReplaceReplacementUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x221042f: mov    rdi,r13
    0x2210432: mov    rbx,QWORD PTR [rsp+0x138]
    0x221043a: mov    rsi,rbx
    0x221043d: mov    rdx,r12
    0x2210440: call   1f37800 <GameCore::Definition::ResolveReferences_UnitUpgradeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210445: mov    rdi,r13
    0x2210448: mov    rsi,rbx
    0x221044b: mov    rdx,r12
    0x221044e: mov    rbx,r12
    0x2210451: call   1f90800 <GameCore::Definition::ResolveReferences_UnitUpgradeUpgradeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210456: mov    rdi,r13
    0x2210459: mov    rbp,QWORD PTR [rsp+0x10]
    0x221045e: mov    rsi,rbp
    0x2210461: mov    r14,QWORD PTR [rsp+0x348]
    0x2210469: mov    rdx,r14
    0x221046c: call   1e58f30 <GameCore::Definition::ResolveReferences_YieldFeatureChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> const&)@plt>
    0x2210471: mov    rdi,r13
    0x2210474: mov    rsi,rbp
    0x2210477: mov    r12,QWORD PTR [rsp+0x1a8]
    0x221047f: mov    rdx,r12
    0x2210482: call   1e99250 <GameCore::Definition::ResolveReferences_YieldImprovementChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> const&)@plt>
    0x2210487: mov    rdi,r13
    0x221048a: mov    rsi,rbp
    0x221048d: mov    rdx,QWORD PTR [rsp+0x230]
    0x2210495: call   1e117a0 <GameCore::Definition::ResolveReferences_YieldResourceChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> const&)@plt>
    0x221049a: mov    rdi,r13
    0x221049d: mov    rsi,rbp
    0x22104a0: mov    r13,QWORD PTR [rsp+0x518]
    0x22104a8: mov    rdx,r13
    0x22104ab: call   1ef18f0 <GameCore::Definition::ResolveReferences_YieldTerrainChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> const&)@plt>
    0x22104b0: lea    rbp,[rsp+0xa20]
    0x22104b8: mov    rdi,rbp
    0x22104bb: mov    rsi,r15
    0x22104be: call   1f05980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&)@plt>
    0x22104c3: mov    rdi,rbp
    0x22104c6: mov    rsi,QWORD PTR [rsp+0x2a0]
    0x22104ce: call   1e73d30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&)@plt>
    0x22104d3: mov    rdi,rbp
    0x22104d6: mov    rsi,QWORD PTR [rsp+0xb8]
    0x22104de: call   1ec1ab0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&)@plt>
    0x22104e3: mov    rdi,rbp
    0x22104e6: mov    rsi,QWORD PTR [rsp+0x298]
    0x22104ee: call   1e4fa50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&)@plt>
    0x22104f3: mov    rdi,rbp
    0x22104f6: mov    rsi,QWORD PTR [rsp+0x2c8]
    0x22104fe: call   1e49730 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&)@plt>
    0x2210503: mov    rdi,rbp
    0x2210506: mov    rsi,QWORD PTR [rsp+0xa18]
    0x221050e: call   1f28570 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>&)@plt>
    0x2210513: mov    rdi,rbp
    0x2210516: mov    rsi,QWORD PTR [rsp+0x538]
    0x221051e: call   1f87e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&)@plt>
    0x2210523: mov    rdi,rbp
    0x2210526: mov    rsi,QWORD PTR [rsp+0x578]
    0x221052e: call   1f77550 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>&)@plt>
    0x2210533: mov    rdi,rbp
    0x2210536: mov    rsi,QWORD PTR [rsp+0x530]
    0x221053e: call   1eb9460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&)@plt>
    0x2210543: mov    rdi,rbp
    0x2210546: mov    rsi,QWORD PTR [rsp+0xa10]
    0x221054e: call   1e91110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>&)@plt>
    0x2210553: mov    rdi,rbp
    0x2210556: mov    rsi,QWORD PTR [rsp+0xa08]
    0x221055e: call   1ec96b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>&)@plt>
    0x2210563: mov    rdi,rbp
    0x2210566: mov    rsi,QWORD PTR [rsp+0x148]
    0x221056e: call   1f539f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&)@plt>
    0x2210573: mov    rdi,rbp
    0x2210576: mov    rsi,QWORD PTR [rsp+0xa00]
    0x221057e: call   1e8c880 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>&)@plt>
    0x2210583: mov    rdi,rbp
    0x2210586: mov    rsi,QWORD PTR [rsp+0x9f8]
    0x221058e: call   1eb31a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>&)@plt>
    0x2210593: mov    rdi,rbp
    0x2210596: mov    rsi,QWORD PTR [rsp+0x6f0]
    0x221059e: call   1f97f70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>&)@plt>
    0x22105a3: mov    rdi,rbp
    0x22105a6: mov    rsi,QWORD PTR [rsp+0x528]
    0x22105ae: call   1e38070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&)@plt>
    0x22105b3: mov    rdi,rbp
    0x22105b6: mov    rsi,QWORD PTR [rsp+0x520]
    0x22105be: call   1ed2a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&)@plt>
    0x22105c3: mov    rdi,rbp
    0x22105c6: mov    rsi,QWORD PTR [rsp+0x9f0]
    0x22105ce: call   1f2d850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>&)@plt>
    0x22105d3: mov    rdi,rbp
    0x22105d6: mov    rsi,QWORD PTR [rsp+0x6e8]
    0x22105de: call   1fb7070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&)@plt>
    0x22105e3: mov    rdi,rbp
    0x22105e6: mov    rsi,QWORD PTR [rsp+0x540]
    0x22105ee: call   1f2cb10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&)@plt>
    0x22105f3: mov    rdi,rbp
    0x22105f6: mov    rsi,QWORD PTR [rsp+0x9e8]
    0x22105fe: call   1f250a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>&)@plt>
    0x2210603: mov    rdi,rbp
    0x2210606: mov    rsi,QWORD PTR [rsp+0x9e0]
    0x221060e: call   1f89270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>&)@plt>
    0x2210613: mov    rdi,rbp
    0x2210616: mov    rsi,QWORD PTR [rsp+0x548]
    0x221061e: call   1f76210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&)@plt>
    0x2210623: mov    rdi,rbp
    0x2210626: mov    rsi,QWORD PTR [rsp+0x2d0]
    0x221062e: call   1f1a0d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&)@plt>
    0x2210633: mov    rdi,rbp
    0x2210636: mov    rsi,QWORD PTR [rsp+0x6e0]
    0x221063e: call   1f50200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&)@plt>
    0x2210643: mov    rdi,rbp
    0x2210646: mov    rsi,QWORD PTR [rsp+0x6d8]
    0x221064e: call   1f63fc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>&)@plt>
    0x2210653: mov    rdi,rbp
    0x2210656: mov    rsi,QWORD PTR [rsp+0xc8]
    0x221065e: call   1f938f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&)@plt>
    0x2210663: mov    rdi,rbp
    0x2210666: mov    rsi,QWORD PTR [rsp+0xf8]
    0x221066e: call   1ea9bc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&)@plt>
    0x2210673: mov    rdi,rbp
    0x2210676: mov    rsi,QWORD PTR [rsp+0x6d0]
    0x221067e: call   1f64ae0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&)@plt>
    0x2210683: mov    rdi,rbp
    0x2210686: mov    rsi,QWORD PTR [rsp+0x278]
    0x221068e: call   1f6a040 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>&)@plt>
    0x2210693: mov    rdi,rbp
    0x2210696: mov    rsi,QWORD PTR [rsp+0x50]
    0x221069b: call   1f2a130 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&)@plt>
    0x22106a0: mov    rdi,rbp
    0x22106a3: mov    rsi,QWORD PTR [rsp+0x9d8]
    0x22106ab: call   1e91a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>&)@plt>
    0x22106b0: mov    rdi,rbp
    0x22106b3: mov    rsi,QWORD PTR [rsp+0x248]
    0x22106bb: call   1f3d480 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&)@plt>
    0x22106c0: mov    rdi,rbp
    0x22106c3: mov    rsi,QWORD PTR [rsp+0x240]
    0x22106cb: call   1e99770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&)@plt>
    0x22106d0: mov    rdi,rbp
    0x22106d3: mov    rsi,QWORD PTR [rsp+0x238]
    0x22106db: call   1f78db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&)@plt>
    0x22106e0: mov    rdi,rbp
    0x22106e3: mov    rsi,QWORD PTR [rsp+0x458]
    0x22106eb: call   1ee8ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&)@plt>
    0x22106f0: mov    rdi,rbp
    0x22106f3: mov    rsi,QWORD PTR [rsp+0x6c8]
    0x22106fb: call   1f67880 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&)@plt>
    0x2210700: mov    rdi,rbp
    0x2210703: mov    rsi,QWORD PTR [rsp+0x450]
    0x221070b: call   1e551d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&)@plt>
    0x2210710: mov    rdi,rbp
    0x2210713: mov    rsi,QWORD PTR [rsp+0x448]
    0x221071b: call   1f90850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&)@plt>
    0x2210720: mov    rdi,rbp
    0x2210723: mov    rsi,QWORD PTR [rsp+0x6b0]
    0x221072b: call   1e269b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&)@plt>
    0x2210730: mov    rdi,rbp
    0x2210733: mov    rsi,QWORD PTR [rsp+0x220]
    0x221073b: call   1f5ece0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&)@plt>
    0x2210740: mov    rdi,rbp
    0x2210743: mov    rsi,QWORD PTR [rsp+0x6c0]
    0x221074b: call   1f59350 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>&)@plt>
    0x2210750: mov    rdi,rbp
    0x2210753: mov    rsi,QWORD PTR [rsp+0x6b8]
    0x221075b: call   1e31840 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&)@plt>
    0x2210760: mov    rdi,rbp
    0x2210763: mov    rsi,QWORD PTR [rsp+0x440]
    0x221076b: call   1e7d3f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&)@plt>
    0x2210770: mov    rdi,rbp
    0x2210773: mov    rsi,QWORD PTR [rsp+0x218]
    0x221077b: call   1f97b00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&)@plt>
    0x2210780: mov    rdi,rbp
    0x2210783: mov    rsi,QWORD PTR [rsp+0x9d0]
    0x221078b: call   1f38560 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>&)@plt>
    0x2210790: mov    rdi,rbp
    0x2210793: mov    rsi,QWORD PTR [rsp+0x9c8]
    0x221079b: call   1f1d010 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>&)@plt>
    0x22107a0: mov    rdi,rbp
    0x22107a3: mov    rsi,QWORD PTR [rsp+0x6a8]
    0x22107ab: call   1ecb440 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>&)@plt>
    0x22107b0: mov    rdi,rbp
    0x22107b3: mov    rsi,QWORD PTR [rsp+0x18]
    0x22107b8: call   1eb0280 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&)@plt>
    0x22107bd: mov    rdi,rbp
    0x22107c0: mov    rsi,QWORD PTR [rsp+0x9c0]
    0x22107c8: call   1e98a40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>&)@plt>
    0x22107cd: mov    rdi,rbp
    0x22107d0: mov    rsi,QWORD PTR [rsp+0x3d0]
    0x22107d8: call   1eb1860 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&)@plt>
    0x22107dd: mov    rdi,rbp
    0x22107e0: mov    rsi,QWORD PTR [rsp+0x6a0]
    0x22107e8: call   1f95210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&)@plt>
    0x22107ed: mov    rdi,rbp
    0x22107f0: mov    rsi,QWORD PTR [rsp+0x80]
    0x22107f8: call   1f40120 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&)@plt>
    0x22107fd: mov    rdi,rbp
    0x2210800: mov    rsi,QWORD PTR [rsp+0x698]
    0x2210808: call   1f7a6b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>&)@plt>
    0x221080d: mov    rdi,rbp
    0x2210810: mov    rsi,QWORD PTR [rsp+0x9b8]
    0x2210818: call   1e41b60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>&)@plt>
    0x221081d: mov    rdi,rbp
    0x2210820: mov    rsi,QWORD PTR [rsp+0xd8]
    0x2210828: call   1f20ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&)@plt>
    0x221082d: mov    rdi,rbp
    0x2210830: mov    rsi,QWORD PTR [rsp+0x9b0]
    0x2210838: call   1dff430 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>&)@plt>
    0x221083d: mov    rdi,rbp
    0x2210840: mov    rsi,QWORD PTR [rsp+0x9a8]
    0x2210848: call   1e043b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>&)@plt>
    0x221084d: mov    rdi,rbp
    0x2210850: mov    rsi,QWORD PTR [rsp+0x690]
    0x2210858: call   1f7a7f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>&)@plt>
    0x221085d: mov    rdi,rbp
    0x2210860: mov    rsi,QWORD PTR [rsp+0x1c0]
    0x2210868: call   1fa0240 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&)@plt>
    0x221086d: mov    rdi,rbp
    0x2210870: mov    rsi,QWORD PTR [rsp+0x688]
    0x2210878: call   1f14dd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>&)@plt>
    0x221087d: mov    rdi,rbp
    0x2210880: mov    rsi,QWORD PTR [rsp+0xf0]
    0x2210888: call   1e1a430 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&)@plt>
    0x221088d: mov    rdi,rbp
    0x2210890: mov    rsi,QWORD PTR [rsp+0x9a0]
    0x2210898: call   1eee750 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>&)@plt>
    0x221089d: mov    rdi,rbp
    0x22108a0: mov    rsi,QWORD PTR [rsp+0x998]
    0x22108a8: call   1e45db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>&)@plt>
    0x22108ad: mov    rdi,rbp
    0x22108b0: mov    rsi,QWORD PTR [rsp+0x990]
    0x22108b8: call   1e15ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>&)@plt>
    0x22108bd: mov    rdi,rbp
    0x22108c0: mov    rsi,QWORD PTR [rsp+0x988]
    0x22108c8: call   1ee6500 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>&)@plt>
    0x22108cd: mov    rdi,rbp
    0x22108d0: mov    rsi,QWORD PTR [rsp+0x980]
    0x22108d8: call   1f36ab0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>&)@plt>
    0x22108dd: mov    rdi,rbp
    0x22108e0: mov    rsi,QWORD PTR [rsp+0x978]
    0x22108e8: call   1e76010 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>&)@plt>
    0x22108ed: mov    rdi,rbp
    0x22108f0: mov    rsi,QWORD PTR [rsp+0xa0]
    0x22108f8: call   1f4afb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>&)@plt>
    0x22108fd: mov    rdi,rbp
    0x2210900: mov    rsi,QWORD PTR [rsp+0x1c8]
    0x2210908: call   1e98b40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&)@plt>
    0x221090d: mov    rdi,rbp
    0x2210910: mov    rsi,QWORD PTR [rsp+0x3c8]
    0x2210918: call   1ee3810 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&)@plt>
    0x221091d: mov    rdi,rbp
    0x2210920: mov    rsi,QWORD PTR [rsp+0x970]
    0x2210928: call   1fa1bf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>&)@plt>
    0x221092d: mov    rdi,rbp
    0x2210930: mov    rsi,QWORD PTR [rsp+0x1d0]
    0x2210938: call   1f81860 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&)@plt>
    0x221093d: mov    rdi,rbp
    0x2210940: mov    rsi,QWORD PTR [rsp+0x378]
    0x2210948: call   1f24340 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&)@plt>
    0x221094d: mov    rdi,rbp
    0x2210950: mov    rsi,QWORD PTR [rsp+0x3c0]
    0x2210958: call   1f900a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&)@plt>
    0x221095d: mov    rdi,rbp
    0x2210960: mov    rsi,QWORD PTR [rsp+0x3b8]
    0x2210968: call   1e278f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&)@plt>
    0x221096d: mov    rdi,rbp
    0x2210970: mov    rsi,QWORD PTR [rsp+0x3a8]
    0x2210978: call   1f8ab10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&)@plt>
    0x221097d: mov    rdi,rbp
    0x2210980: mov    rsi,QWORD PTR [rsp+0x3b0]
    0x2210988: call   1ed3ec0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&)@plt>
    0x221098d: mov    rdi,rbp
    0x2210990: mov    rsi,QWORD PTR [rsp+0x680]
    0x2210998: call   1e95990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&)@plt>
    0x221099d: mov    rdi,rbp
    0x22109a0: mov    rsi,QWORD PTR [rsp+0x3a0]
    0x22109a8: call   1f88e30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&)@plt>
    0x22109ad: mov    rdi,rbp
    0x22109b0: mov    rsi,QWORD PTR [rsp+0x678]
    0x22109b8: call   1e59620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&)@plt>
    0x22109bd: mov    rdi,rbp
    0x22109c0: mov    rsi,QWORD PTR [rsp+0xe8]
    0x22109c8: call   1f0ce60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&)@plt>
    0x22109cd: mov    rdi,rbp
    0x22109d0: mov    rsi,QWORD PTR [rsp+0x30]
    0x22109d5: call   1e69be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&)@plt>
    0x22109da: mov    rdi,rbp
    0x22109dd: mov    rsi,QWORD PTR [rsp+0x318]
    0x22109e5: call   1ea3200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&)@plt>
    0x22109ea: mov    rdi,rbp
    0x22109ed: mov    rsi,QWORD PTR [rsp+0x968]
    0x22109f5: call   1ef2370 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>&)@plt>
    0x22109fa: mov    rdi,rbp
    0x22109fd: mov    rsi,QWORD PTR [rsp+0x178]
    0x2210a05: call   1e8d080 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&)@plt>
    0x2210a0a: mov    rdi,rbp
    0x2210a0d: mov    rsi,QWORD PTR [rsp+0x170]
    0x2210a15: call   1f9fbc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&)@plt>
    0x2210a1a: mov    rdi,rbp
    0x2210a1d: mov    rsi,QWORD PTR [rsp+0x168]
    0x2210a25: call   1e4bdd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&)@plt>
    0x2210a2a: mov    rdi,rbp
    0x2210a2d: mov    rsi,QWORD PTR [rsp+0x160]
    0x2210a35: call   1e18470 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&)@plt>
    0x2210a3a: mov    rdi,rbp
    0x2210a3d: mov    rsi,QWORD PTR [rsp+0x960]
    0x2210a45: call   1e49af0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>&)@plt>
    0x2210a4a: mov    rdi,rbp
    0x2210a4d: mov    rsi,QWORD PTR [rsp+0x158]
    0x2210a55: call   1e197f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&)@plt>
    0x2210a5a: mov    rdi,rbp
    0x2210a5d: mov    rsi,QWORD PTR [rsp+0x150]
    0x2210a65: call   1f15990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&)@plt>
    0x2210a6a: mov    rdi,rbp
    0x2210a6d: mov    rsi,QWORD PTR [rsp+0x310]
    0x2210a75: call   1e02bc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&)@plt>
    0x2210a7a: mov    rdi,rbp
    0x2210a7d: mov    rsi,QWORD PTR [rsp+0x308]
    0x2210a85: call   1f8fc10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&)@plt>
    0x2210a8a: mov    rdi,rbp
    0x2210a8d: mov    rsi,QWORD PTR [rsp+0x670]
    0x2210a95: call   1e13670 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>&)@plt>
    0x2210a9a: mov    rdi,rbp
    0x2210a9d: mov    rsi,QWORD PTR [rsp+0x668]
    0x2210aa5: call   1eb5830 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>&)@plt>
    0x2210aaa: mov    rdi,rbp
    0x2210aad: mov    rsi,QWORD PTR [rsp+0x2f8]
    0x2210ab5: call   1ee8ac0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>&)@plt>
    0x2210aba: mov    rdi,rbp
    0x2210abd: mov    rsi,QWORD PTR [rsp+0x660]
    0x2210ac5: call   1e22e30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>&)@plt>
    0x2210aca: mov    rdi,rbp
    0x2210acd: mov    rsi,QWORD PTR [rsp+0x20]
    0x2210ad2: call   1ed81e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&)@plt>
    0x2210ad7: mov    rdi,rbp
    0x2210ada: mov    rsi,QWORD PTR [rsp+0x958]
    0x2210ae2: call   1f8d0f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>&)@plt>
    0x2210ae7: mov    rdi,rbp
    0x2210aea: mov    rsi,QWORD PTR [rsp+0x950]
    0x2210af2: call   1f20020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>&)@plt>
    0x2210af7: mov    rdi,rbp
    0x2210afa: mov    rsi,QWORD PTR [rsp+0x658]
    0x2210b02: call   1e41930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&)@plt>
    0x2210b07: mov    rdi,rbp
    0x2210b0a: mov    rsi,QWORD PTR [rsp+0x2f0]
    0x2210b12: call   1f3cf60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&)@plt>
    0x2210b17: mov    rdi,rbp
    0x2210b1a: mov    rsi,QWORD PTR [rsp+0x180]
    0x2210b22: call   1f888a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&)@plt>
    0x2210b27: mov    rdi,rbp
    0x2210b2a: mov    rsi,QWORD PTR [rsp+0x320]
    0x2210b32: call   1f9de70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&)@plt>
    0x2210b37: mov    rdi,rbp
    0x2210b3a: mov    rsi,QWORD PTR [rsp+0x948]
    0x2210b42: call   1e423f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>&)@plt>
    0x2210b47: mov    rdi,rbp
    0x2210b4a: mov    rsi,QWORD PTR [rsp+0x48]
    0x2210b4f: call   1e150c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&)@plt>
    0x2210b54: mov    rdi,rbp
    0x2210b57: mov    rsi,QWORD PTR [rsp+0x328]
    0x2210b5f: call   1e4ffb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&)@plt>
    0x2210b64: mov    rdi,rbp
    0x2210b67: mov    rsi,QWORD PTR [rsp+0x940]
    0x2210b6f: call   1f85a30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>&)@plt>
    0x2210b74: mov    rdi,rbp
    0x2210b77: mov    rsi,QWORD PTR [rsp+0x188]
    0x2210b7f: call   1ee1ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&)@plt>
    0x2210b84: mov    rdi,rbp
    0x2210b87: mov    rsi,QWORD PTR [rsp+0x650]
    0x2210b8f: call   1eb1210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>&)@plt>
    0x2210b94: mov    rdi,rbp
    0x2210b97: mov    rsi,QWORD PTR [rsp+0x938]
    0x2210b9f: call   1f867d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>&)@plt>
    0x2210ba4: mov    rdi,rbp
    0x2210ba7: mov    rsi,r14
    0x2210baa: call   1e50bd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&)@plt>
    0x2210baf: mov    rdi,rbp
    0x2210bb2: mov    rsi,QWORD PTR [rsp+0x930]
    0x2210bba: call   1f21b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>&)@plt>
    0x2210bbf: mov    rdi,rbp
    0x2210bc2: mov    rsi,QWORD PTR [rsp+0x368]
    0x2210bca: call   1e00180 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&)@plt>
    0x2210bcf: mov    rdi,rbp
    0x2210bd2: mov    rsi,QWORD PTR [rsp+0x648]
    0x2210bda: call   1e7f960 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>&)@plt>
    0x2210bdf: mov    rdi,rbp
    0x2210be2: mov    rsi,QWORD PTR [rsp+0x350]
    0x2210bea: call   1efae40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&)@plt>
    0x2210bef: mov    rdi,rbp
    0x2210bf2: mov    rsi,QWORD PTR [rsp+0x358]
    0x2210bfa: call   1f815f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&)@plt>
    0x2210bff: mov    rdi,rbp
    0x2210c02: mov    rsi,QWORD PTR [rsp+0x360]
    0x2210c0a: call   1f74120 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&)@plt>
    0x2210c0f: mov    rdi,rbp
    0x2210c12: mov    rsi,QWORD PTR [rsp+0x640]
    0x2210c1a: call   1f91f30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>&)@plt>
    0x2210c1f: mov    rdi,rbp
    0x2210c22: mov    rsi,QWORD PTR [rsp+0x928]
    0x2210c2a: call   1eeda40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>&)@plt>
    0x2210c2f: mov    rdi,rbp
    0x2210c32: mov    rsi,QWORD PTR [rsp+0x920]
    0x2210c3a: call   1e1c090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>&)@plt>
    0x2210c3f: mov    rdi,rbp
    0x2210c42: mov    rsi,QWORD PTR [rsp+0xe0]
    0x2210c4a: call   1f246b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&)@plt>
    0x2210c4f: mov    rdi,rbp
    0x2210c52: mov    rsi,QWORD PTR [rsp+0x340]
    0x2210c5a: call   1fa63b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&)@plt>
    0x2210c5f: mov    rdi,rbp
    0x2210c62: mov    rsi,QWORD PTR [rsp+0x918]
    0x2210c6a: call   1e37ee0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>&)@plt>
    0x2210c6f: mov    rdi,rbp
    0x2210c72: mov    rsi,QWORD PTR [rsp+0x910]
    0x2210c7a: call   1ebc3b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>&)@plt>
    0x2210c7f: mov    rdi,rbp
    0x2210c82: mov    rsi,QWORD PTR [rsp+0x198]
    0x2210c8a: call   1e9ad00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>&)@plt>
    0x2210c8f: mov    rdi,rbp
    0x2210c92: mov    rsi,QWORD PTR [rsp+0x2e8]
    0x2210c9a: call   1e93d80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&)@plt>
    0x2210c9f: mov    rdi,rbp
    0x2210ca2: mov    rsi,QWORD PTR [rsp+0x190]
    0x2210caa: call   1ef9cc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&)@plt>
    0x2210caf: mov    rdi,rbp
    0x2210cb2: mov    rsi,QWORD PTR [rsp+0x908]
    0x2210cba: call   1f59090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>&)@plt>
    0x2210cbf: mov    rdi,rbp
    0x2210cc2: mov    rsi,QWORD PTR [rsp+0x900]
    0x2210cca: call   1f037f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>&)@plt>
    0x2210ccf: mov    rdi,rbp
    0x2210cd2: mov    rsi,QWORD PTR [rsp+0x8f8]
    0x2210cda: call   1e937a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>&)@plt>
    0x2210cdf: mov    rdi,rbp
    0x2210ce2: mov    rsi,QWORD PTR [rsp+0x330]
    0x2210cea: call   1e91060 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&)@plt>
    0x2210cef: mov    rdi,rbp
    0x2210cf2: mov    rsi,QWORD PTR [rsp+0x638]
    0x2210cfa: call   1e8ad90 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&)@plt>
    0x2210cff: mov    rdi,rbp
    0x2210d02: mov    rsi,QWORD PTR [rsp+0x630]
    0x2210d0a: call   1e5d2a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&)@plt>
    0x2210d0f: mov    rdi,rbp
    0x2210d12: mov    rsi,QWORD PTR [rsp+0x8f0]
    0x2210d1a: call   1e82310 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>&)@plt>
    0x2210d1f: mov    rdi,rbp
    0x2210d22: mov    rsi,QWORD PTR [rsp+0x8e8]
    0x2210d2a: call   1f3aaa0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>&)@plt>
    0x2210d2f: mov    rdi,rbp
    0x2210d32: mov    rsi,QWORD PTR [rsp+0x338]
    0x2210d3a: call   1e5de50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&)@plt>
    0x2210d3f: mov    rdi,rbp
    0x2210d42: mov    rsi,QWORD PTR [rsp+0x68]
    0x2210d47: call   1f965f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&)@plt>
    0x2210d4c: mov    rdi,rbp
    0x2210d4f: mov    rsi,QWORD PTR [rsp+0x1a0]
    0x2210d57: call   1e707b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&)@plt>
    0x2210d5c: mov    rdi,rbp
    0x2210d5f: mov    rsi,QWORD PTR [rsp+0x370]
    0x2210d67: call   1f9f170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&)@plt>
    0x2210d6c: mov    rdi,rbp
    0x2210d6f: mov    rsi,QWORD PTR [rsp+0x8e0]
    0x2210d77: call   1e11c10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>&)@plt>
    0x2210d7c: mov    rdi,rbp
    0x2210d7f: mov    rsi,QWORD PTR [rsp+0x8d8]
    0x2210d87: call   1e5cd10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>&)@plt>
    0x2210d8c: mov    rdi,rbp
    0x2210d8f: mov    rsi,QWORD PTR [rsp+0x398]
    0x2210d97: call   1eab210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&)@plt>
    0x2210d9c: mov    rdi,rbp
    0x2210d9f: mov    rsi,QWORD PTR [rsp+0x388]
    0x2210da7: call   1e527d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&)@plt>
    0x2210dac: mov    rdi,rbp
    0x2210daf: mov    rsi,QWORD PTR [rsp+0x8d0]
    0x2210db7: call   1e9c8a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>&)@plt>
    0x2210dbc: mov    rdi,rbp
    0x2210dbf: mov    rsi,QWORD PTR [rsp+0xd0]
    0x2210dc7: call   1f38110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&)@plt>
    0x2210dcc: mov    rdi,rbp
    0x2210dcf: mov    rsi,QWORD PTR [rsp+0x628]
    0x2210dd7: call   1f59ec0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>&)@plt>
    0x2210ddc: mov    rdi,rbp
    0x2210ddf: mov    rsi,QWORD PTR [rsp+0x8c8]
    0x2210de7: call   1e2da30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>&)@plt>
    0x2210dec: mov    rdi,rbp
    0x2210def: mov    rsi,QWORD PTR [rsp+0x8c0]
    0x2210df7: call   1e07bb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>&)@plt>
    0x2210dfc: mov    rdi,rbp
    0x2210dff: mov    rsi,QWORD PTR [rsp+0x380]
    0x2210e07: call   1ee2600 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&)@plt>
    0x2210e0c: mov    rdi,rbp
    0x2210e0f: mov    rsi,QWORD PTR [rsp+0x620]
    0x2210e17: call   1ea6620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&)@plt>
    0x2210e1c: mov    rdi,rbp
    0x2210e1f: mov    rsi,QWORD PTR [rsp+0x390]
    0x2210e27: call   1f4e7f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&)@plt>
    0x2210e2c: mov    rdi,rbp
    0x2210e2f: mov    rsi,QWORD PTR [rsp+0x60]
    0x2210e34: call   1f5d400 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&)@plt>
    0x2210e39: mov    rdi,rbp
    0x2210e3c: mov    rsi,QWORD PTR [rsp+0x1b0]
    0x2210e44: call   1e8abe0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&)@plt>
    0x2210e49: mov    rdi,rbp
    0x2210e4c: mov    rsi,r12
    0x2210e4f: call   1f438d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&)@plt>
    0x2210e54: mov    rdi,rbp
    0x2210e57: mov    rsi,QWORD PTR [rsp+0x1d8]
    0x2210e5f: call   1e42a10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&)@plt>
    0x2210e64: mov    rdi,rbp
    0x2210e67: mov    rsi,QWORD PTR [rsp+0x8b8]
    0x2210e6f: call   1ea1b80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>&)@plt>
    0x2210e74: mov    rdi,rbp
    0x2210e77: mov    rsi,QWORD PTR [rsp+0x88]
    0x2210e7f: call   1e633d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&)@plt>
    0x2210e84: mov    rdi,rbp
    0x2210e87: mov    rsi,QWORD PTR [rsp+0x100]
    0x2210e8f: call   1f4bd70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&)@plt>
    0x2210e94: mov    rdi,rbp
    0x2210e97: mov    rsi,QWORD PTR [rsp+0x108]
    0x2210e9f: call   1f77190 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&)@plt>
    0x2210ea4: mov    rdi,rbp
    0x2210ea7: mov    rsi,QWORD PTR [rsp+0x1b8]
    0x2210eaf: call   1fae900 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&)@plt>
    0x2210eb4: mov    rdi,rbp
    0x2210eb7: mov    rsi,QWORD PTR [rsp+0x3d8]
    0x2210ebf: call   1f35dc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&)@plt>
    0x2210ec4: mov    rdi,rbp
    0x2210ec7: mov    rsi,QWORD PTR [rsp+0x110]
    0x2210ecf: call   1ed3290 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&)@plt>
    0x2210ed4: mov    rdi,rbp
    0x2210ed7: mov    rsi,QWORD PTR [rsp+0x1f0]
    0x2210edf: call   1e62960 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&)@plt>
    0x2210ee4: mov    rdi,rbp
    0x2210ee7: mov    rsi,QWORD PTR [rsp+0x8b0]
    0x2210eef: call   1f02b20 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>&)@plt>
    0x2210ef4: mov    rdi,rbp
    0x2210ef7: mov    rsi,QWORD PTR [rsp+0x1e8]
    0x2210eff: call   1fb0710 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&)@plt>
    0x2210f04: mov    rdi,rbp
    0x2210f07: mov    rsi,QWORD PTR [rsp+0x8a8]
    0x2210f0f: call   1e1e790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>&)@plt>
    0x2210f14: mov    rdi,rbp
    0x2210f17: mov    rsi,QWORD PTR [rsp+0x8a0]
    0x2210f1f: call   1f047a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>&)@plt>
    0x2210f24: mov    rdi,rbp
    0x2210f27: mov    rsi,QWORD PTR [rsp+0xc0]
    0x2210f2f: call   1fa6be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&)@plt>
    0x2210f34: mov    rdi,rbp
    0x2210f37: mov    rsi,QWORD PTR [rsp+0x898]
    0x2210f3f: call   1fad540 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>&)@plt>
    0x2210f44: mov    rdi,rbp
    0x2210f47: mov    rsi,QWORD PTR [rsp+0x890]
    0x2210f4f: call   1f20a60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>&)@plt>
    0x2210f54: mov    rdi,rbp
    0x2210f57: mov    rsi,QWORD PTR [rsp+0x888]
    0x2210f5f: call   1f455f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>&)@plt>
    0x2210f64: mov    rdi,rbp
    0x2210f67: mov    rsi,QWORD PTR [rsp+0x118]
    0x2210f6f: call   1e36750 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&)@plt>
    0x2210f74: mov    rdi,rbp
    0x2210f77: mov    rsi,QWORD PTR [rsp+0x438]
    0x2210f7f: call   1f32300 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&)@plt>
    0x2210f84: mov    rdi,rbp
    0x2210f87: mov    rsi,QWORD PTR [rsp+0x428]
    0x2210f8f: call   1f46d60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&)@plt>
    0x2210f94: mov    rdi,rbp
    0x2210f97: mov    rsi,QWORD PTR [rsp+0x880]
    0x2210f9f: call   1f8cf30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>&)@plt>
    0x2210fa4: mov    rdi,rbp
    0x2210fa7: mov    rsi,QWORD PTR [rsp+0x878]
    0x2210faf: call   1e58520 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>&)@plt>
    0x2210fb4: mov    rdi,rbp
    0x2210fb7: mov    rsi,QWORD PTR [rsp+0x870]
    0x2210fbf: call   1f15250 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>&)@plt>
    0x2210fc4: mov    rdi,rbp
    0x2210fc7: mov    rsi,QWORD PTR [rsp+0x3e8]
    0x2210fcf: call   1e06090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&)@plt>
    0x2210fd4: mov    rdi,rbp
    0x2210fd7: mov    rsi,QWORD PTR [rsp+0x868]
    0x2210fdf: call   1f34e10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>&)@plt>
    0x2210fe4: mov    rdi,rbp
    0x2210fe7: mov    rsi,QWORD PTR [rsp+0x860]
    0x2210fef: call   1f81b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>&)@plt>
    0x2210ff4: mov    rdi,rbp
    0x2210ff7: mov    rsi,QWORD PTR [rsp+0x858]
    0x2210fff: call   1eeb6a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>&)@plt>
    0x2211004: mov    rdi,rbp
    0x2211007: mov    rsi,QWORD PTR [rsp+0x850]
    0x221100f: call   1f64170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>&)@plt>
    0x2211014: mov    rdi,rbp
    0x2211017: mov    rsi,QWORD PTR [rsp+0x1f8]
    0x221101f: call   1fb4ad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&)@plt>
    0x2211024: mov    rdi,rbp
    0x2211027: mov    rsi,QWORD PTR [rsp+0x200]
    0x221102f: call   1ee9500 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&)@plt>
    0x2211034: mov    rdi,rbp
    0x2211037: mov    rsi,QWORD PTR [rsp+0x420]
    0x221103f: call   1f898b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&)@plt>
    0x2211044: mov    rdi,rbp
    0x2211047: mov    rsi,QWORD PTR [rsp+0x618]
    0x221104f: call   1f5c560 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&)@plt>
    0x2211054: mov    rdi,rbp
    0x2211057: mov    rsi,QWORD PTR [rsp+0x418]
    0x221105f: call   1e2c800 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&)@plt>
    0x2211064: mov    rdi,rbp
    0x2211067: mov    rsi,QWORD PTR [rsp+0x610]
    0x221106f: call   1e1c290 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&)@plt>
    0x2211074: mov    rdi,rbp
    0x2211077: mov    rsi,QWORD PTR [rsp+0x410]
    0x221107f: call   1e74ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&)@plt>
    0x2211084: mov    rdi,rbp
    0x2211087: mov    rsi,QWORD PTR [rsp+0x608]
    0x221108f: call   1f71d30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&)@plt>
    0x2211094: mov    rdi,rbp
    0x2211097: mov    rsi,QWORD PTR [rsp+0x408]
    0x221109f: call   1f406b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&)@plt>
    0x22110a4: mov    rdi,rbp
    0x22110a7: mov    rsi,QWORD PTR [rsp+0x600]
    0x22110af: call   1f177e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&)@plt>
    0x22110b4: mov    rdi,rbp
    0x22110b7: mov    rsi,QWORD PTR [rsp+0x400]
    0x22110bf: call   1eb7970 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&)@plt>
    0x22110c4: mov    rdi,rbp
    0x22110c7: mov    rsi,QWORD PTR [rsp+0x5f8]
    0x22110cf: call   1f14070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&)@plt>
    0x22110d4: mov    rdi,rbp
    0x22110d7: mov    rsi,QWORD PTR [rsp+0x3f8]
    0x22110df: call   1f9a250 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&)@plt>
    0x22110e4: mov    rdi,rbp
    0x22110e7: mov    rsi,QWORD PTR [rsp+0x5f0]
    0x22110ef: call   1f89230 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&)@plt>
    0x22110f4: mov    rdi,rbp
    0x22110f7: mov    rsi,QWORD PTR [rsp+0x3f0]
    0x22110ff: call   1e53680 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&)@plt>
    0x2211104: mov    rdi,rbp
    0x2211107: mov    rsi,QWORD PTR [rsp+0x5e8]
    0x221110f: call   1eaf020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&)@plt>
    0x2211114: mov    rdi,rbp
    0x2211117: mov    rsi,QWORD PTR [rsp+0x848]
    0x221111f: call   1f5efd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>&)@plt>
    0x2211124: mov    rdi,rbp
    0x2211127: mov    rsi,QWORD PTR [rsp+0x840]
    0x221112f: call   1e6cb10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>&)@plt>
    0x2211134: mov    rdi,rbp
    0x2211137: mov    rsi,QWORD PTR [rsp+0x3e0]
    0x221113f: call   1e06620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&)@plt>
    0x2211144: mov    rdi,rbp
    0x2211147: mov    rsi,QWORD PTR [rsp+0x838]
    0x221114f: call   1dff230 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>&)@plt>
    0x2211154: mov    rdi,rbp
    0x2211157: mov    rsi,QWORD PTR [rsp+0x90]
    0x221115f: call   1f72390 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&)@plt>
    0x2211164: mov    rdi,rbp
    0x2211167: mov    rsi,QWORD PTR [rsp+0x830]
    0x221116f: call   1e4c270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>&)@plt>
    0x2211174: mov    rdi,rbp
    0x2211177: mov    rsi,QWORD PTR [rsp+0x430]
    0x221117f: call   1e8d850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&)@plt>
    0x2211184: mov    rdi,rbp
    0x2211187: mov    rsi,QWORD PTR [rsp+0x5e0]
    0x221118f: call   1f28110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>&)@plt>
    0x2211194: mov    rdi,rbp
    0x2211197: mov    rsi,QWORD PTR [rsp+0x828]
    0x221119f: call   1f1b7e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>&)@plt>
    0x22111a4: mov    rdi,rbp
    0x22111a7: mov    rsi,QWORD PTR [rsp+0x98]
    0x22111af: call   1e8cad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&)@plt>
    0x22111b4: mov    rdi,rbp
    0x22111b7: mov    rsi,QWORD PTR [rsp+0x460]
    0x22111bf: call   1eab1f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&)@plt>
    0x22111c4: mov    rdi,rbp
    0x22111c7: mov    rsi,QWORD PTR [rsp+0x208]
    0x22111cf: call   1e4cfc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&)@plt>
    0x22111d4: mov    rdi,rbp
    0x22111d7: mov    rsi,QWORD PTR [rsp+0x820]
    0x22111df: call   1eae890 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>&)@plt>
    0x22111e4: mov    rdi,rbp
    0x22111e7: mov    rsi,QWORD PTR [rsp+0x478]
    0x22111ef: call   1ef36a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&)@plt>
    0x22111f4: mov    rdi,rbp
    0x22111f7: mov    rsi,QWORD PTR [rsp+0x818]
    0x22111ff: call   1e243c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>&)@plt>
    0x2211204: mov    rdi,rbp
    0x2211207: mov    rsi,QWORD PTR [rsp+0x470]
    0x221120f: call   1ef2100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&)@plt>
    0x2211214: mov    rdi,rbp
    0x2211217: mov    rsi,QWORD PTR [rsp+0x210]
    0x221121f: call   1e797a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&)@plt>
    0x2211224: mov    rdi,rbp
    0x2211227: mov    rsi,QWORD PTR [rsp+0x1e0]
    0x221122f: call   1e79af0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&)@plt>
    0x2211234: mov    rdi,rbp
    0x2211237: mov    rsi,QWORD PTR [rsp+0x810]
    0x221123f: call   1e3ce60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>&)@plt>
    0x2211244: mov    rdi,rbp
    0x2211247: mov    rsi,QWORD PTR [rsp+0x808]
    0x221124f: call   1e363f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>&)@plt>
    0x2211254: mov    rdi,rbp
    0x2211257: mov    rsi,QWORD PTR [rsp+0x70]
    0x221125c: call   1e0a990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>&)@plt>
    0x2211261: mov    rdi,rbp
    0x2211264: mov    rsi,QWORD PTR [rsp+0x800]
    0x221126c: call   1efb550 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>&)@plt>
    0x2211271: mov    rdi,rbp
    0x2211274: mov    rsi,QWORD PTR [rsp+0x140]
    0x221127c: call   1fa09d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&)@plt>
    0x2211281: mov    rdi,rbp
    0x2211284: mov    rsi,QWORD PTR [rsp+0x488]
    0x221128c: call   1e0b9a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&)@plt>
    0x2211291: mov    rdi,rbp
    0x2211294: mov    rsi,QWORD PTR [rsp+0x7f8]
    0x221129c: call   1f8d090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>&)@plt>
    0x22112a1: mov    rdi,rbp
    0x22112a4: mov    rsi,QWORD PTR [rsp+0x7f0]
    0x22112ac: call   1edeed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>&)@plt>
    0x22112b1: mov    rdi,rbp
    0x22112b4: mov    rsi,QWORD PTR [rsp+0x480]
    0x22112bc: call   1e276c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&)@plt>
    0x22112c1: mov    rdi,rbp
    0x22112c4: mov    rsi,QWORD PTR [rsp+0x490]
    0x22112cc: call   1f33a50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&)@plt>
    0x22112d1: mov    rdi,rbp
    0x22112d4: mov    rsi,QWORD PTR [rsp+0x4b8]
    0x22112dc: call   1e0d1c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&)@plt>
    0x22112e1: mov    rdi,rbp
    0x22112e4: mov    rsi,QWORD PTR [rsp+0x4a8]
    0x22112ec: call   1e0e510 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&)@plt>
    0x22112f1: mov    rdi,rbp
    0x22112f4: mov    rsi,QWORD PTR [rsp+0x7e8]
    0x22112fc: call   1fb7210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>&)@plt>
    0x2211301: mov    rdi,rbp
    0x2211304: mov    rsi,QWORD PTR [rsp+0x7e0]
    0x221130c: call   1eeecd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>&)@plt>
    0x2211311: mov    rdi,rbp
    0x2211314: mov    rsi,QWORD PTR [rsp+0x5d8]
    0x221131c: call   1f32160 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>&)@plt>
    0x2211321: mov    rdi,rbp
    0x2211324: mov    rsi,QWORD PTR [rsp+0x7d8]
    0x221132c: call   1e8fe70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>&)@plt>
    0x2211331: mov    rdi,rbp
    0x2211334: mov    rsi,QWORD PTR [rsp+0x7d0]
    0x221133c: call   1ee1200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>&)@plt>
    0x2211341: mov    rdi,rbp
    0x2211344: mov    rsi,QWORD PTR [rsp+0x7c8]
    0x221134c: call   1f28100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>&)@plt>
    0x2211351: mov    rdi,rbp
    0x2211354: mov    rsi,QWORD PTR [rsp+0x7c0]
    0x221135c: call   1f156d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>&)@plt>
    0x2211361: mov    rdi,rbp
    0x2211364: mov    rsi,QWORD PTR [rsp+0x5d0]
    0x221136c: call   1e41770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&)@plt>
    0x2211371: mov    rdi,rbp
    0x2211374: mov    rsi,QWORD PTR [rsp+0x5c8]
    0x221137c: call   1f9b1f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>&)@plt>
    0x2211381: mov    rdi,rbp
    0x2211384: mov    rsi,QWORD PTR [rsp+0x5c0]
    0x221138c: call   1ec24c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>&)@plt>
    0x2211391: mov    rdi,rbp
    0x2211394: mov    rsi,QWORD PTR [rsp+0x7b8]
    0x221139c: call   1ec5c40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>&)@plt>
    0x22113a1: mov    rdi,rbp
    0x22113a4: mov    rsi,QWORD PTR [rsp+0x2e0]
    0x22113ac: call   1e52020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>&)@plt>
    0x22113b1: mov    rdi,rbp
    0x22113b4: mov    rsi,QWORD PTR [rsp+0x228]
    0x22113bc: call   1e07bd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&)@plt>
    0x22113c1: mov    rdi,rbp
    0x22113c4: mov    rsi,QWORD PTR [rsp+0x5b8]
    0x22113cc: call   1e22930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>&)@plt>
    0x22113d1: mov    rdi,rbp
    0x22113d4: mov    rsi,QWORD PTR [rsp+0x28]
    0x22113d9: call   1e96be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&)@plt>
    0x22113de: mov    rdi,rbp
    0x22113e1: mov    rsi,QWORD PTR [rsp+0x5b0]
    0x22113e9: call   1e38400 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&)@plt>
    0x22113ee: mov    rdi,rbp
    0x22113f1: mov    rsi,QWORD PTR [rsp+0x4d8]
    0x22113f9: call   1fa66a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&)@plt>
    0x22113fe: mov    rdi,rbp
    0x2211401: mov    rsi,QWORD PTR [rsp+0x7b0]
    0x2211409: call   1f595b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>&)@plt>
    0x221140e: mov    rdi,rbp
    0x2211411: mov    rsi,QWORD PTR [rsp+0x260]
    0x2211419: call   1e69170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&)@plt>
    0x221141e: mov    rdi,rbp
    0x2211421: mov    rsi,QWORD PTR [rsp+0x7a8]
    0x2211429: call   1f852d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>&)@plt>
    0x221142e: mov    rdi,rbp
    0x2211431: mov    rsi,QWORD PTR [rsp+0x7a0]
    0x2211439: call   1e18070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>&)@plt>
    0x221143e: mov    rdi,rbp
    0x2211441: mov    rsi,QWORD PTR [rsp+0x468]
    0x2211449: call   1e33e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&)@plt>
    0x221144e: mov    rdi,rbp
    0x2211451: mov    rsi,QWORD PTR [rsp+0x798]
    0x2211459: call   1e18d00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>&)@plt>
    0x221145e: mov    rdi,rbp
    0x2211461: mov    rsi,QWORD PTR [rsp+0x230]
    0x2211469: call   1f8af70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&)@plt>
    0x221146e: mov    rdi,rbp
    0x2211471: mov    rsi,QWORD PTR [rsp+0x790]
    0x2211479: call   1ee7b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>&)@plt>
    0x221147e: mov    rdi,rbp
    0x2211481: mov    rsi,QWORD PTR [rsp+0x788]
    0x2211489: call   1e00ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>&)@plt>
    0x221148e: mov    rdi,rbp
    0x2211491: mov    rsi,QWORD PTR [rsp+0x4a0]
    0x2211499: call   1e4ecd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&)@plt>
    0x221149e: mov    rdi,rbp
    0x22114a1: mov    rsi,QWORD PTR [rsp+0x4b0]
    0x22114a9: call   1f140c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&)@plt>
    0x22114ae: mov    rdi,rbp
    0x22114b1: mov    rsi,QWORD PTR [rsp+0x498]
    0x22114b9: call   1e236c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&)@plt>
    0x22114be: mov    rdi,rbp
    0x22114c1: mov    rsi,QWORD PTR [rsp+0x4d0]
    0x22114c9: call   1f215f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&)@plt>
    0x22114ce: mov    rdi,rbp
    0x22114d1: mov    rsi,QWORD PTR [rsp+0x780]
    0x22114d9: call   1e65150 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>&)@plt>
    0x22114de: mov    rdi,rbp
    0x22114e1: mov    rsi,QWORD PTR [rsp+0x778]
    0x22114e9: call   1f50ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>&)@plt>
    0x22114ee: mov    rdi,rbp
    0x22114f1: mov    rsi,QWORD PTR [rsp+0x4c8]
    0x22114f9: call   1f4b220 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&)@plt>
    0x22114fe: mov    rdi,rbp
    0x2211501: mov    rsi,QWORD PTR [rsp+0x4c0]
    0x2211509: call   1e9bad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&)@plt>
    0x221150e: mov    rdi,rbp
    0x2211511: mov    rsi,QWORD PTR [rsp+0x770]
    0x2211519: call   1eef770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>&)@plt>
    0x221151e: mov    rdi,rbp
    0x2211521: mov    rsi,QWORD PTR [rsp+0x290]
    0x2211529: call   1ed4530 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&)@plt>
    0x221152e: mov    rdi,rbp
    0x2211531: mov    rsi,QWORD PTR [rsp+0x768]
    0x2211539: call   1fad8b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>&)@plt>
    0x221153e: mov    rdi,rbp
    0x2211541: mov    rsi,QWORD PTR [rsp+0x120]
    0x2211549: call   1eb8730 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&)@plt>
    0x221154e: mov    rdi,rbp
    0x2211551: mov    rsi,QWORD PTR [rsp+0x128]
    0x2211559: call   1ed1100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&)@plt>
    0x221155e: mov    rdi,rbp
    0x2211561: mov    rsi,QWORD PTR [rsp+0x2c0]
    0x2211569: call   1f37e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&)@plt>
    0x221156e: mov    rdi,rbp
    0x2211571: mov    rsi,QWORD PTR [rsp+0x130]
    0x2211579: call   1fb83e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&)@plt>
    0x221157e: mov    rdi,rbp
    0x2211581: mov    rsi,QWORD PTR [rsp+0x2d8]
    0x2211589: call   1e10980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&)@plt>
    0x221158e: mov    rdi,rbp
    0x2211591: mov    rsi,QWORD PTR [rsp+0x760]
    0x2211599: call   1f1e030 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>&)@plt>
    0x221159e: mov    rdi,rbp
    0x22115a1: mov    rsi,QWORD PTR [rsp+0x250]
    0x22115a9: call   1f279c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&)@plt>
    0x22115ae: mov    rdi,rbp
    0x22115b1: mov    rsi,QWORD PTR [rsp+0x258]
    0x22115b9: call   1f09460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&)@plt>
    0x22115be: mov    rdi,rbp
    0x22115c1: mov    rsi,QWORD PTR [rsp+0x78]
    0x22115c6: call   1f475f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&)@plt>
    0x22115cb: mov    rdi,rbp
    0x22115ce: mov    rsi,QWORD PTR [rsp+0xb0]
    0x22115d6: call   1e0b5a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&)@plt>
    0x22115db: mov    rdi,rbp
    0x22115de: mov    rsi,QWORD PTR [rsp+0xa8]
    0x22115e6: call   1e7e040 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&)@plt>
    0x22115eb: mov    rdi,rbp
    0x22115ee: mov    rsi,QWORD PTR [rsp+0x4e8]
    0x22115f6: call   1f1f3e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&)@plt>
    0x22115fb: mov    rdi,rbp
    0x22115fe: mov    rsi,QWORD PTR [rsp+0x5a8]
    0x2211606: call   1f246e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>&)@plt>
    0x221160b: mov    rdi,rbp
    0x221160e: mov    rsi,QWORD PTR [rsp+0x4f0]
    0x2211616: call   1eb71c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&)@plt>
    0x221161b: mov    rdi,rbp
    0x221161e: mov    rsi,QWORD PTR [rsp+0x4e0]
    0x2211626: call   1e6bc20 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&)@plt>
    0x221162b: mov    rdi,rbp
    0x221162e: mov    rsi,QWORD PTR [rsp+0x758]
    0x2211636: call   1fb7cf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>&)@plt>
    0x221163b: mov    rdi,rbp
    0x221163e: mov    rsi,QWORD PTR [rsp+0x8]
    0x2211643: call   1e91440 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&)@plt>
    0x2211648: mov    rdi,rbp
    0x221164b: mov    rsi,QWORD PTR [rsp+0x750]
    0x2211653: call   1e63380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>&)@plt>
    0x2211658: mov    rdi,rbp
    0x221165b: mov    rsi,QWORD PTR [rsp+0x4f8]
    0x2211663: call   1e85fd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&)@plt>
    0x2211668: mov    rdi,rbp
    0x221166b: mov    rsi,QWORD PTR [rsp+0x5a0]
    0x2211673: call   1ed5380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&)@plt>
    0x2211678: mov    rdi,rbp
    0x221167b: mov    rsi,QWORD PTR [rsp+0x40]
    0x2211680: call   1f81db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&)@plt>
    0x2211685: mov    rdi,rbp
    0x2211688: mov    rsi,r13
    0x221168b: call   1f25e70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&)@plt>
    0x2211690: mov    rdi,rbp
    0x2211693: mov    rsi,QWORD PTR [rsp+0x500]
    0x221169b: call   1e1bf00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&)@plt>
    0x22116a0: mov    rdi,rbp
    0x22116a3: mov    rsi,QWORD PTR [rsp+0x58]
    0x22116a8: call   1f0f270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&)@plt>
    0x22116ad: mov    rdi,rbp
    0x22116b0: mov    rsi,QWORD PTR [rsp+0x598]
    0x22116b8: call   1ee26c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>&)@plt>
    0x22116bd: mov    rdi,rbp
    0x22116c0: mov    rsi,QWORD PTR [rsp+0x288]
    0x22116c8: call   1f5cc80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&)@plt>
    0x22116cd: mov    rdi,rbp
    0x22116d0: mov    rsi,QWORD PTR [rsp+0x510]
    0x22116d8: call   1e7cff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&)@plt>
    0x22116dd: mov    rdi,rbp
    0x22116e0: mov    rsi,QWORD PTR [rsp+0x508]
    0x22116e8: call   1ea2590 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>&)@plt>
    0x22116ed: mov    rdi,rbp
    0x22116f0: mov    rsi,QWORD PTR [rsp+0x748]
    0x22116f8: call   1f459e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>&)@plt>
    0x22116fd: mov    rdi,rbp
    0x2211700: mov    rsi,QWORD PTR [rsp+0x740]
    0x2211708: call   1ee2c00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>&)@plt>
    0x221170d: mov    rdi,rbp
    0x2211710: mov    rsi,rbx
    0x2211713: call   1fa1530 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&)@plt>
    0x2211718: mov    rdi,rbp
    0x221171b: mov    rsi,QWORD PTR [rsp+0x560]
    0x2211723: call   1e99d00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&)@plt>
    0x2211728: mov    rdi,rbp
    0x221172b: mov    rsi,QWORD PTR [rsp+0x738]
    0x2211733: call   1e97a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>&)@plt>
    0x2211738: mov    rdi,rbp
    0x221173b: mov    rsi,QWORD PTR [rsp+0x730]
    0x2211743: call   1f884d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>&)@plt>
    0x2211748: mov    rdi,rbp
    0x221174b: mov    rsi,QWORD PTR [rsp+0x728]
    0x2211753: call   1e6b460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>&)@plt>
    0x2211758: mov    rdi,rbp
    0x221175b: mov    rsi,QWORD PTR [rsp+0x590]
    0x2211763: call   1f33cf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&)@plt>
    0x2211768: mov    rdi,rbp
    0x221176b: mov    rsi,QWORD PTR [rsp+0x588]
    0x2211773: call   1ee0270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&)@plt>
    0x2211778: mov    rdi,rbp
    0x221177b: mov    rsi,QWORD PTR [rsp+0x580]
    0x2211783: call   1f848a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>&)@plt>
    0x2211788: mov    rdi,rbp
    0x221178b: mov    rsi,QWORD PTR [rsp+0x268]
    0x2211793: call   1f49950 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&)@plt>
    0x2211798: mov    rdi,rbp
    0x221179b: mov    rsi,QWORD PTR [rsp+0x570]
    0x22117a3: call   1f71930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>&)@plt>
    0x22117a8: mov    rdi,rbp
    0x22117ab: mov    rsi,QWORD PTR [rsp+0x270]
    0x22117b3: call   1e96790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&)@plt>
    0x22117b8: mov    rdi,rbp
    0x22117bb: mov    rsi,QWORD PTR [rsp+0x2a8]
    0x22117c3: call   1f0b240 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&)@plt>
    0x22117c8: mov    rdi,rbp
    0x22117cb: mov    rsi,QWORD PTR [rsp+0x558]
    0x22117d3: call   1ed90f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&)@plt>
    0x22117d8: mov    rdi,rbp
    0x22117db: mov    rsi,QWORD PTR [rsp+0x720]
    0x22117e3: call   1eac4a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>&)@plt>
    0x22117e8: mov    rdi,rbp
    0x22117eb: mov    rsi,QWORD PTR [rsp+0x2b0]
    0x22117f3: call   1f18380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&)@plt>
    0x22117f8: mov    rdi,rbp
    0x22117fb: mov    rsi,QWORD PTR [rsp+0x2b8]
    0x2211803: call   1e242c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&)@plt>
    0x2211808: mov    rdi,rbp
    0x221180b: mov    rsi,QWORD PTR [rsp+0x550]
    0x2211813: call   1eba6a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&)@plt>
    0x2211818: mov    rdi,rbp
    0x221181b: mov    rsi,QWORD PTR [rsp+0x280]
    0x2211823: call   1e8f980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&)@plt>
    0x2211828: mov    rdi,rbp
    0x221182b: mov    rsi,QWORD PTR [rsp+0x718]
    0x2211833: call   1e0adc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>&)@plt>
    0x2211838: mov    rdi,rbp
    0x221183b: mov    rsi,QWORD PTR [rsp+0x138]
    0x2211843: call   1e78700 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&)@plt>
    0x2211848: mov    rdi,rbp
    0x221184b: mov    rsi,QWORD PTR [rsp+0x568]
    0x2211853: call   1e6b2c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>&)@plt>
    0x2211858: mov    rdi,rbp
    0x221185b: mov    rsi,QWORD PTR [rsp+0x300]
    0x2211863: call   1f85bb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>&)@plt>
    0x2211868: mov    rdi,rbp
    0x221186b: mov    rsi,QWORD PTR [rsp+0x710]
    0x2211873: call   1f2dc40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>&)@plt>
    0x2211878: mov    rdi,rbp
    0x221187b: mov    rsi,QWORD PTR [rsp+0x708]
    0x2211883: call   1e36c80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>&)@plt>
    0x2211888: mov    rdi,rbp
    0x221188b: mov    rsi,QWORD PTR [rsp+0x700]
    0x2211893: call   1f5b790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>&)@plt>
    0x2211898: mov    rdi,rbp
    0x221189b: mov    rsi,QWORD PTR [rsp+0x6f8]
    0x22118a3: call   1e4c820 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>&)@plt>
    0x22118a8: mov    rdi,rbp
    0x22118ab: mov    rsi,QWORD PTR [rsp+0x10]
    0x22118b0: call   1e9bc80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&)@plt>
    0x22118b5: add    rsp,0xa28
    0x22118bc: pop    rbx
    0x22118bd: pop    r12
    0x22118bf: pop    r13
    0x22118c1: pop    r14
    0x22118c3: pop    r15
    0x22118c5: pop    rbp
    0x22118c6: ret
    */
    xp2::unimplemented(0x220c0b0);
}

// Linux XP2 RVA 0x2212110
const Adjacency_YieldChangeCollection& Repository::GetAdjacency_YieldChangeDefinitions() const {
    return m_Adjacency_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212120
const Adjacent_AppealYieldChangeCollection& Repository::GetAdjacent_AppealYieldChangeDefinitions() const {
    return m_Adjacent_AppealYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212130
const AgendaCollection& Repository::GetAgendaDefinitions() const {
    return m_AgendaDefinitions;
}

// Linux XP2 RVA 0x2212140
const AgendaPreferredLeaderCollection& Repository::GetAgendaPreferredLeaderDefinitions() const {
    return m_AgendaPreferredLeaderDefinitions;
}

// Linux XP2 RVA 0x2212150
const AgendaTagCollection& Repository::GetAgendaTagDefinitions() const {
    return m_AgendaTagDefinitions;
}

// Linux XP2 RVA 0x2212160
const AgendaTraitCollection& Repository::GetAgendaTraitDefinitions() const {
    return m_AgendaTraitDefinitions;
}

// Linux XP2 RVA 0x2212170
const AiBuildSpecializationCollection& Repository::GetAiBuildSpecializationDefinitions() const {
    return m_AiBuildSpecializationDefinitions;
}

// Linux XP2 RVA 0x2212180
const AiEventCollection& Repository::GetAiEventDefinitions() const {
    return m_AiEventDefinitions;
}

// Linux XP2 RVA 0x2212190
const AiListCollection& Repository::GetAiListDefinitions() const {
    return m_AiListDefinitions;
}

// Linux XP2 RVA 0x22121a0
const AiOperationTypeCollection& Repository::GetAiOperationTypeDefinitions() const {
    return m_AiOperationTypeDefinitions;
}

// Linux XP2 RVA 0x22121b0
const AiScoutUseCollection& Repository::GetAiScoutUseDefinitions() const {
    return m_AiScoutUseDefinitions;
}

// Linux XP2 RVA 0x22121c0
const AllianceCollection& Repository::GetAllianceDefinitions() const {
    return m_AllianceDefinitions;
}

// Linux XP2 RVA 0x22121d0
const AllianceEffectCollection& Repository::GetAllianceEffectDefinitions() const {
    return m_AllianceEffectDefinitions;
}

// Linux XP2 RVA 0x22121e0
const AllowedMoveCollection& Repository::GetAllowedMoveDefinitions() const {
    return m_AllowedMoveDefinitions;
}

// Linux XP2 RVA 0x22121f0
const AppealHousingChangeCollection& Repository::GetAppealHousingChangeDefinitions() const {
    return m_AppealHousingChangeDefinitions;
}

// Linux XP2 RVA 0x2212200
const BarbarianAttackForceCollection& Repository::GetBarbarianAttackForceDefinitions() const {
    return m_BarbarianAttackForceDefinitions;
}

// Linux XP2 RVA 0x2212210
const BarbarianTribeCollection& Repository::GetBarbarianTribeDefinitions() const {
    return m_BarbarianTribeDefinitions;
}

// Linux XP2 RVA 0x2212220
const BarbarianTribe_ExtraUnitCollection& Repository::GetBarbarianTribe_ExtraUnitDefinitions() const {
    return m_BarbarianTribe_ExtraUnitDefinitions;
}

// Linux XP2 RVA 0x2212230
const BarbarianTribe_MapConditionCollection& Repository::GetBarbarianTribe_MapConditionDefinitions() const {
    return m_BarbarianTribe_MapConditionDefinitions;
}

// Linux XP2 RVA 0x2212240
const BarbarianTribe_MapConditionSetCollection& Repository::GetBarbarianTribe_MapConditionSetDefinitions() const {
    return m_BarbarianTribe_MapConditionSetDefinitions;
}

// Linux XP2 RVA 0x2212250
const BarbarianTribe_UnitConditionCollection& Repository::GetBarbarianTribe_UnitConditionDefinitions() const {
    return m_BarbarianTribe_UnitConditionDefinitions;
}

// Linux XP2 RVA 0x2212260
const BarbarianTribeForceCollection& Repository::GetBarbarianTribeForceDefinitions() const {
    return m_BarbarianTribeForceDefinitions;
}

// Linux XP2 RVA 0x2212270
const BarbarianTribeNameCollection& Repository::GetBarbarianTribeNameDefinitions() const {
    return m_BarbarianTribeNameDefinitions;
}

// Linux XP2 RVA 0x2212280
const BehaviorTreeCollection& Repository::GetBehaviorTreeDefinitions() const {
    return m_BehaviorTreeDefinitions;
}

// Linux XP2 RVA 0x2212290
const BeliefCollection& Repository::GetBeliefDefinitions() const {
    return m_BeliefDefinitions;
}

// Linux XP2 RVA 0x22122a0
const BeliefClassCollection& Repository::GetBeliefClassDefinitions() const {
    return m_BeliefClassDefinitions;
}

// Linux XP2 RVA 0x22122b0
const BonusMinorStartingUnitCollection& Repository::GetBonusMinorStartingUnitDefinitions() const {
    return m_BonusMinorStartingUnitDefinitions;
}

// Linux XP2 RVA 0x22122c0
const BoostCollection& Repository::GetBoostDefinitions() const {
    return m_BoostDefinitions;
}

// Linux XP2 RVA 0x22122d0
const BoostHandlerCollection& Repository::GetBoostHandlerDefinitions() const {
    return m_BoostHandlerDefinitions;
}

// Linux XP2 RVA 0x22122e0
const BoostNameCollection& Repository::GetBoostNameDefinitions() const {
    return m_BoostNameDefinitions;
}

// Linux XP2 RVA 0x22122f0
const BuildingCollection& Repository::GetBuildingDefinitions() const {
    return m_BuildingDefinitions;
}

// Linux XP2 RVA 0x2212300
const Building_BuildChargeProductionCollection& Repository::GetBuilding_BuildChargeProductionDefinitions() const {
    return m_Building_BuildChargeProductionDefinitions;
}

// Linux XP2 RVA 0x2212310
const Building_CitizenYieldChangeCollection& Repository::GetBuilding_CitizenYieldChangeDefinitions() const {
    return m_Building_CitizenYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212320
const Building_GreatPersonPointCollection& Repository::GetBuilding_GreatPersonPointDefinitions() const {
    return m_Building_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212330
const Building_GreatWorkCollection& Repository::GetBuilding_GreatWorkDefinitions() const {
    return m_Building_GreatWorkDefinitions;
}

// Linux XP2 RVA 0x2212340
const Building_ResourceCostCollection& Repository::GetBuilding_ResourceCostDefinitions() const {
    return m_Building_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2212350
const Building_TourismBomb_XP2Collection& Repository::GetBuilding_TourismBomb_XP2Definitions() const {
    return m_Building_TourismBomb_XP2Definitions;
}

// Linux XP2 RVA 0x2212360
const Building_XP2Collection& Repository::GetBuilding_XP2Definitions() const {
    return m_Building_XP2Definitions;
}

// Linux XP2 RVA 0x2212370
const Building_YieldChangeCollection& Repository::GetBuilding_YieldChangeDefinitions() const {
    return m_Building_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212380
const Building_YieldChangeBonusWithPowerCollection& Repository::GetBuilding_YieldChangeBonusWithPowerDefinitions() const {
    return m_Building_YieldChangeBonusWithPowerDefinitions;
}

// Linux XP2 RVA 0x2212390
const Building_YieldDistrictCopyCollection& Repository::GetBuilding_YieldDistrictCopyDefinitions() const {
    return m_Building_YieldDistrictCopyDefinitions;
}

// Linux XP2 RVA 0x22123a0
const Building_YieldPerEraCollection& Repository::GetBuilding_YieldPerEraDefinitions() const {
    return m_Building_YieldPerEraDefinitions;
}

// Linux XP2 RVA 0x22123b0
const BuildingConditionCollection& Repository::GetBuildingConditionDefinitions() const {
    return m_BuildingConditionDefinitions;
}

// Linux XP2 RVA 0x22123c0
const BuildingPrereqCollection& Repository::GetBuildingPrereqDefinitions() const {
    return m_BuildingPrereqDefinitions;
}

// Linux XP2 RVA 0x22123d0
const BuildingReplaceCollection& Repository::GetBuildingReplaceDefinitions() const {
    return m_BuildingReplaceDefinitions;
}

// Linux XP2 RVA 0x22123e0
const CalendarCollection& Repository::GetCalendarDefinitions() const {
    return m_CalendarDefinitions;
}

// Linux XP2 RVA 0x22123f0
const CityEventCollection& Repository::GetCityEventDefinitions() const {
    return m_CityEventDefinitions;
}

// Linux XP2 RVA 0x2212400
const CityNameCollection& Repository::GetCityNameDefinitions() const {
    return m_CityNameDefinitions;
}

// Linux XP2 RVA 0x2212410
const CivicCollection& Repository::GetCivicDefinitions() const {
    return m_CivicDefinitions;
}

// Linux XP2 RVA 0x2212420
const Civic_XP2Collection& Repository::GetCivic_XP2Definitions() const {
    return m_Civic_XP2Definitions;
}

// Linux XP2 RVA 0x2212430
const CivicPrereqCollection& Repository::GetCivicPrereqDefinitions() const {
    return m_CivicPrereqDefinitions;
}

// Linux XP2 RVA 0x2212440
const CivicRandomCostCollection& Repository::GetCivicRandomCostDefinitions() const {
    return m_CivicRandomCostDefinitions;
}

// Linux XP2 RVA 0x2212450
const CivilizationCollection& Repository::GetCivilizationDefinitions() const {
    return m_CivilizationDefinitions;
}

// Linux XP2 RVA 0x2212460
const CivilizationCitizenNameCollection& Repository::GetCivilizationCitizenNameDefinitions() const {
    return m_CivilizationCitizenNameDefinitions;
}

// Linux XP2 RVA 0x2212470
const CivilizationLeaderCollection& Repository::GetCivilizationLeaderDefinitions() const {
    return m_CivilizationLeaderDefinitions;
}

// Linux XP2 RVA 0x2212480
const CivilizationLevelCollection& Repository::GetCivilizationLevelDefinitions() const {
    return m_CivilizationLevelDefinitions;
}

// Linux XP2 RVA 0x2212490
const CivilizationTraitCollection& Repository::GetCivilizationTraitDefinitions() const {
    return m_CivilizationTraitDefinitions;
}

// Linux XP2 RVA 0x22124a0
const CoastalLowlandCollection& Repository::GetCoastalLowlandDefinitions() const {
    return m_CoastalLowlandDefinitions;
}

// Linux XP2 RVA 0x22124b0
const CommemorationModifiersCollection& Repository::GetCommemorationModifiersDefinitions() const {
    return m_CommemorationModifiersDefinitions;
}

// Linux XP2 RVA 0x22124c0
const CommemorationTypeCollection& Repository::GetCommemorationTypeDefinitions() const {
    return m_CommemorationTypeDefinitions;
}

// Linux XP2 RVA 0x22124d0
const ComplimentModifiersCollection& Repository::GetComplimentModifiersDefinitions() const {
    return m_ComplimentModifiersDefinitions;
}

// Linux XP2 RVA 0x22124e0
const CongressAiChangeCollection& Repository::GetCongressAiChangeDefinitions() const {
    return m_CongressAiChangeDefinitions;
}

// Linux XP2 RVA 0x22124f0
const ContinentCollection& Repository::GetContinentDefinitions() const {
    return m_ContinentDefinitions;
}

// Linux XP2 RVA 0x2212500
const CorporationNameCollection& Repository::GetCorporationNameDefinitions() const {
    return m_CorporationNameDefinitions;
}

// Linux XP2 RVA 0x2212510
const DealItemCollection& Repository::GetDealItemDefinitions() const {
    return m_DealItemDefinitions;
}

// Linux XP2 RVA 0x2212520
const DefeatCollection& Repository::GetDefeatDefinitions() const {
    return m_DefeatDefinitions;
}

// Linux XP2 RVA 0x2212530
const DeforestationEffectCollection& Repository::GetDeforestationEffectDefinitions() const {
    return m_DeforestationEffectDefinitions;
}

// Linux XP2 RVA 0x2212540
const DeforestationLevelCollection& Repository::GetDeforestationLevelDefinitions() const {
    return m_DeforestationLevelDefinitions;
}

// Linux XP2 RVA 0x2212550
const DifficultyCollection& Repository::GetDifficultyDefinitions() const {
    return m_DifficultyDefinitions;
}

// Linux XP2 RVA 0x2212560
const DiplomaticActionCollection& Repository::GetDiplomaticActionDefinitions() const {
    return m_DiplomaticActionDefinitions;
}

// Linux XP2 RVA 0x2212570
const DiplomaticAction_XP1Collection& Repository::GetDiplomaticAction_XP1Definitions() const {
    return m_DiplomaticAction_XP1Definitions;
}

// Linux XP2 RVA 0x2212580
const DiplomaticAction_XP2Collection& Repository::GetDiplomaticAction_XP2Definitions() const {
    return m_DiplomaticAction_XP2Definitions;
}

// Linux XP2 RVA 0x2212590
const DiplomaticStartStateCollection& Repository::GetDiplomaticStartStateDefinitions() const {
    return m_DiplomaticStartStateDefinitions;
}

// Linux XP2 RVA 0x22125a0
const DiplomaticStateCollection& Repository::GetDiplomaticStateDefinitions() const {
    return m_DiplomaticStateDefinitions;
}

// Linux XP2 RVA 0x22125b0
const DiplomaticStateActionCollection& Repository::GetDiplomaticStateActionDefinitions() const {
    return m_DiplomaticStateActionDefinitions;
}

// Linux XP2 RVA 0x22125c0
const DiplomaticStateTransitionCollection& Repository::GetDiplomaticStateTransitionDefinitions() const {
    return m_DiplomaticStateTransitionDefinitions;
}

// Linux XP2 RVA 0x22125d0
const DiplomaticTriggerCollection& Repository::GetDiplomaticTriggerDefinitions() const {
    return m_DiplomaticTriggerDefinitions;
}

// Linux XP2 RVA 0x22125e0
const DiplomaticTriggeredTransitionCollection& Repository::GetDiplomaticTriggeredTransitionDefinitions() const {
    return m_DiplomaticTriggeredTransitionDefinitions;
}

// Linux XP2 RVA 0x22125f0
const DiplomaticTriggers_RequiredStateCollection& Repository::GetDiplomaticTriggers_RequiredStateDefinitions() const {
    return m_DiplomaticTriggers_RequiredStateDefinitions;
}

// Linux XP2 RVA 0x2212600
const DiplomaticVisibilitySourceCollection& Repository::GetDiplomaticVisibilitySourceDefinitions() const {
    return m_DiplomaticVisibilitySourceDefinitions;
}

// Linux XP2 RVA 0x2212610
const DiplomaticVisibilitySource_XP1Collection& Repository::GetDiplomaticVisibilitySource_XP1Definitions() const {
    return m_DiplomaticVisibilitySource_XP1Definitions;
}

// Linux XP2 RVA 0x2212620
const DiscussionCollection& Repository::GetDiscussionDefinitions() const {
    return m_DiscussionDefinitions;
}

// Linux XP2 RVA 0x2212630
const DistrictCollection& Repository::GetDistrictDefinitions() const {
    return m_DistrictDefinitions;
}

// Linux XP2 RVA 0x2212640
const District_AdjacencyCollection& Repository::GetDistrict_AdjacencyDefinitions() const {
    return m_District_AdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212650
const District_BuildChargeProductionCollection& Repository::GetDistrict_BuildChargeProductionDefinitions() const {
    return m_District_BuildChargeProductionDefinitions;
}

// Linux XP2 RVA 0x2212660
const District_CitizenGreatPersonPointCollection& Repository::GetDistrict_CitizenGreatPersonPointDefinitions() const {
    return m_District_CitizenGreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212670
const District_CitizenYieldChangeCollection& Repository::GetDistrict_CitizenYieldChangeDefinitions() const {
    return m_District_CitizenYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212680
const District_GreatPersonPointCollection& Repository::GetDistrict_GreatPersonPointDefinitions() const {
    return m_District_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212690
const District_TradeRouteYieldCollection& Repository::GetDistrict_TradeRouteYieldDefinitions() const {
    return m_District_TradeRouteYieldDefinitions;
}

// Linux XP2 RVA 0x22126a0
const District_XP2Collection& Repository::GetDistrict_XP2Definitions() const {
    return m_District_XP2Definitions;
}

// Linux XP2 RVA 0x22126b0
const DistrictReplaceCollection& Repository::GetDistrictReplaceDefinitions() const {
    return m_DistrictReplaceDefinitions;
}

// Linux XP2 RVA 0x22126c0
const EmergencyAllianceCollection& Repository::GetEmergencyAllianceDefinitions() const {
    return m_EmergencyAllianceDefinitions;
}

// Linux XP2 RVA 0x22126d0
const EmergencyAlliance_XP2Collection& Repository::GetEmergencyAlliance_XP2Definitions() const {
    return m_EmergencyAlliance_XP2Definitions;
}

// Linux XP2 RVA 0x22126e0
const EmergencyBuffCollection& Repository::GetEmergencyBuffDefinitions() const {
    return m_EmergencyBuffDefinitions;
}

// Linux XP2 RVA 0x22126f0
const EmergencyGoalTextCollection& Repository::GetEmergencyGoalTextDefinitions() const {
    return m_EmergencyGoalTextDefinitions;
}

// Linux XP2 RVA 0x2212700
const EmergencyRewardCollection& Repository::GetEmergencyRewardDefinitions() const {
    return m_EmergencyRewardDefinitions;
}

// Linux XP2 RVA 0x2212710
const EmergencyScoreSourceCollection& Repository::GetEmergencyScoreSourceDefinitions() const {
    return m_EmergencyScoreSourceDefinitions;
}

// Linux XP2 RVA 0x2212720
const EmergencyTextCollection& Repository::GetEmergencyTextDefinitions() const {
    return m_EmergencyTextDefinitions;
}

// Linux XP2 RVA 0x2212730
const EraCollection& Repository::GetEraDefinitions() const {
    return m_EraDefinitions;
}

// Linux XP2 RVA 0x2212740
const Era_XP1Collection& Repository::GetEra_XP1Definitions() const {
    return m_Era_XP1Definitions;
}

// Linux XP2 RVA 0x2212750
const Era_XP2Collection& Repository::GetEra_XP2Definitions() const {
    return m_Era_XP2Definitions;
}

// Linux XP2 RVA 0x2212760
const ExcludedAdjacencyCollection& Repository::GetExcludedAdjacencyDefinitions() const {
    return m_ExcludedAdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212770
const ExcludedDistrictCollection& Repository::GetExcludedDistrictDefinitions() const {
    return m_ExcludedDistrictDefinitions;
}

// Linux XP2 RVA 0x2212780
const ExcludedGreatPersonClassCollection& Repository::GetExcludedGreatPersonClassDefinitions() const {
    return m_ExcludedGreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x2212790
const ExclusiveAgendaCollection& Repository::GetExclusiveAgendaDefinitions() const {
    return m_ExclusiveAgendaDefinitions;
}

// Linux XP2 RVA 0x22127a0
const FavoredReligionCollection& Repository::GetFavoredReligionDefinitions() const {
    return m_FavoredReligionDefinitions;
}

// Linux XP2 RVA 0x22127b0
const FeatureCollection& Repository::GetFeatureDefinitions() const {
    return m_FeatureDefinitions;
}

// Linux XP2 RVA 0x22127c0
const Feature_AdjacentYieldCollection& Repository::GetFeature_AdjacentYieldDefinitions() const {
    return m_Feature_AdjacentYieldDefinitions;
}

// Linux XP2 RVA 0x22127d0
const Feature_FloodplainCollection& Repository::GetFeature_FloodplainDefinitions() const {
    return m_Feature_FloodplainDefinitions;
}

// Linux XP2 RVA 0x22127e0
const Feature_RemoveCollection& Repository::GetFeature_RemoveDefinitions() const {
    return m_Feature_RemoveDefinitions;
}

// Linux XP2 RVA 0x22127f0
const Feature_UnitMovementCollection& Repository::GetFeature_UnitMovementDefinitions() const {
    return m_Feature_UnitMovementDefinitions;
}

// Linux XP2 RVA 0x2212800
const Feature_XP2Collection& Repository::GetFeature_XP2Definitions() const {
    return m_Feature_XP2Definitions;
}

// Linux XP2 RVA 0x2212810
const Feature_YieldChangeCollection& Repository::GetFeature_YieldChangeDefinitions() const {
    return m_Feature_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212820
const FlavorCollection& Repository::GetFlavorDefinitions() const {
    return m_FlavorDefinitions;
}

// Linux XP2 RVA 0x2212830
const GameSpeedCollection& Repository::GetGameSpeedDefinitions() const {
    return m_GameSpeedDefinitions;
}

// Linux XP2 RVA 0x2212840
const GameSpeed_DurationCollection& Repository::GetGameSpeed_DurationDefinitions() const {
    return m_GameSpeed_DurationDefinitions;
}

// Linux XP2 RVA 0x2212850
const GameSpeed_ScalingCollection& Repository::GetGameSpeed_ScalingDefinitions() const {
    return m_GameSpeed_ScalingDefinitions;
}

// Linux XP2 RVA 0x2212860
const GameSpeed_TurnCollection& Repository::GetGameSpeed_TurnDefinitions() const {
    return m_GameSpeed_TurnDefinitions;
}

// Linux XP2 RVA 0x2212870
const GoodyHutCollection& Repository::GetGoodyHutDefinitions() const {
    return m_GoodyHutDefinitions;
}

// Linux XP2 RVA 0x2212880
const GoodyHutSubTypeCollection& Repository::GetGoodyHutSubTypeDefinitions() const {
    return m_GoodyHutSubTypeDefinitions;
}

// Linux XP2 RVA 0x2212890
const GoodyHutSubType_XP2Collection& Repository::GetGoodyHutSubType_XP2Definitions() const {
    return m_GoodyHutSubType_XP2Definitions;
}

// Linux XP2 RVA 0x22128a0
const GossipCollection& Repository::GetGossipDefinitions() const {
    return m_GossipDefinitions;
}

// Linux XP2 RVA 0x22128b0
const GovernmentCollection& Repository::GetGovernmentDefinitions() const {
    return m_GovernmentDefinitions;
}

// Linux XP2 RVA 0x22128c0
const Government_SlotCountCollection& Repository::GetGovernment_SlotCountDefinitions() const {
    return m_Government_SlotCountDefinitions;
}

// Linux XP2 RVA 0x22128d0
const Government_XP2Collection& Repository::GetGovernment_XP2Definitions() const {
    return m_Government_XP2Definitions;
}

// Linux XP2 RVA 0x22128e0
const GovernmentBonusNameCollection& Repository::GetGovernmentBonusNameDefinitions() const {
    return m_GovernmentBonusNameDefinitions;
}

// Linux XP2 RVA 0x22128f0
const GovernmentSlotCollection& Repository::GetGovernmentSlotDefinitions() const {
    return m_GovernmentSlotDefinitions;
}

// Linux XP2 RVA 0x2212900
const GovernmentTierCollection& Repository::GetGovernmentTierDefinitions() const {
    return m_GovernmentTierDefinitions;
}

// Linux XP2 RVA 0x2212910
const GovernorCollection& Repository::GetGovernorDefinitions() const {
    return m_GovernorDefinitions;
}

// Linux XP2 RVA 0x2212920
const Governor_XP2Collection& Repository::GetGovernor_XP2Definitions() const {
    return m_Governor_XP2Definitions;
}

// Linux XP2 RVA 0x2212930
const GovernorCannotAssignCollection& Repository::GetGovernorCannotAssignDefinitions() const {
    return m_GovernorCannotAssignDefinitions;
}

// Linux XP2 RVA 0x2212940
const GovernorModifiersCollection& Repository::GetGovernorModifiersDefinitions() const {
    return m_GovernorModifiersDefinitions;
}

// Linux XP2 RVA 0x2212950
const GovernorPromotionCollection& Repository::GetGovernorPromotionDefinitions() const {
    return m_GovernorPromotionDefinitions;
}

// Linux XP2 RVA 0x2212960
const GovernorPromotionConditionCollection& Repository::GetGovernorPromotionConditionDefinitions() const {
    return m_GovernorPromotionConditionDefinitions;
}

// Linux XP2 RVA 0x2212970
const GovernorPromotionModifierCollection& Repository::GetGovernorPromotionModifierDefinitions() const {
    return m_GovernorPromotionModifierDefinitions;
}

// Linux XP2 RVA 0x2212980
const GovernorPromotionPrereqCollection& Repository::GetGovernorPromotionPrereqDefinitions() const {
    return m_GovernorPromotionPrereqDefinitions;
}

// Linux XP2 RVA 0x2212990
const GovernorPromotionSetCollection& Repository::GetGovernorPromotionSetDefinitions() const {
    return m_GovernorPromotionSetDefinitions;
}

// Linux XP2 RVA 0x22129a0
const GovernorReplaceCollection& Repository::GetGovernorReplaceDefinitions() const {
    return m_GovernorReplaceDefinitions;
}

// Linux XP2 RVA 0x22129b0
const GreatPersonClassCollection& Repository::GetGreatPersonClassDefinitions() const {
    return m_GreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x22129c0
const GreatPersonIndividualCollection& Repository::GetGreatPersonIndividualDefinitions() const {
    return m_GreatPersonIndividualDefinitions;
}

// Linux XP2 RVA 0x22129d0
const GreatWorkCollection& Repository::GetGreatWorkDefinitions() const {
    return m_GreatWorkDefinitions;
}

// Linux XP2 RVA 0x22129e0
const GreatWork_ImprovementTypeCollection& Repository::GetGreatWork_ImprovementTypeDefinitions() const {
    return m_GreatWork_ImprovementTypeDefinitions;
}

// Linux XP2 RVA 0x22129f0
const GreatWork_MODECollection& Repository::GetGreatWork_MODEDefinitions() const {
    return m_GreatWork_MODEDefinitions;
}

// Linux XP2 RVA 0x2212a00
const GreatWork_ValidSubTypeCollection& Repository::GetGreatWork_ValidSubTypeDefinitions() const {
    return m_GreatWork_ValidSubTypeDefinitions;
}

// Linux XP2 RVA 0x2212a10
const GreatWork_YieldChangeCollection& Repository::GetGreatWork_YieldChangeDefinitions() const {
    return m_GreatWork_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212a20
const GreatWorkModifierCollection& Repository::GetGreatWorkModifierDefinitions() const {
    return m_GreatWorkModifierDefinitions;
}

// Linux XP2 RVA 0x2212a30
const GreatWorkObjectTypeCollection& Repository::GetGreatWorkObjectTypeDefinitions() const {
    return m_GreatWorkObjectTypeDefinitions;
}

// Linux XP2 RVA 0x2212a40
const GreatWorkSlotTypeCollection& Repository::GetGreatWorkSlotTypeDefinitions() const {
    return m_GreatWorkSlotTypeDefinitions;
}

// Linux XP2 RVA 0x2212a50
const HappinessCollection& Repository::GetHappinessDefinitions() const {
    return m_HappinessDefinitions;
}

// Linux XP2 RVA 0x2212a60
const Happiness_XP1Collection& Repository::GetHappiness_XP1Definitions() const {
    return m_Happiness_XP1Definitions;
}

// Linux XP2 RVA 0x2212a70
const HeroClassCollection& Repository::GetHeroClassDefinitions() const {
    return m_HeroClassDefinitions;
}

// Linux XP2 RVA 0x2212a80
const HeroClassProgressionCollection& Repository::GetHeroClassProgressionDefinitions() const {
    return m_HeroClassProgressionDefinitions;
}

// Linux XP2 RVA 0x2212a90
const HeroClassUnitCommandCollection& Repository::GetHeroClassUnitCommandDefinitions() const {
    return m_HeroClassUnitCommandDefinitions;
}

// Linux XP2 RVA 0x2212aa0
const ImprovementCollection& Repository::GetImprovementDefinitions() const {
    return m_ImprovementDefinitions;
}

// Linux XP2 RVA 0x2212ab0
const Improvement_AdjacencyCollection& Repository::GetImprovement_AdjacencyDefinitions() const {
    return m_Improvement_AdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212ac0
const Improvement_BonusYieldChangeCollection& Repository::GetImprovement_BonusYieldChangeDefinitions() const {
    return m_Improvement_BonusYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212ad0
const Improvement_InvalidAdjacentFeatureCollection& Repository::GetImprovement_InvalidAdjacentFeatureDefinitions() const {
    return m_Improvement_InvalidAdjacentFeatureDefinitions;
}

// Linux XP2 RVA 0x2212ae0
const Improvement_MODECollection& Repository::GetImprovement_MODEDefinitions() const {
    return m_Improvement_MODEDefinitions;
}

// Linux XP2 RVA 0x2212af0
const Improvement_TourismCollection& Repository::GetImprovement_TourismDefinitions() const {
    return m_Improvement_TourismDefinitions;
}

// Linux XP2 RVA 0x2212b00
const Improvement_ValidAdjacentResourceCollection& Repository::GetImprovement_ValidAdjacentResourceDefinitions() const {
    return m_Improvement_ValidAdjacentResourceDefinitions;
}

// Linux XP2 RVA 0x2212b10
const Improvement_ValidAdjacentTerrainCollection& Repository::GetImprovement_ValidAdjacentTerrainDefinitions() const {
    return m_Improvement_ValidAdjacentTerrainDefinitions;
}

// Linux XP2 RVA 0x2212b20
const Improvement_ValidBuildUnitCollection& Repository::GetImprovement_ValidBuildUnitDefinitions() const {
    return m_Improvement_ValidBuildUnitDefinitions;
}

// Linux XP2 RVA 0x2212b30
const Improvement_ValidFeatureCollection& Repository::GetImprovement_ValidFeatureDefinitions() const {
    return m_Improvement_ValidFeatureDefinitions;
}

// Linux XP2 RVA 0x2212b40
const Improvement_ValidResourceCollection& Repository::GetImprovement_ValidResourceDefinitions() const {
    return m_Improvement_ValidResourceDefinitions;
}

// Linux XP2 RVA 0x2212b50
const Improvement_ValidTerrainCollection& Repository::GetImprovement_ValidTerrainDefinitions() const {
    return m_Improvement_ValidTerrainDefinitions;
}

// Linux XP2 RVA 0x2212b60
const Improvement_XP2Collection& Repository::GetImprovement_XP2Definitions() const {
    return m_Improvement_XP2Definitions;
}

// Linux XP2 RVA 0x2212b70
const Improvement_YieldChangeCollection& Repository::GetImprovement_YieldChangeDefinitions() const {
    return m_Improvement_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212b80
const Improvement_YieldsOutsideTerritoryCollection& Repository::GetImprovement_YieldsOutsideTerritoryDefinitions() const {
    return m_Improvement_YieldsOutsideTerritoryDefinitions;
}

// Linux XP2 RVA 0x2212b90
const KindCollection& Repository::GetKindDefinitions() const {
    return m_KindDefinitions;
}

// Linux XP2 RVA 0x2212ba0
const LeaderCollection& Repository::GetLeaderDefinitions() const {
    return m_LeaderDefinitions;
}

// Linux XP2 RVA 0x2212bb0
const Leader_XP2Collection& Repository::GetLeader_XP2Definitions() const {
    return m_Leader_XP2Definitions;
}

// Linux XP2 RVA 0x2212bc0
const LeaderTraitCollection& Repository::GetLeaderTraitDefinitions() const {
    return m_LeaderTraitDefinitions;
}

// Linux XP2 RVA 0x2212bd0
const LoyaltyLevelCollection& Repository::GetLoyaltyLevelDefinitions() const {
    return m_LoyaltyLevelDefinitions;
}

// Linux XP2 RVA 0x2212be0
const MajorStartingUnitCollection& Repository::GetMajorStartingUnitDefinitions() const {
    return m_MajorStartingUnitDefinitions;
}

// Linux XP2 RVA 0x2212bf0
const MapCollection& Repository::GetMapDefinitions() const {
    return m_MapDefinitions;
}

// Linux XP2 RVA 0x2212c00
const Map_GreatPersonClassCollection& Repository::GetMap_GreatPersonClassDefinitions() const {
    return m_Map_GreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x2212c10
const Map_XP2Collection& Repository::GetMap_XP2Definitions() const {
    return m_Map_XP2Definitions;
}

// Linux XP2 RVA 0x2212c20
const MapTemperatureCollection& Repository::GetMapTemperatureDefinitions() const {
    return m_MapTemperatureDefinitions;
}

// Linux XP2 RVA 0x2212c30
const MinorCivBonusCollection& Repository::GetMinorCivBonusDefinitions() const {
    return m_MinorCivBonusDefinitions;
}

// Linux XP2 RVA 0x2212c40
const MomentCollection& Repository::GetMomentDefinitions() const {
    return m_MomentDefinitions;
}

// Linux XP2 RVA 0x2212c50
const MomentDataTypeCollection& Repository::GetMomentDataTypeDefinitions() const {
    return m_MomentDataTypeDefinitions;
}

// Linux XP2 RVA 0x2212c60
const MomentIllustrationCollection& Repository::GetMomentIllustrationDefinitions() const {
    return m_MomentIllustrationDefinitions;
}

// Linux XP2 RVA 0x2212c70
const MomentIllustrationTypeCollection& Repository::GetMomentIllustrationTypeDefinitions() const {
    return m_MomentIllustrationTypeDefinitions;
}

// Linux XP2 RVA 0x2212c80
const MonthCollection& Repository::GetMonthDefinitions() const {
    return m_MonthDefinitions;
}

// Linux XP2 RVA 0x2212c90
const MutuallyExclusiveBuildingCollection& Repository::GetMutuallyExclusiveBuildingDefinitions() const {
    return m_MutuallyExclusiveBuildingDefinitions;
}

// Linux XP2 RVA 0x2212ca0
const MutuallyExclusiveDistrictCollection& Repository::GetMutuallyExclusiveDistrictDefinitions() const {
    return m_MutuallyExclusiveDistrictDefinitions;
}

// Linux XP2 RVA 0x2212cb0
const NamedDesertCollection& Repository::GetNamedDesertDefinitions() const {
    return m_NamedDesertDefinitions;
}

// Linux XP2 RVA 0x2212cc0
const NamedDesertCivilizationCollection& Repository::GetNamedDesertCivilizationDefinitions() const {
    return m_NamedDesertCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212cd0
const NamedLakeCollection& Repository::GetNamedLakeDefinitions() const {
    return m_NamedLakeDefinitions;
}

// Linux XP2 RVA 0x2212ce0
const NamedLakeCivilizationCollection& Repository::GetNamedLakeCivilizationDefinitions() const {
    return m_NamedLakeCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212cf0
const NamedMountainCollection& Repository::GetNamedMountainDefinitions() const {
    return m_NamedMountainDefinitions;
}

// Linux XP2 RVA 0x2212d00
const NamedMountainCivilizationCollection& Repository::GetNamedMountainCivilizationDefinitions() const {
    return m_NamedMountainCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d10
const NamedOceanCollection& Repository::GetNamedOceanDefinitions() const {
    return m_NamedOceanDefinitions;
}

// Linux XP2 RVA 0x2212d20
const NamedOceanCivilizationCollection& Repository::GetNamedOceanCivilizationDefinitions() const {
    return m_NamedOceanCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d30
const NamedRiverCollection& Repository::GetNamedRiverDefinitions() const {
    return m_NamedRiverDefinitions;
}

// Linux XP2 RVA 0x2212d40
const NamedRiverCivilizationCollection& Repository::GetNamedRiverCivilizationDefinitions() const {
    return m_NamedRiverCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d50
const NamedSeaCollection& Repository::GetNamedSeaDefinitions() const {
    return m_NamedSeaDefinitions;
}

// Linux XP2 RVA 0x2212d60
const NamedSeaCivilizationCollection& Repository::GetNamedSeaCivilizationDefinitions() const {
    return m_NamedSeaCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d70
const NamedVolcanoCollection& Repository::GetNamedVolcanoDefinitions() const {
    return m_NamedVolcanoDefinitions;
}

// Linux XP2 RVA 0x2212d80
const NamedVolcanoCivilizationCollection& Repository::GetNamedVolcanoCivilizationDefinitions() const {
    return m_NamedVolcanoCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d90
const NodeDefinitionCollection& Repository::GetNodeDefinitionDefinitions() const {
    return m_NodeDefinitionDefinitions;
}

// Linux XP2 RVA 0x2212da0
const NotificationCollection& Repository::GetNotificationDefinitions() const {
    return m_NotificationDefinitions;
}

// Linux XP2 RVA 0x2212db0
const ObsoletePolicyCollection& Repository::GetObsoletePolicyDefinitions() const {
    return m_ObsoletePolicyDefinitions;
}

// Linux XP2 RVA 0x2212dc0
const PlotEvalConditionCollection& Repository::GetPlotEvalConditionDefinitions() const {
    return m_PlotEvalConditionDefinitions;
}

// Linux XP2 RVA 0x2212dd0
const PolicyCollection& Repository::GetPolicyDefinitions() const {
    return m_PolicyDefinitions;
}

// Linux XP2 RVA 0x2212de0
const Policy_GovernmentExclusive_XP2Collection& Repository::GetPolicy_GovernmentExclusive_XP2Definitions() const {
    return m_Policy_GovernmentExclusive_XP2Definitions;
}

// Linux XP2 RVA 0x2212df0
const Policy_XP1Collection& Repository::GetPolicy_XP1Definitions() const {
    return m_Policy_XP1Definitions;
}

// Linux XP2 RVA 0x2212e00
const PolicyModifierCollection& Repository::GetPolicyModifierDefinitions() const {
    return m_PolicyModifierDefinitions;
}

// Linux XP2 RVA 0x2212e10
const PrevailingWindCollection& Repository::GetPrevailingWindDefinitions() const {
    return m_PrevailingWindDefinitions;
}

// Linux XP2 RVA 0x2212e20
const ProjectCollection& Repository::GetProjectDefinitions() const {
    return m_ProjectDefinitions;
}

// Linux XP2 RVA 0x2212e30
const Project_BuildingCostCollection& Repository::GetProject_BuildingCostDefinitions() const {
    return m_Project_BuildingCostDefinitions;
}

// Linux XP2 RVA 0x2212e40
const Project_GreatPersonPointCollection& Repository::GetProject_GreatPersonPointDefinitions() const {
    return m_Project_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212e50
const Project_MODECollection& Repository::GetProject_MODEDefinitions() const {
    return m_Project_MODEDefinitions;
}

// Linux XP2 RVA 0x2212e60
const Project_ResourceCostCollection& Repository::GetProject_ResourceCostDefinitions() const {
    return m_Project_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2212e70
const Project_XP1Collection& Repository::GetProject_XP1Definitions() const {
    return m_Project_XP1Definitions;
}

// Linux XP2 RVA 0x2212e80
const Project_XP2Collection& Repository::GetProject_XP2Definitions() const {
    return m_Project_XP2Definitions;
}

// Linux XP2 RVA 0x2212e90
const Project_YieldConversionCollection& Repository::GetProject_YieldConversionDefinitions() const {
    return m_Project_YieldConversionDefinitions;
}

// Linux XP2 RVA 0x2212ea0
const ProjectPrereqCollection& Repository::GetProjectPrereqDefinitions() const {
    return m_ProjectPrereqDefinitions;
}

// Linux XP2 RVA 0x2212eb0
const ProposalBlockerCollection& Repository::GetProposalBlockerDefinitions() const {
    return m_ProposalBlockerDefinitions;
}

// Linux XP2 RVA 0x2212ec0
const ProposalTypeCollection& Repository::GetProposalTypeDefinitions() const {
    return m_ProposalTypeDefinitions;
}

// Linux XP2 RVA 0x2212ed0
const PseudoYieldCollection& Repository::GetPseudoYieldDefinitions() const {
    return m_PseudoYieldDefinitions;
}

// Linux XP2 RVA 0x2212ee0
const QuestCollection& Repository::GetQuestDefinitions() const {
    return m_QuestDefinitions;
}

// Linux XP2 RVA 0x2212ef0
const RandomAgendaCollection& Repository::GetRandomAgendaDefinitions() const {
    return m_RandomAgendaDefinitions;
}

// Linux XP2 RVA 0x2212f00
const RandomAgenda_XP2Collection& Repository::GetRandomAgenda_XP2Definitions() const {
    return m_RandomAgenda_XP2Definitions;
}

// Linux XP2 RVA 0x2212f10
const RandomAgendaCivicTagCollection& Repository::GetRandomAgendaCivicTagDefinitions() const {
    return m_RandomAgendaCivicTagDefinitions;
}

// Linux XP2 RVA 0x2212f20
const RandomAgendaEraTagCollection& Repository::GetRandomAgendaEraTagDefinitions() const {
    return m_RandomAgendaEraTagDefinitions;
}

// Linux XP2 RVA 0x2212f30
const RandomAgendaForCivicCollection& Repository::GetRandomAgendaForCivicDefinitions() const {
    return m_RandomAgendaForCivicDefinitions;
}

// Linux XP2 RVA 0x2212f40
const RandomAgendaInEraCollection& Repository::GetRandomAgendaInEraDefinitions() const {
    return m_RandomAgendaInEraDefinitions;
}

// Linux XP2 RVA 0x2212f50
const RandomEventCollection& Repository::GetRandomEventDefinitions() const {
    return m_RandomEventDefinitions;
}

// Linux XP2 RVA 0x2212f60
const RandomEvent_DamageCollection& Repository::GetRandomEvent_DamageDefinitions() const {
    return m_RandomEvent_DamageDefinitions;
}

// Linux XP2 RVA 0x2212f70
const RandomEvent_DamagedUnitCollection& Repository::GetRandomEvent_DamagedUnitDefinitions() const {
    return m_RandomEvent_DamagedUnitDefinitions;
}

// Linux XP2 RVA 0x2212f80
const RandomEvent_FeatureCollection& Repository::GetRandomEvent_FeatureDefinitions() const {
    return m_RandomEvent_FeatureDefinitions;
}

// Linux XP2 RVA 0x2212f90
const RandomEvent_FrequencyCollection& Repository::GetRandomEvent_FrequencyDefinitions() const {
    return m_RandomEvent_FrequencyDefinitions;
}

// Linux XP2 RVA 0x2212fa0
const RandomEvent_ImprovementPlacementCollection& Repository::GetRandomEvent_ImprovementPlacementDefinitions() const {
    return m_RandomEvent_ImprovementPlacementDefinitions;
}

// Linux XP2 RVA 0x2212fb0
const RandomEvent_NotificationCollection& Repository::GetRandomEvent_NotificationDefinitions() const {
    return m_RandomEvent_NotificationDefinitions;
}

// Linux XP2 RVA 0x2212fc0
const RandomEvent_PillagedBuildingCollection& Repository::GetRandomEvent_PillagedBuildingDefinitions() const {
    return m_RandomEvent_PillagedBuildingDefinitions;
}

// Linux XP2 RVA 0x2212fd0
const RandomEvent_PillagedDistrictCollection& Repository::GetRandomEvent_PillagedDistrictDefinitions() const {
    return m_RandomEvent_PillagedDistrictDefinitions;
}

// Linux XP2 RVA 0x2212fe0
const RandomEvent_PillagedImprovementCollection& Repository::GetRandomEvent_PillagedImprovementDefinitions() const {
    return m_RandomEvent_PillagedImprovementDefinitions;
}

// Linux XP2 RVA 0x2212ff0
const RandomEvent_TerrainCollection& Repository::GetRandomEvent_TerrainDefinitions() const {
    return m_RandomEvent_TerrainDefinitions;
}

// Linux XP2 RVA 0x2213000
const RandomEvent_YieldCollection& Repository::GetRandomEvent_YieldDefinitions() const {
    return m_RandomEvent_YieldDefinitions;
}

// Linux XP2 RVA 0x2213010
const RealismSettingCollection& Repository::GetRealismSettingDefinitions() const {
    return m_RealismSettingDefinitions;
}

// Linux XP2 RVA 0x2213020
const ReligionCollection& Repository::GetReligionDefinitions() const {
    return m_ReligionDefinitions;
}

// Linux XP2 RVA 0x2213030
const ResolutionCollection& Repository::GetResolutionDefinitions() const {
    return m_ResolutionDefinitions;
}

// Linux XP2 RVA 0x2213040
const ResolutionEffectCollection& Repository::GetResolutionEffectDefinitions() const {
    return m_ResolutionEffectDefinitions;
}

// Linux XP2 RVA 0x2213050
const ResourceCollection& Repository::GetResourceDefinitions() const {
    return m_ResourceDefinitions;
}

// Linux XP2 RVA 0x2213060
const Resource_ConditionCollection& Repository::GetResource_ConditionDefinitions() const {
    return m_Resource_ConditionDefinitions;
}

// Linux XP2 RVA 0x2213070
const Resource_ConsumptionCollection& Repository::GetResource_ConsumptionDefinitions() const {
    return m_Resource_ConsumptionDefinitions;
}

// Linux XP2 RVA 0x2213080
const Resource_DistributionCollection& Repository::GetResource_DistributionDefinitions() const {
    return m_Resource_DistributionDefinitions;
}

// Linux XP2 RVA 0x2213090
const Resource_HarvestCollection& Repository::GetResource_HarvestDefinitions() const {
    return m_Resource_HarvestDefinitions;
}

// Linux XP2 RVA 0x22130a0
const Resource_SeaLuxuryCollection& Repository::GetResource_SeaLuxuryDefinitions() const {
    return m_Resource_SeaLuxuryDefinitions;
}

// Linux XP2 RVA 0x22130b0
const Resource_SeaStrategicCollection& Repository::GetResource_SeaStrategicDefinitions() const {
    return m_Resource_SeaStrategicDefinitions;
}

// Linux XP2 RVA 0x22130c0
const Resource_TradeRouteYieldCollection& Repository::GetResource_TradeRouteYieldDefinitions() const {
    return m_Resource_TradeRouteYieldDefinitions;
}

// Linux XP2 RVA 0x22130d0
const Resource_ValidFeatureCollection& Repository::GetResource_ValidFeatureDefinitions() const {
    return m_Resource_ValidFeatureDefinitions;
}

// Linux XP2 RVA 0x22130e0
const Resource_YieldChangeCollection& Repository::GetResource_YieldChangeDefinitions() const {
    return m_Resource_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x22130f0
const ResourceCorporationCollection& Repository::GetResourceCorporationDefinitions() const {
    return m_ResourceCorporationDefinitions;
}

// Linux XP2 RVA 0x2213100
const ResourceIndustryCollection& Repository::GetResourceIndustryDefinitions() const {
    return m_ResourceIndustryDefinitions;
}

// Linux XP2 RVA 0x2213110
const RouteCollection& Repository::GetRouteDefinitions() const {
    return m_RouteDefinitions;
}

// Linux XP2 RVA 0x2213120
const Route_ResourceCostCollection& Repository::GetRoute_ResourceCostDefinitions() const {
    return m_Route_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2213130
const Route_ValidBuildUnitCollection& Repository::GetRoute_ValidBuildUnitDefinitions() const {
    return m_Route_ValidBuildUnitDefinitions;
}

// Linux XP2 RVA 0x2213140
const Route_XP2Collection& Repository::GetRoute_XP2Definitions() const {
    return m_Route_XP2Definitions;
}

// Linux XP2 RVA 0x2213150
const SavingTypeCollection& Repository::GetSavingTypeDefinitions() const {
    return m_SavingTypeDefinitions;
}

// Linux XP2 RVA 0x2213160
const ScenarioSpecificCommandCollection& Repository::GetScenarioSpecificCommandDefinitions() const {
    return m_ScenarioSpecificCommandDefinitions;
}

// Linux XP2 RVA 0x2213170
const ScoringCategoryCollection& Repository::GetScoringCategoryDefinitions() const {
    return m_ScoringCategoryDefinitions;
}

// Linux XP2 RVA 0x2213180
const ScoringLineItemCollection& Repository::GetScoringLineItemDefinitions() const {
    return m_ScoringLineItemDefinitions;
}

// Linux XP2 RVA 0x2213190
const SeasonCollection& Repository::GetSeasonDefinitions() const {
    return m_SeasonDefinitions;
}

// Linux XP2 RVA 0x22131a0
const SecretSocietyCollection& Repository::GetSecretSocietyDefinitions() const {
    return m_SecretSocietyDefinitions;
}

// Linux XP2 RVA 0x22131b0
const SettlementPreferenceCollection& Repository::GetSettlementPreferenceDefinitions() const {
    return m_SettlementPreferenceDefinitions;
}

// Linux XP2 RVA 0x22131c0
const StartBiasFeatureCollection& Repository::GetStartBiasFeatureDefinitions() const {
    return m_StartBiasFeatureDefinitions;
}

// Linux XP2 RVA 0x22131d0
const StartBiasResourceCollection& Repository::GetStartBiasResourceDefinitions() const {
    return m_StartBiasResourceDefinitions;
}

// Linux XP2 RVA 0x22131e0
const StartBiasRiverCollection& Repository::GetStartBiasRiverDefinitions() const {
    return m_StartBiasRiverDefinitions;
}

// Linux XP2 RVA 0x22131f0
const StartBiasTerrainCollection& Repository::GetStartBiasTerrainDefinitions() const {
    return m_StartBiasTerrainDefinitions;
}

// Linux XP2 RVA 0x2213200
const StartEraCollection& Repository::GetStartEraDefinitions() const {
    return m_StartEraDefinitions;
}

// Linux XP2 RVA 0x2213210
const StartEra_XP2Collection& Repository::GetStartEra_XP2Definitions() const {
    return m_StartEra_XP2Definitions;
}

// Linux XP2 RVA 0x2213220
const StartingBoostedCivicCollection& Repository::GetStartingBoostedCivicDefinitions() const {
    return m_StartingBoostedCivicDefinitions;
}

// Linux XP2 RVA 0x2213230
const StartingBoostedTechnologyCollection& Repository::GetStartingBoostedTechnologyDefinitions() const {
    return m_StartingBoostedTechnologyDefinitions;
}

// Linux XP2 RVA 0x2213240
const StartingBuildingCollection& Repository::GetStartingBuildingDefinitions() const {
    return m_StartingBuildingDefinitions;
}

// Linux XP2 RVA 0x2213250
const StartingCivicCollection& Repository::GetStartingCivicDefinitions() const {
    return m_StartingCivicDefinitions;
}

// Linux XP2 RVA 0x2213260
const StartingGovernmentCollection& Repository::GetStartingGovernmentDefinitions() const {
    return m_StartingGovernmentDefinitions;
}

// Linux XP2 RVA 0x2213270
const StrategyCollection& Repository::GetStrategyDefinitions() const {
    return m_StrategyDefinitions;
}

// Linux XP2 RVA 0x2213280
const Strategy_PriorityCollection& Repository::GetStrategy_PriorityDefinitions() const {
    return m_Strategy_PriorityDefinitions;
}

// Linux XP2 RVA 0x2213290
const Strategy_YieldPriorityCollection& Repository::GetStrategy_YieldPriorityDefinitions() const {
    return m_Strategy_YieldPriorityDefinitions;
}

// Linux XP2 RVA 0x22132a0
const StrategyConditionCollection& Repository::GetStrategyConditionDefinitions() const {
    return m_StrategyConditionDefinitions;
}

// Linux XP2 RVA 0x22132b0
const TargetTypeCollection& Repository::GetTargetTypeDefinitions() const {
    return m_TargetTypeDefinitions;
}

// Linux XP2 RVA 0x22132c0
const TechnologyCollection& Repository::GetTechnologyDefinitions() const {
    return m_TechnologyDefinitions;
}

// Linux XP2 RVA 0x22132d0
const Technology_XP2Collection& Repository::GetTechnology_XP2Definitions() const {
    return m_Technology_XP2Definitions;
}

// Linux XP2 RVA 0x22132e0
const TechnologyPrereqCollection& Repository::GetTechnologyPrereqDefinitions() const {
    return m_TechnologyPrereqDefinitions;
}

// Linux XP2 RVA 0x22132f0
const TechnologyRandomCostCollection& Repository::GetTechnologyRandomCostDefinitions() const {
    return m_TechnologyRandomCostDefinitions;
}

// Linux XP2 RVA 0x2213300
const TerrainCollection& Repository::GetTerrainDefinitions() const {
    return m_TerrainDefinitions;
}

// Linux XP2 RVA 0x2213310
const Terrain_YieldChangeCollection& Repository::GetTerrain_YieldChangeDefinitions() const {
    return m_Terrain_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2213320
const TerrainClassCollection& Repository::GetTerrainClassDefinitions() const {
    return m_TerrainClassDefinitions;
}

// Linux XP2 RVA 0x2213330
const TraitCollection& Repository::GetTraitDefinitions() const {
    return m_TraitDefinitions;
}

// Linux XP2 RVA 0x2213340
const TraitModifierCollection& Repository::GetTraitModifierDefinitions() const {
    return m_TraitModifierDefinitions;
}

// Linux XP2 RVA 0x2213350
const TriggeredBehaviorTreeCollection& Repository::GetTriggeredBehaviorTreeDefinitions() const {
    return m_TriggeredBehaviorTreeDefinitions;
}

// Linux XP2 RVA 0x2213360
const TurnPhaseCollection& Repository::GetTurnPhaseDefinitions() const {
    return m_TurnPhaseDefinitions;
}

// Linux XP2 RVA 0x2213370
const TurnSegmentCollection& Repository::GetTurnSegmentDefinitions() const {
    return m_TurnSegmentDefinitions;
}

// Linux XP2 RVA 0x2213380
const TurnTimerCollection& Repository::GetTurnTimerDefinitions() const {
    return m_TurnTimerDefinitions;
}

// Linux XP2 RVA 0x2213390
const TypeCollection& Repository::GetTypeDefinitions() const {
    return m_TypeDefinitions;
}

// Linux XP2 RVA 0x22133a0
const UnitCollection& Repository::GetUnitDefinitions() const {
    return m_UnitDefinitions;
}

// Linux XP2 RVA 0x22133b0
const Unit_BuildingPrereqCollection& Repository::GetUnit_BuildingPrereqDefinitions() const {
    return m_Unit_BuildingPrereqDefinitions;
}

// Linux XP2 RVA 0x22133c0
const Unit_MODECollection& Repository::GetUnit_MODEDefinitions() const {
    return m_Unit_MODEDefinitions;
}

// Linux XP2 RVA 0x22133d0
const Unit_RebellionTagCollection& Repository::GetUnit_RebellionTagDefinitions() const {
    return m_Unit_RebellionTagDefinitions;
}

// Linux XP2 RVA 0x22133e0
const Unit_RockbandResult_XP2Collection& Repository::GetUnit_RockbandResult_XP2Definitions() const {
    return m_Unit_RockbandResult_XP2Definitions;
}

// Linux XP2 RVA 0x22133f0
const Unit_XP2Collection& Repository::GetUnit_XP2Definitions() const {
    return m_Unit_XP2Definitions;
}

// Linux XP2 RVA 0x2213400
const UnitAbilityCollection& Repository::GetUnitAbilityDefinitions() const {
    return m_UnitAbilityDefinitions;
}

// Linux XP2 RVA 0x2213410
const UnitAbilityModifierCollection& Repository::GetUnitAbilityModifierDefinitions() const {
    return m_UnitAbilityModifierDefinitions;
}

// Linux XP2 RVA 0x2213420
const UnitAiInfoCollection& Repository::GetUnitAiInfoDefinitions() const {
    return m_UnitAiInfoDefinitions;
}

// Linux XP2 RVA 0x2213430
const UnitAiTypeCollection& Repository::GetUnitAiTypeDefinitions() const {
    return m_UnitAiTypeDefinitions;
}

// Linux XP2 RVA 0x2213440
const UnitCaptureCollection& Repository::GetUnitCaptureDefinitions() const {
    return m_UnitCaptureDefinitions;
}

// Linux XP2 RVA 0x2213450
const UnitCommandCollection& Repository::GetUnitCommandDefinitions() const {
    return m_UnitCommandDefinitions;
}

// Linux XP2 RVA 0x2213460
const UnitOperationCollection& Repository::GetUnitOperationDefinitions() const {
    return m_UnitOperationDefinitions;
}

// Linux XP2 RVA 0x2213470
const UnitOperation_XP2Collection& Repository::GetUnitOperation_XP2Definitions() const {
    return m_UnitOperation_XP2Definitions;
}

// Linux XP2 RVA 0x2213480
const UnitPromotionCollection& Repository::GetUnitPromotionDefinitions() const {
    return m_UnitPromotionDefinitions;
}

// Linux XP2 RVA 0x2213490
const UnitPromotionClassCollection& Repository::GetUnitPromotionClassDefinitions() const {
    return m_UnitPromotionClassDefinitions;
}

// Linux XP2 RVA 0x22134a0
const UnitPromotionPrereqCollection& Repository::GetUnitPromotionPrereqDefinitions() const {
    return m_UnitPromotionPrereqDefinitions;
}

// Linux XP2 RVA 0x22134b0
const UnitReplaceCollection& Repository::GetUnitReplaceDefinitions() const {
    return m_UnitReplaceDefinitions;
}

// Linux XP2 RVA 0x22134c0
const UnitRetreat_XP1Collection& Repository::GetUnitRetreat_XP1Definitions() const {
    return m_UnitRetreat_XP1Definitions;
}

// Linux XP2 RVA 0x22134d0
const UnitUpgradeCollection& Repository::GetUnitUpgradeDefinitions() const {
    return m_UnitUpgradeDefinitions;
}

// Linux XP2 RVA 0x22134e0
const VictoryCollection& Repository::GetVictoryDefinitions() const {
    return m_VictoryDefinitions;
}

// Linux XP2 RVA 0x22134f0
const VisibilityCollection& Repository::GetVisibilityDefinitions() const {
    return m_VisibilityDefinitions;
}

// Linux XP2 RVA 0x2213500
const Visibility_XP2Collection& Repository::GetVisibility_XP2Definitions() const {
    return m_Visibility_XP2Definitions;
}

// Linux XP2 RVA 0x2213510
const VotingBlockerCollection& Repository::GetVotingBlockerDefinitions() const {
    return m_VotingBlockerDefinitions;
}

// Linux XP2 RVA 0x2213520
const WarCollection& Repository::GetWarDefinitions() const {
    return m_WarDefinitions;
}

// Linux XP2 RVA 0x2213530
const WMDCollection& Repository::GetWMDDefinitions() const {
    return m_WMDDefinitions;
}

// Linux XP2 RVA 0x2213540
const YieldCollection& Repository::GetYieldDefinitions() const {
    return m_YieldDefinitions;
}

} // namespace GameCore::Definition
