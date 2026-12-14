#include "c6/builder/builder_operations.hpp"
#include "c6/influence/influence.hpp"
#include "c6/policies/policies.hpp"
#include "c6/growth.hpp"
#include "c6/stockpile.hpp"
#include "GameCore/Definition/belief_class.hpp"
#include "GameCore/Definition/month.hpp"
#include "GameCore/Definition/season.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/ai_operation_type.hpp"
#include "GameCore/Definition/ai_scout_use.hpp"
#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/barbarian_tribe.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/building_great_work.hpp"
#include "GameCore/Definition/building_tourism_bomb_xp2.hpp"
#include "GameCore/Definition/civic_prereq.hpp"
#include "GameCore/Definition/civic_xp2.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/civilization_citizen_name.hpp"
#include "GameCore/Definition/civilization_level.hpp"
#include "GameCore/Definition/coastal_lowland.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/deal_item.hpp"
#include "GameCore/Definition/defeat.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"
#include "GameCore/Definition/diplomatic_action_xp1.hpp"
#include "GameCore/Definition/diplomatic_action_xp2.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"
#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "GameCore/Definition/diplomatic_visibility_source_xp1.hpp"
#include "GameCore/Definition/discussion.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/district_replace.hpp"
#include "GameCore/Definition/district_xp2.hpp"
#include "GameCore/Definition/emergency_alliance_xp2.hpp"
#include "GameCore/Definition/emergency_buff.hpp"
#include "GameCore/Definition/emergency_reward.hpp"
#include "GameCore/Definition/era.hpp"
#include "GameCore/Definition/era_xp1.hpp"
#include "GameCore/Definition/era_xp2.hpp"
#include "GameCore/Definition/feature_floodplain.hpp"
#include "GameCore/Definition/feature_remove.hpp"
#include "GameCore/Definition/feature_xp2.hpp"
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
#include "GameCore/Definition/governor_promotion_modifier.hpp"
#include "GameCore/Definition/governor_replace.hpp"
#include "GameCore/Definition/governor_xp2.hpp"
#include "GameCore/Definition/great_person_class.hpp"
#include "GameCore/Definition/great_work.hpp"
#include "GameCore/Definition/great_work_mode.hpp"
#include "GameCore/Definition/great_work_object_type.hpp"
#include "GameCore/Definition/great_work_slot_type.hpp"
#include "GameCore/Definition/happiness.hpp"
#include "GameCore/Definition/happiness_xp1.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/improvement_invalid_adjacent_feature.hpp"
#include "GameCore/Definition/improvement_mode.hpp"
#include "GameCore/Definition/improvement_tourism.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_resource.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"
#include "GameCore/Definition/improvement_valid_build_unit.hpp"
#include "GameCore/Definition/improvement_valid_feature.hpp"
#include "GameCore/Definition/improvement_valid_resource.hpp"
#include "GameCore/Definition/improvement_valid_terrain.hpp"
#include "GameCore/Definition/leader.hpp"
#include "GameCore/Definition/leader_xp2.hpp"
#include "GameCore/Definition/loyalty_level.hpp"
#include "GameCore/Definition/map_xp2.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "GameCore/Definition/moment.hpp"
#include "GameCore/Definition/named_desert.hpp"
#include "GameCore/Definition/named_lake.hpp"
#include "GameCore/Definition/named_mountain.hpp"
#include "GameCore/Definition/named_ocean.hpp"
#include "GameCore/Definition/named_river.hpp"
#include "GameCore/Definition/named_sea.hpp"
#include "GameCore/Definition/named_volcano.hpp"
#include "GameCore/Definition/notification.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/policy_xp1.hpp"
#include "GameCore/Definition/project_mode.hpp"
#include "GameCore/Definition/project_xp1.hpp"
#include "GameCore/Definition/project_xp2.hpp"
#include "GameCore/Definition/pseudo_yield.hpp"
#include "GameCore/Definition/random_agenda.hpp"
#include "GameCore/Definition/random_agenda_xp2.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/random_event_damage.hpp"
#include "GameCore/Definition/random_event_notification.hpp"
#include "GameCore/Definition/random_event_terrain.hpp"
#include "GameCore/Definition/realism_setting.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/resource_harvest.hpp"
#include "GameCore/Definition/resource_industry.hpp"
#include "GameCore/Definition/scoring_category.hpp"
#include "GameCore/Definition/start_era_xp2.hpp"
#include "GameCore/Definition/starting_civic.hpp"
#include "GameCore/Definition/target_type.hpp"
#include "GameCore/Definition/technology_prereq.hpp"
#include "GameCore/Definition/technology_xp2.hpp"
#include "GameCore/Definition/terrain_class.hpp"
#include "GameCore/Definition/trait.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_command.hpp"
#include "GameCore/Definition/unit_mode.hpp"
#include "GameCore/Definition/unit_promotion.hpp"
#include "GameCore/Definition/unit_replace.hpp"
#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "GameCore/Definition/unit_xp2.hpp"
#include "GameCore/Definition/victory.hpp"
#include "GameCore/Definition/war.hpp"
#include "GameCore/Definition/yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22afbb0
template std::uint32_t DefinitionCollection<Boost>::size() const;
// Linux XP2 RVA 0x2849970
template std::uint32_t DefinitionCollection<Boost>::GetCount() const;
// Linux XP2 RVA 0x206fff0
template std::uint32_t DefinitionCollection<DiplomaticStateTransition>::size() const;
// Linux XP2 RVA 0x206ba90
template std::uint32_t DefinitionCollection<DiplomaticStateTransition>::GetCount() const;
// Linux XP2 RVA 0x22af0a0
template std::uint32_t DefinitionCollectionWithTypeIndex<BeliefClass>::size() const;
// Linux XP2 RVA 0x2a17d40
template std::uint32_t DefinitionCollectionWithTypeIndex<BeliefClass>::GetCount() const;
// Linux XP2 RVA 0x20a11f0
template const Building_XP2* DefinitionCollectionWithTypeIndex<Building_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1fe25c0
template const Feature* DefinitionCollectionWithTypeIndex<Feature>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1fe7fc0
template const Feature* DefinitionCollectionWithTypeIndex<Feature>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1fe8030
template std::uint32_t DefinitionCollectionWithTypeIndex<Feature>::size() const;
// Linux XP2 RVA 0x1fe7fa0
template std::uint32_t DefinitionCollectionWithTypeIndex<Feature>::GetCount() const;
// Linux XP2 RVA 0x2849bb0
template const GameSpeed* DefinitionCollectionWithTypeIndex<GameSpeed>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21e3c60
template const GameSpeed* DefinitionCollectionWithTypeIndex<GameSpeed>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22cddd0
template std::uint32_t DefinitionCollectionWithTypeIndex<GameSpeed>::size() const;
// Linux XP2 RVA 0x295bd50
template std::uint32_t DefinitionCollectionWithTypeIndex<GameSpeed>::GetCount() const;
// Linux XP2 RVA 0x203ba60
template const Government* DefinitionCollectionWithTypeIndex<Government>::At(std::uint32_t) const;
// Linux XP2 RVA 0x203d810
template const Government* DefinitionCollectionWithTypeIndex<Government>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2052710
template std::uint32_t DefinitionCollectionWithTypeIndex<Government>::size() const;
// Linux XP2 RVA 0x203a8f0
template std::uint32_t DefinitionCollectionWithTypeIndex<Government>::GetCount() const;
// Linux XP2 RVA 0x2a137e0
template const Improvement_XP2* DefinitionCollectionWithTypeIndex<Improvement_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22e8030
template std::uint32_t DefinitionCollectionWithTypeIndex<Month>::size() const;
// Linux XP2 RVA 0x2965160
template std::uint32_t DefinitionCollectionWithTypeIndex<Month>::GetCount() const;
// Linux XP2 RVA 0x20e0220
template const Resource_Consumption* DefinitionCollectionWithTypeIndex<Resource_Consumption>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295bdb0
template const Route* DefinitionCollectionWithTypeIndex<Route>::At(std::uint32_t) const;
// Linux XP2 RVA 0x242d5c0
template const Route* DefinitionCollectionWithTypeIndex<Route>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x290b3f0
template std::int32_t DefinitionCollectionWithTypeIndex<Route>::FindIndex(std::uint32_t) const;
// Linux XP2 RVA 0x2907610
template std::int32_t DefinitionCollectionWithTypeIndex<Route>::FindIndex(const char*) const;
// Linux XP2 RVA 0x2300a80
template std::uint32_t DefinitionCollectionWithTypeIndex<Route>::size() const;
// Linux XP2 RVA 0x295bda0
template std::uint32_t DefinitionCollectionWithTypeIndex<Route>::GetCount() const;
// Linux XP2 RVA 0x2bcea60
template const Route_XP2* DefinitionCollectionWithTypeIndex<Route_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2303c60
template std::uint32_t DefinitionCollectionWithTypeIndex<Season>::size() const;
// Linux XP2 RVA 0x2965170
template std::uint32_t DefinitionCollectionWithTypeIndex<Season>::GetCount() const;
// Linux XP2 RVA 0x2194cb0
template const Terrain* DefinitionCollectionWithTypeIndex<Terrain>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20f36d0
template const Terrain* DefinitionCollectionWithTypeIndex<Terrain>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2194f90
template std::uint32_t DefinitionCollectionWithTypeIndex<Terrain>::size() const;
// Linux XP2 RVA 0x2194f80
template std::uint32_t DefinitionCollectionWithTypeIndex<Terrain>::GetCount() const;
// Linux XP2 RVA 0x295d1a0
template const TurnSegment* DefinitionCollectionWithTypeIndex<TurnSegment>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295d1c0
template const TurnSegment* DefinitionCollectionWithTypeIndex<TurnSegment>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x230de60
template std::uint32_t DefinitionCollectionWithTypeIndex<TurnSegment>::size() const;
// Linux XP2 RVA 0x295d190
template std::uint32_t DefinitionCollectionWithTypeIndex<TurnSegment>::GetCount() const;
// Linux XP2 RVA 0x2279970
template DefinitionReferenceCollection<Boost>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2288030
template DefinitionReferenceCollection<Boost>& DefinitionReferenceCollection<Boost>::operator=(DefinitionReferenceCollection<Boost>&&) noexcept;
// Linux XP2 RVA 0x1fcca00
template std::uint32_t DefinitionReferenceCollection<Boost>::GetCount() const;
// Linux XP2 RVA 0x26d1540
template bool DefinitionReferenceCollection<Feature>::Contains(const Feature*) const;
// Linux XP2 RVA 0x2a3e270
template std::uint32_t DefinitionReferenceCollection<Feature>::GetCount() const;
// Linux XP2 RVA 0x2279990
template DefinitionReferenceCollection<Government>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x227acf0
template DefinitionReferenceCollection<Project>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2a3e0e0
template bool DefinitionReferenceCollection<Terrain>::Contains(const Terrain*) const;
// Linux XP2 RVA 0x2a3e2b0
template std::uint32_t DefinitionReferenceCollection<Terrain>::GetCount() const;

// Linux XP2 RVA 0x22d6c00
template std::uint32_t DefinitionCollection<GovernorPromotionModifier>::size() const;
// Linux XP2 RVA 0x22d7500
template std::uint32_t DefinitionCollection<GovernorReplace>::size() const;
// Linux XP2 RVA 0x2b0d580
template std::uint32_t DefinitionCollection<GovernorReplace>::GetCount() const;
// Linux XP2 RVA 0x2a3e4d0
template const Improvement_ValidFeature* DefinitionCollection<Improvement_ValidFeature>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2a3e150
template const Improvement_ValidTerrain* DefinitionCollection<Improvement_ValidTerrain>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2a133c0
template const RandomEvent_Damage* DefinitionCollection<RandomEvent_Damage>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2974f70
template const RandomEvent_Notification* DefinitionCollection<RandomEvent_Notification>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1fce7d0
template const Agenda* DefinitionCollectionWithTypeIndex<Agenda>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2104040
template const Agenda* DefinitionCollectionWithTypeIndex<Agenda>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x210b290
template std::uint32_t DefinitionCollectionWithTypeIndex<Agenda>::size() const;
// Linux XP2 RVA 0x210b280
template std::uint32_t DefinitionCollectionWithTypeIndex<Agenda>::GetCount() const;
// Linux XP2 RVA 0x214fe40
template const AiOperationType* DefinitionCollectionWithTypeIndex<AiOperationType>::At(std::uint32_t) const;
// Linux XP2 RVA 0x206dd60
template const AiOperationType* DefinitionCollectionWithTypeIndex<AiOperationType>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2114230
template std::uint32_t DefinitionCollectionWithTypeIndex<AiOperationType>::size() const;
// Linux XP2 RVA 0x2114220
template std::uint32_t DefinitionCollectionWithTypeIndex<AiOperationType>::GetCount() const;
// Linux XP2 RVA 0x21512f0
template const AiScoutUse* DefinitionCollectionWithTypeIndex<AiScoutUse>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x210f840
template std::uint32_t DefinitionCollectionWithTypeIndex<AiScoutUse>::size() const;
// Linux XP2 RVA 0x210f830
template std::uint32_t DefinitionCollectionWithTypeIndex<AiScoutUse>::GetCount() const;
// Linux XP2 RVA 0x206f900
template const Alliance* DefinitionCollectionWithTypeIndex<Alliance>::At(std::uint32_t) const;
// Linux XP2 RVA 0x206f1a0
template const Alliance* DefinitionCollectionWithTypeIndex<Alliance>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x207f420
template std::uint32_t DefinitionCollectionWithTypeIndex<Alliance>::size() const;
// Linux XP2 RVA 0x207f3a0
template std::uint32_t DefinitionCollectionWithTypeIndex<Alliance>::GetCount() const;
// Linux XP2 RVA 0x263cf80
template const BarbarianTribe* DefinitionCollectionWithTypeIndex<BarbarianTribe>::At(std::uint32_t) const;
// Linux XP2 RVA 0x26b3270
template const BarbarianTribeName* DefinitionCollectionWithTypeIndex<BarbarianTribeName>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20e90d0
template const Belief* DefinitionCollectionWithTypeIndex<Belief>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20e9100
template const Belief* DefinitionCollectionWithTypeIndex<Belief>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20e9170
template std::uint32_t DefinitionCollectionWithTypeIndex<Belief>::size() const;
// Linux XP2 RVA 0x20e90c0
template std::uint32_t DefinitionCollectionWithTypeIndex<Belief>::GetCount() const;
// Linux XP2 RVA 0x2bf3be0
template const Building_TourismBomb_XP2* DefinitionCollectionWithTypeIndex<Building_TourismBomb_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x297af00
template const Civic_XP2* DefinitionCollectionWithTypeIndex<Civic_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x263d5e0
template const Civilization* DefinitionCollectionWithTypeIndex<Civilization>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1fce240
template const Civilization* DefinitionCollectionWithTypeIndex<Civilization>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x28e8be0
template const Civilization* DefinitionCollectionWithTypeIndex<Civilization>::Find(const char*) const;
// Linux XP2 RVA 0x22b7510
template std::uint32_t DefinitionCollectionWithTypeIndex<Civilization>::size() const;
// Linux XP2 RVA 0x295ba10
template std::uint32_t DefinitionCollectionWithTypeIndex<Civilization>::GetCount() const;
// Linux XP2 RVA 0x1fe22a0
template const CivilizationLevel* DefinitionCollectionWithTypeIndex<CivilizationLevel>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295e7f0
template const CoastalLowland* DefinitionCollectionWithTypeIndex<CoastalLowland>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295e810
template const CoastalLowland* DefinitionCollectionWithTypeIndex<CoastalLowland>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22b8e50
template std::uint32_t DefinitionCollectionWithTypeIndex<CoastalLowland>::size() const;
// Linux XP2 RVA 0x295e7e0
template std::uint32_t DefinitionCollectionWithTypeIndex<CoastalLowland>::GetCount() const;
// Linux XP2 RVA 0x295bcf0
template const Continent* DefinitionCollectionWithTypeIndex<Continent>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2907510
template const Continent* DefinitionCollectionWithTypeIndex<Continent>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22ba7a0
template std::uint32_t DefinitionCollectionWithTypeIndex<Continent>::size() const;
// Linux XP2 RVA 0x27990e0
template std::uint32_t DefinitionCollectionWithTypeIndex<Continent>::GetCount() const;
// Linux XP2 RVA 0x2c70e40
template const DealItem* DefinitionCollectionWithTypeIndex<DealItem>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22bbb00
template std::uint32_t DefinitionCollectionWithTypeIndex<Defeat>::size() const;
// Linux XP2 RVA 0x295c6b0
template std::uint32_t DefinitionCollectionWithTypeIndex<Defeat>::GetCount() const;
// Linux XP2 RVA 0x20e9340
template const Difficulty* DefinitionCollectionWithTypeIndex<Difficulty>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20e9370
template const Difficulty* DefinitionCollectionWithTypeIndex<Difficulty>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20e93e0
template std::uint32_t DefinitionCollectionWithTypeIndex<Difficulty>::size() const;
// Linux XP2 RVA 0x20e9330
template std::uint32_t DefinitionCollectionWithTypeIndex<Difficulty>::GetCount() const;
// Linux XP2 RVA 0x20181e0
template const DiplomaticAction* DefinitionCollectionWithTypeIndex<DiplomaticAction>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2017f40
template const DiplomaticAction* DefinitionCollectionWithTypeIndex<DiplomaticAction>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2018200
template std::uint32_t DefinitionCollectionWithTypeIndex<DiplomaticAction>::size() const;
// Linux XP2 RVA 0x20181d0
template std::uint32_t DefinitionCollectionWithTypeIndex<DiplomaticAction>::GetCount() const;
// Linux XP2 RVA 0x208ecb0
template const DiplomaticAction_XP1* DefinitionCollectionWithTypeIndex<DiplomaticAction_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2ab6e10
template const DiplomaticAction_XP2* DefinitionCollectionWithTypeIndex<DiplomaticAction_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x208c480
template const DiplomaticState* DefinitionCollectionWithTypeIndex<DiplomaticState>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29b3480
template const DiplomaticVisibilitySource* DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29b3650
template const DiplomaticVisibilitySource* DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22c1320
template std::uint32_t DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource>::size() const;
// Linux XP2 RVA 0x29b3150
template std::uint32_t DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource>::GetCount() const;
// Linux XP2 RVA 0x21b6f10
template const DiplomaticVisibilitySource_XP1* DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295e120
template const Discussion* DefinitionCollectionWithTypeIndex<Discussion>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2038d50
template const Discussion* DefinitionCollectionWithTypeIndex<Discussion>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x210e450
template std::uint32_t DefinitionCollectionWithTypeIndex<Discussion>::size() const;
// Linux XP2 RVA 0x210e440
template std::uint32_t DefinitionCollectionWithTypeIndex<Discussion>::GetCount() const;
// Linux XP2 RVA 0x2baaf80
template const DistrictReplace* DefinitionCollectionWithTypeIndex<DistrictReplace>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21d5680
template const District_XP2* DefinitionCollectionWithTypeIndex<District_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x203baf0
template const EmergencyAlliance_XP2* DefinitionCollectionWithTypeIndex<EmergencyAlliance_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2036910
template const Era* DefinitionCollectionWithTypeIndex<Era>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21de190
template const Era* DefinitionCollectionWithTypeIndex<Era>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x205b720
template std::uint32_t DefinitionCollectionWithTypeIndex<Era>::size() const;
// Linux XP2 RVA 0x2059b00
template std::uint32_t DefinitionCollectionWithTypeIndex<Era>::GetCount() const;
// Linux XP2 RVA 0x299dd80
template const Era_XP1* DefinitionCollectionWithTypeIndex<Era_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2988970
template const Era_XP2* DefinitionCollectionWithTypeIndex<Era_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2dea360
template const Feature_Floodplain* DefinitionCollectionWithTypeIndex<Feature_Floodplain>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21d54e0
template const Feature_XP2* DefinitionCollectionWithTypeIndex<Feature_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2b079f0
template const GoodyHut* DefinitionCollectionWithTypeIndex<GoodyHut>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29edfa0
template const GoodyHut* DefinitionCollectionWithTypeIndex<GoodyHut>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x29eb660
template const GoodyHut* DefinitionCollectionWithTypeIndex<GoodyHut>::Find(const char*) const;
// Linux XP2 RVA 0x22cf420
template std::uint32_t DefinitionCollectionWithTypeIndex<GoodyHut>::size() const;
// Linux XP2 RVA 0x2b079d0
template std::uint32_t DefinitionCollectionWithTypeIndex<GoodyHut>::GetCount() const;
// Linux XP2 RVA 0x242f980
template const GoodyHutSubType* DefinitionCollectionWithTypeIndex<GoodyHutSubType>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29eb5f0
template const GoodyHutSubType* DefinitionCollectionWithTypeIndex<GoodyHutSubType>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2b07be0
template const GoodyHutSubType_XP2* DefinitionCollectionWithTypeIndex<GoodyHutSubType_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295c930
template const GovernmentBonusName* DefinitionCollectionWithTypeIndex<GovernmentBonusName>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295c950
template const GovernmentBonusName* DefinitionCollectionWithTypeIndex<GovernmentBonusName>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22d2810
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentBonusName>::size() const;
// Linux XP2 RVA 0x295c920
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentBonusName>::GetCount() const;
// Linux XP2 RVA 0x203b470
template const GovernmentSlot* DefinitionCollectionWithTypeIndex<GovernmentSlot>::At(std::uint32_t) const;
// Linux XP2 RVA 0x203c3f0
template const GovernmentSlot* DefinitionCollectionWithTypeIndex<GovernmentSlot>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2052460
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentSlot>::size() const;
// Linux XP2 RVA 0x203a7a0
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentSlot>::GetCount() const;
// Linux XP2 RVA 0x2a829b0
template const GovernmentTier* DefinitionCollectionWithTypeIndex<GovernmentTier>::At(std::uint32_t) const;
// Linux XP2 RVA 0x284a570
template const GovernmentTier* DefinitionCollectionWithTypeIndex<GovernmentTier>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2849ce0
template const GovernmentTier* DefinitionCollectionWithTypeIndex<GovernmentTier>::Find(const char*) const;
// Linux XP2 RVA 0x22d3850
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentTier>::size() const;
// Linux XP2 RVA 0x2a80130
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernmentTier>::GetCount() const;
// Linux XP2 RVA 0x21d5b00
template const Government_XP2* DefinitionCollectionWithTypeIndex<Government_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21195a0
template const GovernorPromotion* DefinitionCollectionWithTypeIndex<GovernorPromotion>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21195d0
template const GovernorPromotion* DefinitionCollectionWithTypeIndex<GovernorPromotion>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2115760
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernorPromotion>::size() const;
// Linux XP2 RVA 0x2104350
template std::uint32_t DefinitionCollectionWithTypeIndex<GovernorPromotion>::GetCount() const;
// Linux XP2 RVA 0x2b0d7c0
template const Governor_XP2* DefinitionCollectionWithTypeIndex<Governor_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20de5b0
template const GreatPersonClass* DefinitionCollectionWithTypeIndex<GreatPersonClass>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20de6d0
template const GreatPersonClass* DefinitionCollectionWithTypeIndex<GreatPersonClass>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20e9b60
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatPersonClass>::size() const;
// Linux XP2 RVA 0x20e9b50
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatPersonClass>::GetCount() const;
// Linux XP2 RVA 0x203be70
template const GreatWorkObjectType* DefinitionCollectionWithTypeIndex<GreatWorkObjectType>::At(std::uint32_t) const;
// Linux XP2 RVA 0x203bea0
template const GreatWorkObjectType* DefinitionCollectionWithTypeIndex<GreatWorkObjectType>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x203c0a0
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWorkObjectType>::size() const;
// Linux XP2 RVA 0x2035590
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWorkObjectType>::GetCount() const;
// Linux XP2 RVA 0x295cbb0
template const GreatWorkSlotType* DefinitionCollectionWithTypeIndex<GreatWorkSlotType>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22db1f0
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWorkSlotType>::size() const;
// Linux XP2 RVA 0x295cb80
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWorkSlotType>::GetCount() const;
// Linux XP2 RVA 0x297a9c0
template const GreatWork_MODE* DefinitionCollectionWithTypeIndex<GreatWork_MODE>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x242d310
template const Happiness* DefinitionCollectionWithTypeIndex<Happiness>::At(std::uint32_t) const;
// Linux XP2 RVA 0x284bf10
template const Happiness* DefinitionCollectionWithTypeIndex<Happiness>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22dba20
template std::uint32_t DefinitionCollectionWithTypeIndex<Happiness>::size() const;
// Linux XP2 RVA 0x295d3f0
template std::uint32_t DefinitionCollectionWithTypeIndex<Happiness>::GetCount() const;
// Linux XP2 RVA 0x2be58d0
template const Happiness_XP1* DefinitionCollectionWithTypeIndex<Happiness_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1fe5b30
template const Improvement* DefinitionCollectionWithTypeIndex<Improvement>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1ffbea0
template const Improvement* DefinitionCollectionWithTypeIndex<Improvement>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x29077c0
template const Improvement* DefinitionCollectionWithTypeIndex<Improvement>::Find(const char*) const;
// Linux XP2 RVA 0x28e13f0
template std::int32_t DefinitionCollectionWithTypeIndex<Improvement>::FindIndex(std::uint32_t) const;
// Linux XP2 RVA 0x29ec8c0
template std::int32_t DefinitionCollectionWithTypeIndex<Improvement>::FindIndex(const char*) const;
// Linux XP2 RVA 0x1fe8290
template std::uint32_t DefinitionCollectionWithTypeIndex<Improvement>::size() const;
// Linux XP2 RVA 0x1fe2270
template std::uint32_t DefinitionCollectionWithTypeIndex<Improvement>::GetCount() const;
// Linux XP2 RVA 0x264ca30
template const Improvement_MODE* DefinitionCollectionWithTypeIndex<Improvement_MODE>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2883160
template const Improvement_Tourism* DefinitionCollectionWithTypeIndex<Improvement_Tourism>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1fcc2f0
template const Leader* DefinitionCollectionWithTypeIndex<Leader>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2425920
template const Leader* DefinitionCollectionWithTypeIndex<Leader>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x28e8c00
template const Leader* DefinitionCollectionWithTypeIndex<Leader>::Find(const char*) const;
// Linux XP2 RVA 0x2115770
template std::uint32_t DefinitionCollectionWithTypeIndex<Leader>::size() const;
// Linux XP2 RVA 0x2104390
template std::uint32_t DefinitionCollectionWithTypeIndex<Leader>::GetCount() const;
// Linux XP2 RVA 0x2b352c0
template const Leader_XP2* DefinitionCollectionWithTypeIndex<Leader_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x288c590
template const LoyaltyLevel* DefinitionCollectionWithTypeIndex<LoyaltyLevel>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2973db0
template const Map_XP2* DefinitionCollectionWithTypeIndex<Map_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20e95a0
template const MinorCivBonus* DefinitionCollectionWithTypeIndex<MinorCivBonus>::At(std::uint32_t) const;
// Linux XP2 RVA 0x20e95d0
template const MinorCivBonus* DefinitionCollectionWithTypeIndex<MinorCivBonus>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2b35330
template const MinorCivBonus* DefinitionCollectionWithTypeIndex<MinorCivBonus>::Find(const char*) const;
// Linux XP2 RVA 0x20a2d10
template std::uint32_t DefinitionCollectionWithTypeIndex<MinorCivBonus>::size() const;
// Linux XP2 RVA 0x20a2d00
template std::uint32_t DefinitionCollectionWithTypeIndex<MinorCivBonus>::GetCount() const;
// Linux XP2 RVA 0x242fad0
template const Moment* DefinitionCollectionWithTypeIndex<Moment>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295d880
template const NamedDesert* DefinitionCollectionWithTypeIndex<NamedDesert>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2df2890
template const NamedLake* DefinitionCollectionWithTypeIndex<NamedLake>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295daa0
template const NamedMountain* DefinitionCollectionWithTypeIndex<NamedMountain>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2df29c0
template const NamedOcean* DefinitionCollectionWithTypeIndex<NamedOcean>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295dca0
template const NamedRiver* DefinitionCollectionWithTypeIndex<NamedRiver>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295dcc0
template const NamedRiver* DefinitionCollectionWithTypeIndex<NamedRiver>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22ebb20
template std::uint32_t DefinitionCollectionWithTypeIndex<NamedRiver>::size() const;
// Linux XP2 RVA 0x295dc90
template std::uint32_t DefinitionCollectionWithTypeIndex<NamedRiver>::GetCount() const;
// Linux XP2 RVA 0x2df2930
template const NamedSea* DefinitionCollectionWithTypeIndex<NamedSea>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295dec0
template const NamedVolcano* DefinitionCollectionWithTypeIndex<NamedVolcano>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2907590
template const NamedVolcano* DefinitionCollectionWithTypeIndex<NamedVolcano>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22ed180
template std::uint32_t DefinitionCollectionWithTypeIndex<NamedVolcano>::size() const;
// Linux XP2 RVA 0x295deb0
template std::uint32_t DefinitionCollectionWithTypeIndex<NamedVolcano>::GetCount() const;
// Linux XP2 RVA 0x2c85140
template const Notification* DefinitionCollectionWithTypeIndex<Notification>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20367e0
template const Policy* DefinitionCollectionWithTypeIndex<Policy>::At(std::uint32_t) const;
// Linux XP2 RVA 0x203c1c0
template const Policy* DefinitionCollectionWithTypeIndex<Policy>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2052610
template std::uint32_t DefinitionCollectionWithTypeIndex<Policy>::size() const;
// Linux XP2 RVA 0x203a870
template std::uint32_t DefinitionCollectionWithTypeIndex<Policy>::GetCount() const;
// Linux XP2 RVA 0x2036820
template const Policy_XP1* DefinitionCollectionWithTypeIndex<Policy_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x285fdc0
template const Project_MODE* DefinitionCollectionWithTypeIndex<Project_MODE>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21d6110
template const Project_XP1* DefinitionCollectionWithTypeIndex<Project_XP1>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1fe27d0
template const Project_XP2* DefinitionCollectionWithTypeIndex<Project_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1ff84f0
template const PseudoYield* DefinitionCollectionWithTypeIndex<PseudoYield>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1ff8220
template const PseudoYield* DefinitionCollectionWithTypeIndex<PseudoYield>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x1ff81e0
template std::uint32_t DefinitionCollectionWithTypeIndex<PseudoYield>::size() const;
// Linux XP2 RVA 0x1ff81d0
template std::uint32_t DefinitionCollectionWithTypeIndex<PseudoYield>::GetCount() const;
// Linux XP2 RVA 0x29fbcf0
template const RandomAgenda* DefinitionCollectionWithTypeIndex<RandomAgenda>::At(std::uint32_t) const;
// Linux XP2 RVA 0x22f6180
template std::uint32_t DefinitionCollectionWithTypeIndex<RandomAgenda>::size() const;
// Linux XP2 RVA 0x29fbad0
template std::uint32_t DefinitionCollectionWithTypeIndex<RandomAgenda>::GetCount() const;
// Linux XP2 RVA 0x29fbb70
template const RandomAgenda_XP2* DefinitionCollectionWithTypeIndex<RandomAgenda_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295d820
template const RandomEvent* DefinitionCollectionWithTypeIndex<RandomEvent>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29077e0
template const RandomEvent* DefinitionCollectionWithTypeIndex<RandomEvent>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x22f8840
template std::uint32_t DefinitionCollectionWithTypeIndex<RandomEvent>::size() const;
// Linux XP2 RVA 0x295d810
template std::uint32_t DefinitionCollectionWithTypeIndex<RandomEvent>::GetCount() const;
// Linux XP2 RVA 0x295df00
template const RealismSetting* DefinitionCollectionWithTypeIndex<RealismSetting>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295df20
template const RealismSetting* DefinitionCollectionWithTypeIndex<RealismSetting>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x217a720
template const Religion* DefinitionCollectionWithTypeIndex<Religion>::At(std::uint32_t) const;
// Linux XP2 RVA 0x217a750
template const Religion* DefinitionCollectionWithTypeIndex<Religion>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x217a7c0
template std::uint32_t DefinitionCollectionWithTypeIndex<Religion>::size() const;
// Linux XP2 RVA 0x217a710
template std::uint32_t DefinitionCollectionWithTypeIndex<Religion>::GetCount() const;
// Linux XP2 RVA 0x2d98730
template const ResourceIndustry* DefinitionCollectionWithTypeIndex<ResourceIndustry>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x27e35e0
template const ScoringCategory* DefinitionCollectionWithTypeIndex<ScoringCategory>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2b2c250
template const StartEra_XP2* DefinitionCollectionWithTypeIndex<StartEra_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x213d780
template const TargetType* DefinitionCollectionWithTypeIndex<TargetType>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21699b0
template const TargetType* DefinitionCollectionWithTypeIndex<TargetType>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21ad210
template std::uint32_t DefinitionCollectionWithTypeIndex<TargetType>::size() const;
// Linux XP2 RVA 0x21ad200
template std::uint32_t DefinitionCollectionWithTypeIndex<TargetType>::GetCount() const;
// Linux XP2 RVA 0x2a2e6c0
template const Technology_XP2* DefinitionCollectionWithTypeIndex<Technology_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295ba90
template const TerrainClass* DefinitionCollectionWithTypeIndex<TerrainClass>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295bab0
template const TerrainClass* DefinitionCollectionWithTypeIndex<TerrainClass>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x230bfd0
template std::uint32_t DefinitionCollectionWithTypeIndex<TerrainClass>::size() const;
// Linux XP2 RVA 0x295ba80
template std::uint32_t DefinitionCollectionWithTypeIndex<TerrainClass>::GetCount() const;
// Linux XP2 RVA 0x2425990
template const Trait* DefinitionCollectionWithTypeIndex<Trait>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x20dfb90
template const UnitAbility* DefinitionCollectionWithTypeIndex<UnitAbility>::At(std::uint32_t) const;
// Linux XP2 RVA 0x242e000
template const UnitAbility* DefinitionCollectionWithTypeIndex<UnitAbility>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2929e90
template std::int32_t DefinitionCollectionWithTypeIndex<UnitAbility>::FindIndex(std::uint32_t) const;
// Linux XP2 RVA 0x2921ad0
template std::int32_t DefinitionCollectionWithTypeIndex<UnitAbility>::FindIndex(const char*) const;
// Linux XP2 RVA 0x2311d70
template std::uint32_t DefinitionCollectionWithTypeIndex<UnitAbility>::size() const;
// Linux XP2 RVA 0x295b9d0
template std::uint32_t DefinitionCollectionWithTypeIndex<UnitAbility>::GetCount() const;
// Linux XP2 RVA 0x285fac0
template const UnitCommand* DefinitionCollectionWithTypeIndex<UnitCommand>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x21d6340
template const UnitPromotion* DefinitionCollectionWithTypeIndex<UnitPromotion>::At(std::uint32_t) const;
// Linux XP2 RVA 0x242df90
template const UnitPromotion* DefinitionCollectionWithTypeIndex<UnitPromotion>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2314f20
template std::uint32_t DefinitionCollectionWithTypeIndex<UnitPromotion>::size() const;
// Linux XP2 RVA 0x26b0c30
template std::uint32_t DefinitionCollectionWithTypeIndex<UnitPromotion>::GetCount() const;
// Linux XP2 RVA 0x21d6430
template const Unit_MODE* DefinitionCollectionWithTypeIndex<Unit_MODE>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x295e170
template const Unit_RockbandResult_XP2* DefinitionCollectionWithTypeIndex<Unit_RockbandResult_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2310d20
template std::uint32_t DefinitionCollectionWithTypeIndex<Unit_RockbandResult_XP2>::size() const;
// Linux XP2 RVA 0x295e140
template std::uint32_t DefinitionCollectionWithTypeIndex<Unit_RockbandResult_XP2>::GetCount() const;
// Linux XP2 RVA 0x21c1030
template const Unit_XP2* DefinitionCollectionWithTypeIndex<Unit_XP2>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2317090
template std::uint32_t DefinitionCollectionWithTypeIndex<Victory>::size() const;
// Linux XP2 RVA 0x295c8d0
template std::uint32_t DefinitionCollectionWithTypeIndex<Victory>::GetCount() const;
// Linux XP2 RVA 0x295cf90
template const War* DefinitionCollectionWithTypeIndex<War>::At(std::uint32_t) const;
// Linux XP2 RVA 0x295cfb0
template const War* DefinitionCollectionWithTypeIndex<War>::Find(std::uint32_t) const;
// Linux XP2 RVA 0x2319140
template std::uint32_t DefinitionCollectionWithTypeIndex<War>::size() const;
// Linux XP2 RVA 0x295cf80
template std::uint32_t DefinitionCollectionWithTypeIndex<War>::GetCount() const;
// Linux XP2 RVA 0x1fe47a0
template const Yield* DefinitionCollectionWithTypeIndex<Yield>::At(std::uint32_t) const;
// Linux XP2 RVA 0x1fe8430
template std::uint32_t DefinitionCollectionWithTypeIndex<Yield>::size() const;
// Linux XP2 RVA 0x1fe2360
template std::uint32_t DefinitionCollectionWithTypeIndex<Yield>::GetCount() const;
// Linux XP2 RVA 0x2833200
template const BarbarianTribeName* DefinitionReferenceCollection<BarbarianTribeName>::At(std::uint32_t) const;
// Linux XP2 RVA 0x28331f0
template std::uint32_t DefinitionReferenceCollection<BarbarianTribeName>::GetCount() const;
// Linux XP2 RVA 0x2278eb0
template DefinitionReferenceCollection<Building>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x21d5330
template std::uint32_t DefinitionReferenceCollection<Building>::GetCount() const;
// Linux XP2 RVA 0x2869c20
template const Building_GreatWork* DefinitionReferenceCollection<Building_GreatWork>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21d5260
template std::uint32_t DefinitionReferenceCollection<Building_GreatWork>::GetCount() const;
// Linux XP2 RVA 0x22799c0
template DefinitionReferenceCollection<CivicPrereq>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x22891b0
template DefinitionReferenceCollection<CivicPrereq>& DefinitionReferenceCollection<CivicPrereq>::operator=(DefinitionReferenceCollection<CivicPrereq>&&) noexcept;
// Linux XP2 RVA 0x29b36f0
template const CivilizationCitizenName* DefinitionReferenceCollection<CivilizationCitizenName>::At(std::uint32_t) const;
// Linux XP2 RVA 0x29b36e0
template std::uint32_t DefinitionReferenceCollection<CivilizationCitizenName>::GetCount() const;
// Linux XP2 RVA 0x2279980
template DefinitionReferenceCollection<District>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x272e8f0
template std::uint32_t DefinitionReferenceCollection<EmergencyBuff>::GetCount() const;
// Linux XP2 RVA 0x2939110
template std::uint32_t DefinitionReferenceCollection<EmergencyReward>::GetCount() const;
// Linux XP2 RVA 0x285f840
template std::uint32_t DefinitionReferenceCollection<Feature_Remove>::GetCount() const;
// Linux XP2 RVA 0x2965210
template const GameSpeed_Turn* DefinitionReferenceCollection<GameSpeed_Turn>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2965200
template std::uint32_t DefinitionReferenceCollection<GameSpeed_Turn>::GetCount() const;
// Linux XP2 RVA 0x2b07a50
template const GoodyHutSubType* DefinitionReferenceCollection<GoodyHutSubType>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2b07a40
template std::uint32_t DefinitionReferenceCollection<GoodyHutSubType>::GetCount() const;
// Linux XP2 RVA 0x2a81750
template std::uint32_t DefinitionReferenceCollection<Government_SlotCount>::GetCount() const;
// Linux XP2 RVA 0x203b8c0
template std::uint32_t DefinitionReferenceCollection<GreatWork>::GetCount() const;
// Linux XP2 RVA 0x2280a60
template DefinitionReferenceCollection<Improvement>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2a3e0b0
template std::uint32_t DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature>::GetCount() const;
// Linux XP2 RVA 0x22799a0
template DefinitionReferenceCollection<Improvement_Tourism>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2a3e1d0
template std::uint32_t DefinitionReferenceCollection<Improvement_ValidAdjacentResource>::GetCount() const;
// Linux XP2 RVA 0x2a3e090
template std::uint32_t DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain>::GetCount() const;
// Linux XP2 RVA 0x2daa700
template std::uint32_t DefinitionReferenceCollection<Improvement_ValidBuildUnit>::GetCount() const;
// Linux XP2 RVA 0x2a3e120
template std::uint32_t DefinitionReferenceCollection<Improvement_ValidResource>::GetCount() const;
// Linux XP2 RVA 0x22799b0
template DefinitionReferenceCollection<Policy>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x29749a0
template std::uint32_t DefinitionReferenceCollection<RandomEvent_Terrain>::GetCount() const;
// Linux XP2 RVA 0x2bcd390
template const Resource_Harvest* DefinitionReferenceCollection<Resource_Harvest>::At(std::uint32_t) const;
// Linux XP2 RVA 0x21d5570
template std::uint32_t DefinitionReferenceCollection<Resource_Harvest>::GetCount() const;
// Linux XP2 RVA 0x22799d0
template DefinitionReferenceCollection<StartingCivic>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2280a70
template DefinitionReferenceCollection<TechnologyPrereq>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2a4f7b0
template const TerrainClass* DefinitionReferenceCollection<TerrainClass>::At(std::uint32_t) const;
// Linux XP2 RVA 0x2a4f7a0
template std::uint32_t DefinitionReferenceCollection<TerrainClass>::GetCount() const;
// Linux XP2 RVA 0x2425a10
template bool DefinitionReferenceCollection<Trait>::Contains(const Trait*) const;
// Linux XP2 RVA 0x2278f20
template DefinitionReferenceCollection<Unit>::DefinitionReferenceCollection();
// Linux XP2 RVA 0x2bf54e0
template std::uint32_t DefinitionReferenceCollection<UnitReplace>::GetCount() const;

} // namespace GameCore::Definition
