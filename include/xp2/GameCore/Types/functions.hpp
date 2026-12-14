#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Types {

// XP2 declaration 0x264cc90
GameCore::ImprovementTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::ImprovementTypes">);
// XP2 declaration 0x276d0a0
GameCore::GovernorPromotionTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::GovernorPromotionTypes">);
// XP2 declaration 0x2780760
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::ImprovementTypes">);
// XP2 declaration 0x2780770
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x2780780
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::UnitTypes">);
// XP2 declaration 0x2780790
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::FeatureTypes">);
// XP2 declaration 0x27807a0
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::ResourceTypes">);
// XP2 declaration 0x27807b0
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::CivilizationTypes">);
// XP2 declaration 0x27807c0
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::LeaderTypes">);
// XP2 declaration 0x27807d0
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::YieldTypes">);
// XP2 declaration 0x27807e0
unsigned int GetHashT(GameCore::HashID hID, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x2780800
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::ImprovementTypes">);
// XP2 declaration 0x2780810
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x2780820
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::UnitTypes">);
// XP2 declaration 0x2780830
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::FeatureTypes">);
// XP2 declaration 0x2780840
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::ResourceTypes">);
// XP2 declaration 0x2780850
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::CivilizationTypes">);
// XP2 declaration 0x2780860
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::LeaderTypes">);
// XP2 declaration 0x2780870
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::YieldTypes">);
// XP2 declaration 0x2780880
const char * GetNameT(GameCore::HashID hID, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x27cb560
GameCore::PolicyTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x27cb590
GameCore::GovernmentTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::GovernmentTypes">);
// XP2 declaration 0x27d80e0
GameCore::GovernorTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::GovernorTypes">);
// XP2 declaration 0x27e5af0
GameCore::BuildingTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x27e5b00
GameCore::UnitTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::UnitTypes">);
// XP2 declaration 0x27e5b10
GameCore::DistrictTypes GetIndexT(GameCore::HashID hID, xp2::Specialization<"GameCore::DistrictTypes">);
// XP2 declaration 0x2951490
unsigned int GetHash(GameCore::UnitTypes eType);
// XP2 declaration 0x29514b0
GameCore::UnitTypes GetIndex(GameCore::UnitTypes eType);
// XP2 declaration 0x29514d0
const char * GetName(GameCore::UnitTypes eType);
// XP2 declaration 0x2951510
unsigned int GetHash(GameCore::UnitAbilityTypes eType);
// XP2 declaration 0x2951530
GameCore::UnitAbilityTypes GetIndex(GameCore::UnitAbilityTypes eType);
// XP2 declaration 0x2951550
const char * GetName(GameCore::UnitAbilityTypes eType);
// XP2 declaration 0x29515b0
GameCore::BuildingTypes GetIndex(GameCore::BuildingTypes eType);
// XP2 declaration 0x29515d0
const char * GetName(GameCore::BuildingTypes eType);
// XP2 declaration 0x2951610
unsigned int GetHash(GameCore::CivilizationTypes eType);
// XP2 declaration 0x2951630
GameCore::CivilizationTypes GetIndex(GameCore::CivilizationTypes eType);
// XP2 declaration 0x2951650
const char * GetName(GameCore::CivilizationTypes eType);
// XP2 declaration 0x2951690
unsigned int GetHash(GameCore::CivilizationLevelTypes eType);
// XP2 declaration 0x29516b0
GameCore::CivilizationLevelTypes GetIndex(GameCore::CivilizationLevelTypes eType);
// XP2 declaration 0x29516d0
const char * GetName(GameCore::CivilizationLevelTypes eType);
// XP2 declaration 0x2951710
unsigned int GetHash(GameCore::LeaderTypes eType);
// XP2 declaration 0x2951730
GameCore::LeaderTypes GetIndex(GameCore::LeaderTypes eType);
// XP2 declaration 0x2951750
const char * GetName(GameCore::LeaderTypes eType);
// XP2 declaration 0x2951790
unsigned int GetHash(GameCore::ImprovementTypes eType);
// XP2 declaration 0x29517d0
const char * GetName(GameCore::ImprovementTypes eType);
// XP2 declaration 0x2951830
GameCore::FeatureTypes GetIndex(GameCore::FeatureTypes eType);
// XP2 declaration 0x2951850
const char * GetName(GameCore::FeatureTypes eType);
// XP2 declaration 0x29518d0
const char * GetName(GameCore::ResourceTypes eType);
// XP2 declaration 0x2951930
GameCore::YieldTypes GetIndex(GameCore::YieldTypes eType);
// XP2 declaration 0x2951950
const char * GetName(GameCore::YieldTypes eType);
// XP2 declaration 0x29519b0
GameCore::PolicyTypes GetIndex(GameCore::PolicyTypes eType);
// XP2 declaration 0x29519d0
const char * GetName(GameCore::PolicyTypes eType);
// XP2 declaration 0x2951a50
const char * GetName(GameCore::DistrictTypes eType);
// XP2 declaration 0x2951a90
unsigned int GetHash(GameCore::TerrainTypes eType);
// XP2 declaration 0x2951ab0
GameCore::TerrainTypes GetIndex(GameCore::TerrainTypes eType);
// XP2 declaration 0x2951ad0
const char * GetName(GameCore::TerrainTypes eType);
// XP2 declaration 0x2951b10
unsigned int GetHash(GameCore::TerrainClassTypes eType);
// XP2 declaration 0x2951b30
GameCore::TerrainClassTypes GetIndex(GameCore::TerrainClassTypes eType);
// XP2 declaration 0x2951b50
const char * GetName(GameCore::TerrainClassTypes eType);
// XP2 declaration 0x2951b90
unsigned int GetHash(GameCore::EraTypes eType);
// XP2 declaration 0x2951bb0
GameCore::EraTypes GetIndex(GameCore::EraTypes eType);
// XP2 declaration 0x2951bd0
const char * GetName(GameCore::EraTypes eType);
// XP2 declaration 0x2951c10
unsigned int GetHash(GameCore::MapSizeTypes eType);
// XP2 declaration 0x2951c30
GameCore::MapSizeTypes GetIndex(GameCore::MapSizeTypes eType);
// XP2 declaration 0x2951c50
const char * GetName(GameCore::MapSizeTypes eType);
// XP2 declaration 0x2951c90
unsigned int GetHash(GameCore::ContinentTypes eType);
// XP2 declaration 0x2951cb0
GameCore::ContinentTypes GetIndex(GameCore::ContinentTypes eType);
// XP2 declaration 0x2951cd0
const char * GetName(GameCore::ContinentTypes eType);
// XP2 declaration 0x2951d30
GameCore::GovernmentTypes GetIndex(GameCore::GovernmentTypes eType);
// XP2 declaration 0x2951d50
const char * GetName(GameCore::GovernmentTypes eType);
// XP2 declaration 0x2951d90
unsigned int GetHash(GameCore::CivicTypes eType);
// XP2 declaration 0x2951db0
GameCore::CivicTypes GetIndex(GameCore::CivicTypes eType);
// XP2 declaration 0x2951dd0
const char * GetName(GameCore::CivicTypes eType);
// XP2 declaration 0x2951e10
unsigned int GetHash(GameCore::GameSpeedTypes eType);
// XP2 declaration 0x2951e30
GameCore::GameSpeedTypes GetIndex(GameCore::GameSpeedTypes eType);
// XP2 declaration 0x2951e50
const char * GetName(GameCore::GameSpeedTypes eType);
// XP2 declaration 0x2951e90
unsigned int GetHash(GameCore::RouteTypes eType);
// XP2 declaration 0x2951ed0
const char * GetName(GameCore::RouteTypes eType);
// XP2 declaration 0x2951f10
unsigned int GetHash(GameCore::UnitPromotionTypes eType);
// XP2 declaration 0x2951f30
GameCore::UnitPromotionTypes GetIndex(GameCore::UnitPromotionTypes eType);
// XP2 declaration 0x2951f50
const char * GetName(GameCore::UnitPromotionTypes eType);
// XP2 declaration 0x2951f90
unsigned int GetHash(GameCore::GossipTypes eType);
// XP2 declaration 0x2951fb0
GameCore::GossipTypes GetIndex(GameCore::GossipTypes eType);
// XP2 declaration 0x2951fd0
const char * GetName(GameCore::GossipTypes eType);
// XP2 declaration 0x2952010
unsigned int GetHash(GameCore::MomentTypes eType);
// XP2 declaration 0x2952030
GameCore::MomentTypes GetIndex(GameCore::MomentTypes eType);
// XP2 declaration 0x2952050
const char * GetName(GameCore::MomentTypes eType);
// XP2 declaration 0x2952090
unsigned int GetHash(GameCore::WMDTypes eType);
// XP2 declaration 0x29520b0
GameCore::WMDTypes GetIndex(GameCore::WMDTypes eType);
// XP2 declaration 0x29520d0
const char * GetName(GameCore::WMDTypes eType);
// XP2 declaration 0x2952110
unsigned int GetHash(GameCore::AgendaTypes eType);
// XP2 declaration 0x2952130
GameCore::AgendaTypes GetIndex(GameCore::AgendaTypes eType);
// XP2 declaration 0x2952150
const char * GetName(GameCore::AgendaTypes eType);
// XP2 declaration 0x2952190
unsigned int GetHash(GameCore::HandicapTypes eType);
// XP2 declaration 0x29521b0
GameCore::HandicapTypes GetIndex(GameCore::HandicapTypes eType);
// XP2 declaration 0x29521d0
const char * GetName(GameCore::HandicapTypes eType);
// XP2 declaration 0x2952250
const char * GetName(GameCore::TechTypes eType);
// XP2 declaration 0x29522d0
const char * GetName(GameCore::ReligionTypes eType);
// XP2 declaration 0x2952310
unsigned int GetHash(GameCore::BeliefTypes eType);
// XP2 declaration 0x2952350
const char * GetName(GameCore::BeliefTypes eType);
// XP2 declaration 0x2952390
unsigned int GetHash(GameCore::AllianceTypes eType);
// XP2 declaration 0x29523d0
const char * GetName(GameCore::AllianceTypes eType);
// XP2 declaration 0x2952410
unsigned int GetHash(GameCore::EmergencyTypes eType);
// XP2 declaration 0x2952430
GameCore::EmergencyTypes GetIndex(GameCore::EmergencyTypes eType);
// XP2 declaration 0x2952450
const char * GetName(GameCore::EmergencyTypes eType);
// XP2 declaration 0x2952490
unsigned int GetHash(GameCore::AI::AiEvent eType);
// XP2 declaration 0x29524b0
GameCore::AI::AiEvent GetIndex(GameCore::AI::AiEvent eType);
// XP2 declaration 0x29524d0
const char * GetName(GameCore::AI::AiEvent eType);
// XP2 declaration 0x2952510
unsigned int GetHash(GameCore::AI::CitySiteConditions eType);
// XP2 declaration 0x2952530
GameCore::AI::CitySiteConditions GetIndex(GameCore::AI::CitySiteConditions eType);
// XP2 declaration 0x2952550
const char * GetName(GameCore::AI::CitySiteConditions eType);
// XP2 declaration 0x2952590
unsigned int GetHash(GameCore::AI::CitySettlementPreferences eType);
// XP2 declaration 0x29525b0
GameCore::AI::CitySettlementPreferences GetIndex(GameCore::AI::CitySettlementPreferences eType);
// XP2 declaration 0x29525d0
const char * GetName(GameCore::AI::CitySettlementPreferences eType);
// XP2 declaration 0x2952610
unsigned int GetHash(GameCore::AI::AiScoutUseType eType);
// XP2 declaration 0x2952630
GameCore::AI::AiScoutUseType GetIndex(GameCore::AI::AiScoutUseType eType);
// XP2 declaration 0x2952650
const char * GetName(GameCore::AI::AiScoutUseType eType);
// XP2 declaration 0x2952690
unsigned int GetHash(GameCore::AI::AiTargetType eType);
// XP2 declaration 0x29526b0
GameCore::AI::AiTargetType GetIndex(GameCore::AI::AiTargetType eType);
// XP2 declaration 0x29526d0
const char * GetName(GameCore::AI::AiTargetType eType);
// XP2 declaration 0x2952710
unsigned int GetHash(GameCore::AI::DiplomaticActions eType);
// XP2 declaration 0x2952750
const char * GetName(GameCore::AI::DiplomaticActions eType);
// XP2 declaration 0x2952790
unsigned int GetHash(GameCore::AI::DiplomaticStates eType);
// XP2 declaration 0x29527b0
GameCore::AI::DiplomaticStates GetIndex(GameCore::AI::DiplomaticStates eType);
// XP2 declaration 0x29527d0
const char * GetName(GameCore::AI::DiplomaticStates eType);
// XP2 declaration 0x2952810
unsigned int GetHash(GameCore::AI::MoveType eType);
// XP2 declaration 0x2952830
GameCore::AI::MoveType GetIndex(GameCore::AI::MoveType eType);
// XP2 declaration 0x2952850
const char * GetName(GameCore::AI::MoveType eType);
// XP2 declaration 0x2952890
unsigned int GetHash(GameCore::PseudoYieldTypes eType);
// XP2 declaration 0x29528b0
GameCore::PseudoYieldTypes GetIndex(GameCore::PseudoYieldTypes eType);
// XP2 declaration 0x29528d0
const char * GetName(GameCore::PseudoYieldTypes eType);
// XP2 declaration 0x2952910
unsigned int GetHash(GameCore::AI::BehaviorTree::NODE_TYPE eType);
// XP2 declaration 0x2952930
GameCore::AI::BehaviorTree::NODE_TYPE GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE eType);
// XP2 declaration 0x2952950
const char * GetName(GameCore::AI::BehaviorTree::NODE_TYPE eType);
// XP2 declaration 0x2952990
unsigned int GetHash(GameCore::GreatWorkTypes eType);
// XP2 declaration 0x29529b0
GameCore::GreatWorkTypes GetIndex(GameCore::GreatWorkTypes eType);
// XP2 declaration 0x29529d0
const char * GetName(GameCore::GreatWorkTypes eType);
// XP2 declaration 0x2952a10
unsigned int GetHash(GameCore::GreatPersonIndividualTypes eType);
// XP2 declaration 0x2952a50
const char * GetName(GameCore::GreatPersonIndividualTypes eType);
// XP2 declaration 0x2952ab0
GameCore::ProjectTypes GetIndex(GameCore::ProjectTypes eType);
// XP2 declaration 0x2952ad0
const char * GetName(GameCore::ProjectTypes eType);
// XP2 declaration 0x2952b10
unsigned int GetHash(GameCore::DefeatTypes eType);
// XP2 declaration 0x2952b30
GameCore::DefeatTypes GetIndex(GameCore::DefeatTypes eType);
// XP2 declaration 0x2952b50
const char * GetName(GameCore::DefeatTypes eType);
// XP2 declaration 0x2952b90
unsigned int GetHash(GameCore::VictoryTypes eType);
// XP2 declaration 0x2952bb0
GameCore::VictoryTypes GetIndex(GameCore::VictoryTypes eType);
// XP2 declaration 0x2952bd0
const char * GetName(GameCore::VictoryTypes eType);
// XP2 declaration 0x2952c50
const char * GetName(GameCore::UnitOperationTypes eType);
// XP2 declaration 0x2952c90
unsigned int GetHash(GameCore::GovernmentBonusTypes eType);
// XP2 declaration 0x2952cd0
const char * GetName(GameCore::GovernmentBonusTypes eType);
// XP2 declaration 0x2952d10
unsigned int GetHash(GameCore::UnitCommandTypes eType);
// XP2 declaration 0x2952d30
GameCore::UnitCommandTypes GetIndex(GameCore::UnitCommandTypes eType);
// XP2 declaration 0x2952d50
const char * GetName(GameCore::UnitCommandTypes eType);
// XP2 declaration 0x2952d90
unsigned int GetHash(GameCore::GreatWorkSlotTypes eType);
// XP2 declaration 0x2952db0
GameCore::GreatWorkSlotTypes GetIndex(GameCore::GreatWorkSlotTypes eType);
// XP2 declaration 0x2952dd0
const char * GetName(GameCore::GreatWorkSlotTypes eType);
// XP2 declaration 0x2952e30
GameCore::GreatWorkObjectTypes GetIndex(GameCore::GreatWorkObjectTypes eType);
// XP2 declaration 0x2952e50
const char * GetName(GameCore::GreatWorkObjectTypes eType);
// XP2 declaration 0x2952e90
unsigned int GetHash(GameCore::QuestTypes eType);
// XP2 declaration 0x2952ed0
const char * GetName(GameCore::QuestTypes eType);
// XP2 declaration 0x2952f10
unsigned int GetHash(GameCore::WarTypes eType);
// XP2 declaration 0x2952f30
GameCore::WarTypes GetIndex(GameCore::WarTypes eType);
// XP2 declaration 0x2952f50
const char * GetName(GameCore::WarTypes eType);
// XP2 declaration 0x2952f90
unsigned int GetHash(GameCore::TurnSegmentTypes eType);
// XP2 declaration 0x2952fb0
GameCore::TurnSegmentTypes GetIndex(GameCore::TurnSegmentTypes eType);
// XP2 declaration 0x2952fd0
const char * GetName(GameCore::TurnSegmentTypes eType);
// XP2 declaration 0x2953030
GameCore::GovernorTypes GetIndex(GameCore::GovernorTypes eType);
// XP2 declaration 0x2953050
const char * GetName(GameCore::GovernorTypes eType);
// XP2 declaration 0x2953090
unsigned int GetHash(GameCore::GovernorPromotionTypes eType);
// XP2 declaration 0x29530b0
GameCore::GovernorPromotionTypes GetIndex(GameCore::GovernorPromotionTypes eType);
// XP2 declaration 0x29530d0
const char * GetName(GameCore::GovernorPromotionTypes eType);
// XP2 declaration 0x2953110
unsigned int GetHash(GameCore::HappinessTypes eType);
// XP2 declaration 0x2953130
GameCore::HappinessTypes GetIndex(GameCore::HappinessTypes eType);
// XP2 declaration 0x2953150
const char * GetName(GameCore::HappinessTypes eType);
// XP2 declaration 0x2953190
unsigned int GetHash(GameCore::CommemorationTypes eType);
// XP2 declaration 0x29531b0
GameCore::CommemorationTypes GetIndex(GameCore::CommemorationTypes eType);
// XP2 declaration 0x29531d0
const char * GetName(GameCore::CommemorationTypes eType);
// XP2 declaration 0x2953210
unsigned int GetHash(GameCore::LoyaltyLevels eType);
// XP2 declaration 0x2953230
GameCore::LoyaltyLevels GetIndex(GameCore::LoyaltyLevels eType);
// XP2 declaration 0x2953250
const char * GetName(GameCore::LoyaltyLevels eType);
// XP2 declaration 0x2953290
unsigned int GetHash(GameCore::SecretSocietyTypes eType);
// XP2 declaration 0x29532b0
GameCore::SecretSocietyTypes GetIndex(GameCore::SecretSocietyTypes eType);
// XP2 declaration 0x29532d0
const char * GetName(GameCore::SecretSocietyTypes eType);
// XP2 declaration 0x2953310
unsigned int GetHash(GameCore::HeroClassTypes eType);
// XP2 declaration 0x2953330
GameCore::HeroClassTypes GetIndex(GameCore::HeroClassTypes eType);
// XP2 declaration 0x2953350
const char * GetName(GameCore::HeroClassTypes eType);
// XP2 declaration 0x2953390
unsigned int GetHash(GameCore::RandomEventTypes eType);
// XP2 declaration 0x29533b0
GameCore::RandomEventTypes GetIndex(GameCore::RandomEventTypes eType);
// XP2 declaration 0x29533d0
const char * GetName(GameCore::RandomEventTypes eType);
// XP2 declaration 0x2953410
unsigned int GetHash(GameCore::NamedDesertTypes eType);
// XP2 declaration 0x2953430
GameCore::NamedDesertTypes GetIndex(GameCore::NamedDesertTypes eType);
// XP2 declaration 0x2953450
const char * GetName(GameCore::NamedDesertTypes eType);
// XP2 declaration 0x2953490
unsigned int GetHash(GameCore::NamedMountainTypes eType);
// XP2 declaration 0x29534b0
GameCore::NamedMountainTypes GetIndex(GameCore::NamedMountainTypes eType);
// XP2 declaration 0x29534d0
const char * GetName(GameCore::NamedMountainTypes eType);
// XP2 declaration 0x2953510
unsigned int GetHash(GameCore::NamedRiverTypes eType);
// XP2 declaration 0x2953530
GameCore::NamedRiverTypes GetIndex(GameCore::NamedRiverTypes eType);
// XP2 declaration 0x2953550
const char * GetName(GameCore::NamedRiverTypes eType);
// XP2 declaration 0x2953590
unsigned int GetHash(GameCore::NamedVolcanoTypes eType);
// XP2 declaration 0x29535b0
GameCore::NamedVolcanoTypes GetIndex(GameCore::NamedVolcanoTypes eType);
// XP2 declaration 0x29535d0
const char * GetName(GameCore::NamedVolcanoTypes eType);
// XP2 declaration 0x2953610
unsigned int GetHash(GameCore::RealismSettingTypes eType);
// XP2 declaration 0x2953630
GameCore::RealismSettingTypes GetIndex(GameCore::RealismSettingTypes eType);
// XP2 declaration 0x2953650
const char * GetName(GameCore::RealismSettingTypes eType);
// XP2 declaration 0x2953690
unsigned int GetHash(GameCore::ResolutionTypes eType);
// XP2 declaration 0x29536d0
const char * GetName(GameCore::ResolutionTypes eType);
// XP2 declaration 0x2953710
unsigned int GetHash(GameCore::DiscussionTypes eType);
// XP2 declaration 0x2953730
GameCore::DiscussionTypes GetIndex(GameCore::DiscussionTypes eType);
// XP2 declaration 0x2953750
const char * GetName(GameCore::DiscussionTypes eType);
// XP2 declaration 0x2953790
unsigned int GetHash(GameCore::RockBandResultTypes eType);
// XP2 declaration 0x29537b0
GameCore::RockBandResultTypes GetIndex(GameCore::RockBandResultTypes eType);
// XP2 declaration 0x29537d0
const char * GetName(GameCore::RockBandResultTypes eType);
// XP2 declaration 0x2953830
GameCore::GreatPersonClassTypes GetIndex(GameCore::GreatPersonClassTypes eType);
// XP2 declaration 0x2953850
const char * GetName(GameCore::GreatPersonClassTypes eType);
// XP2 declaration 0x29538d0
const char * GetName(GameCore::UnitPromotionClassTypes eType);
// XP2 declaration 0x2953930
GameCore::MinorCivBonusTypes GetIndex(GameCore::MinorCivBonusTypes eType);
// XP2 declaration 0x2953950
const char * GetName(GameCore::MinorCivBonusTypes eType);
// XP2 declaration 0x2953990
unsigned int GetHash(GameCore::DeforestationTypes eType);
// XP2 declaration 0x29539b0
GameCore::DeforestationTypes GetIndex(GameCore::DeforestationTypes eType);
// XP2 declaration 0x29539d0
const char * GetName(GameCore::DeforestationTypes eType);
// XP2 declaration 0x2953a10
unsigned int GetHash(GameCore::DeforestationEffectTypes eType);
// XP2 declaration 0x2953a30
GameCore::DeforestationEffectTypes GetIndex(GameCore::DeforestationEffectTypes eType);
// XP2 declaration 0x2953a50
const char * GetName(GameCore::DeforestationEffectTypes eType);
// XP2 declaration 0x2953a90
unsigned int GetHash(GameCore::CoastalLowlandTypes eType);
// XP2 declaration 0x2953ad0
const char * GetName(GameCore::CoastalLowlandTypes eType);
// XP2 declaration 0x2953b10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">);
// XP2 declaration 0x2953b70
GameCore::UnitTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">);
// XP2 declaration 0x2953bd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">);
// XP2 declaration 0x2953c50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">);
// XP2 declaration 0x2953cd0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">);
// XP2 declaration 0x2953d30
GameCore::UnitAbilityTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">);
// XP2 declaration 0x2953d90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">);
// XP2 declaration 0x2953e10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">);
// XP2 declaration 0x2953ef0
GameCore::BuildingTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">);
// XP2 declaration 0x2953f50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">);
// XP2 declaration 0x2953fd0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">);
// XP2 declaration 0x2954050
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">);
// XP2 declaration 0x29540b0
GameCore::CivilizationTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">);
// XP2 declaration 0x2954110
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">);
// XP2 declaration 0x2954190
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">);
// XP2 declaration 0x2954210
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>"> & kDefinitions, GameCore::CivilizationLevelTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>, GameCore::CivilizationLevelTypes">);
// XP2 declaration 0x2954270
GameCore::CivilizationLevelTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>"> & kDefinitions, GameCore::CivilizationLevelTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>, GameCore::CivilizationLevelTypes">);
// XP2 declaration 0x29542d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>"> & kDefinitions, GameCore::CivilizationLevelTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>, GameCore::CivilizationLevelTypes">);
// XP2 declaration 0x2954350
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">);
// XP2 declaration 0x29543b0
GameCore::LeaderTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">);
// XP2 declaration 0x2954410
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">);
// XP2 declaration 0x2954490
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">);
// XP2 declaration 0x2954510
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">);
// XP2 declaration 0x29545d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">);
// XP2 declaration 0x2954650
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">);
// XP2 declaration 0x2954730
GameCore::FeatureTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">);
// XP2 declaration 0x2954790
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">);
// XP2 declaration 0x2954810
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">);
// XP2 declaration 0x2954950
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">);
// XP2 declaration 0x29549d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">);
// XP2 declaration 0x2954ab0
GameCore::YieldTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">);
// XP2 declaration 0x2954b10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">);
// XP2 declaration 0x2954b90
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">);
// XP2 declaration 0x2954cd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">);
// XP2 declaration 0x2954d50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">);
// XP2 declaration 0x2954e90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">);
// XP2 declaration 0x2954f10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">);
// XP2 declaration 0x2954f90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">);
// XP2 declaration 0x2954ff0
GameCore::TerrainTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">);
// XP2 declaration 0x2955050
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">);
// XP2 declaration 0x29550d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">);
// XP2 declaration 0x2955150
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">);
// XP2 declaration 0x29551b0
GameCore::TerrainClassTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">);
// XP2 declaration 0x2955210
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">);
// XP2 declaration 0x2955290
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">);
// XP2 declaration 0x29553d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">);
// XP2 declaration 0x2955450
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">);
// XP2 declaration 0x29554d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">);
// XP2 declaration 0x2955530
GameCore::MapSizeTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">);
// XP2 declaration 0x2955590
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">);
// XP2 declaration 0x2955610
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">);
// XP2 declaration 0x2955690
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">);
// XP2 declaration 0x29556f0
GameCore::ContinentTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">);
// XP2 declaration 0x2955750
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">);
// XP2 declaration 0x29557d0
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">);
// XP2 declaration 0x2955910
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">);
// XP2 declaration 0x2955990
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">);
// XP2 declaration 0x2955a10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">);
// XP2 declaration 0x2955a70
GameCore::CivicTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">);
// XP2 declaration 0x2955ad0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">);
// XP2 declaration 0x2955b50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">);
// XP2 declaration 0x2955bd0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">);
// XP2 declaration 0x2955c90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">);
// XP2 declaration 0x2955d10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">);
// XP2 declaration 0x2955d90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">);
// XP2 declaration 0x2955e50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">);
// XP2 declaration 0x2955ed0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">);
// XP2 declaration 0x2955f50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">);
// XP2 declaration 0x2955fb0
GameCore::UnitPromotionTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">);
// XP2 declaration 0x2956010
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">);
// XP2 declaration 0x2956090
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">);
// XP2 declaration 0x2956110
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">);
// XP2 declaration 0x2956170
GameCore::GossipTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">);
// XP2 declaration 0x29561d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">);
// XP2 declaration 0x2956250
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">);
// XP2 declaration 0x29562d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">);
// XP2 declaration 0x2956330
GameCore::MomentTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">);
// XP2 declaration 0x2956390
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">);
// XP2 declaration 0x2956410
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">);
// XP2 declaration 0x2956650
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">);
// XP2 declaration 0x29566b0
GameCore::AgendaTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">);
// XP2 declaration 0x2956710
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">);
// XP2 declaration 0x2956790
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">);
// XP2 declaration 0x29567f0
GameCore::HandicapTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">);
// XP2 declaration 0x2956850
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">);
// XP2 declaration 0x29568d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">);
// XP2 declaration 0x2956950
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">);
// XP2 declaration 0x29569b0
GameCore::TechTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">);
// XP2 declaration 0x2956a10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">);
// XP2 declaration 0x2956a90
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">);
// XP2 declaration 0x2956bd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">);
// XP2 declaration 0x2956c50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">);
// XP2 declaration 0x2956cd0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">);
// XP2 declaration 0x2956d90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">);
// XP2 declaration 0x2956e10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">);
// XP2 declaration 0x2956e90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>"> & kDefinitions, GameCore::AllianceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, GameCore::AllianceTypes">);
// XP2 declaration 0x2956ef0
GameCore::AllianceTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>"> & kDefinitions, GameCore::AllianceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, GameCore::AllianceTypes">);
// XP2 declaration 0x2956f50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>"> & kDefinitions, GameCore::AllianceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, GameCore::AllianceTypes">);
// XP2 declaration 0x2956fd0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>"> & kDefinitions, GameCore::AllianceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, GameCore::AllianceTypes">);
// XP2 declaration 0x2957050
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & kDefinitions, GameCore::EmergencyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::EmergencyTypes">);
// XP2 declaration 0x29570b0
GameCore::EmergencyTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & kDefinitions, GameCore::EmergencyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::EmergencyTypes">);
// XP2 declaration 0x2957110
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & kDefinitions, GameCore::EmergencyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::EmergencyTypes">);
// XP2 declaration 0x2957190
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & kDefinitions, GameCore::EmergencyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::EmergencyTypes">);
// XP2 declaration 0x2957210
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>"> & kDefinitions, GameCore::AI::AiEvent eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>, GameCore::AI::AiEvent">);
// XP2 declaration 0x2957270
GameCore::AI::AiEvent GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>"> & kDefinitions, GameCore::AI::AiEvent eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>, GameCore::AI::AiEvent">);
// XP2 declaration 0x29572d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>"> & kDefinitions, GameCore::AI::AiEvent eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>, GameCore::AI::AiEvent">);
// XP2 declaration 0x2957350
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>"> & kDefinitions, GameCore::AI::CitySiteConditions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>, GameCore::AI::CitySiteConditions">);
// XP2 declaration 0x29573b0
GameCore::AI::CitySiteConditions GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>"> & kDefinitions, GameCore::AI::CitySiteConditions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>, GameCore::AI::CitySiteConditions">);
// XP2 declaration 0x2957410
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>"> & kDefinitions, GameCore::AI::CitySiteConditions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>, GameCore::AI::CitySiteConditions">);
// XP2 declaration 0x2957490
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>"> & kDefinitions, GameCore::AI::CitySettlementPreferences eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>, GameCore::AI::CitySettlementPreferences">);
// XP2 declaration 0x29574f0
GameCore::AI::CitySettlementPreferences GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>"> & kDefinitions, GameCore::AI::CitySettlementPreferences eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>, GameCore::AI::CitySettlementPreferences">);
// XP2 declaration 0x2957550
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>"> & kDefinitions, GameCore::AI::CitySettlementPreferences eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>, GameCore::AI::CitySettlementPreferences">);
// XP2 declaration 0x29575d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>"> & kDefinitions, GameCore::AI::AiScoutUseType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, GameCore::AI::AiScoutUseType">);
// XP2 declaration 0x2957630
GameCore::AI::AiScoutUseType GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>"> & kDefinitions, GameCore::AI::AiScoutUseType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, GameCore::AI::AiScoutUseType">);
// XP2 declaration 0x2957690
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>"> & kDefinitions, GameCore::AI::AiScoutUseType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, GameCore::AI::AiScoutUseType">);
// XP2 declaration 0x2957710
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>"> & kDefinitions, GameCore::AI::AiTargetType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, GameCore::AI::AiTargetType">);
// XP2 declaration 0x2957770
GameCore::AI::AiTargetType GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>"> & kDefinitions, GameCore::AI::AiTargetType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, GameCore::AI::AiTargetType">);
// XP2 declaration 0x29577d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>"> & kDefinitions, GameCore::AI::AiTargetType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, GameCore::AI::AiTargetType">);
// XP2 declaration 0x2957850
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & kDefinitions, GameCore::AI::DiplomaticActions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::AI::DiplomaticActions">);
// XP2 declaration 0x29578b0
GameCore::AI::DiplomaticActions GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & kDefinitions, GameCore::AI::DiplomaticActions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::AI::DiplomaticActions">);
// XP2 declaration 0x2957910
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & kDefinitions, GameCore::AI::DiplomaticActions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::AI::DiplomaticActions">);
// XP2 declaration 0x2957990
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & kDefinitions, GameCore::AI::DiplomaticActions eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::AI::DiplomaticActions">);
// XP2 declaration 0x2957a10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>"> & kDefinitions, GameCore::AI::DiplomaticStates eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::AI::DiplomaticStates">);
// XP2 declaration 0x2957a70
GameCore::AI::DiplomaticStates GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>"> & kDefinitions, GameCore::AI::DiplomaticStates eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::AI::DiplomaticStates">);
// XP2 declaration 0x2957ad0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>"> & kDefinitions, GameCore::AI::DiplomaticStates eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::AI::DiplomaticStates">);
// XP2 declaration 0x2957b50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>"> & kDefinitions, GameCore::AI::DiplomaticStates eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>, GameCore::AI::DiplomaticStates">);
// XP2 declaration 0x2957bd0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>"> & kDefinitions, GameCore::AI::MoveType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>, GameCore::AI::MoveType">);
// XP2 declaration 0x2957c30
GameCore::AI::MoveType GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>"> & kDefinitions, GameCore::AI::MoveType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>, GameCore::AI::MoveType">);
// XP2 declaration 0x2957c90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>"> & kDefinitions, GameCore::AI::MoveType eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>, GameCore::AI::MoveType">);
// XP2 declaration 0x2957d10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>"> & kDefinitions, GameCore::PseudoYieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, GameCore::PseudoYieldTypes">);
// XP2 declaration 0x2957d70
GameCore::PseudoYieldTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>"> & kDefinitions, GameCore::PseudoYieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, GameCore::PseudoYieldTypes">);
// XP2 declaration 0x2957dd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>"> & kDefinitions, GameCore::PseudoYieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, GameCore::PseudoYieldTypes">);
// XP2 declaration 0x2957e50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>"> & kDefinitions, GameCore::AI::BehaviorTree::NODE_TYPE eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, GameCore::AI::BehaviorTree::NODE_TYPE">);
// XP2 declaration 0x2957eb0
GameCore::AI::BehaviorTree::NODE_TYPE GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>"> & kDefinitions, GameCore::AI::BehaviorTree::NODE_TYPE eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, GameCore::AI::BehaviorTree::NODE_TYPE">);
// XP2 declaration 0x2957f10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>"> & kDefinitions, GameCore::AI::BehaviorTree::NODE_TYPE eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, GameCore::AI::BehaviorTree::NODE_TYPE">);
// XP2 declaration 0x2957f90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>"> & kDefinitions, GameCore::GreatWorkTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::GreatWorkTypes">);
// XP2 declaration 0x2957ff0
GameCore::GreatWorkTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>"> & kDefinitions, GameCore::GreatWorkTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::GreatWorkTypes">);
// XP2 declaration 0x2958050
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>"> & kDefinitions, GameCore::GreatWorkTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::GreatWorkTypes">);
// XP2 declaration 0x29580d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>"> & kDefinitions, GameCore::GreatWorkTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::GreatWorkTypes">);
// XP2 declaration 0x2958150
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">);
// XP2 declaration 0x2958210
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">);
// XP2 declaration 0x2958290
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">);
// XP2 declaration 0x2958370
GameCore::ProjectTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">);
// XP2 declaration 0x29583d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">);
// XP2 declaration 0x2958450
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">);
// XP2 declaration 0x29584d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>"> & kDefinitions, GameCore::DefeatTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>, GameCore::DefeatTypes">);
// XP2 declaration 0x2958530
GameCore::DefeatTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>"> & kDefinitions, GameCore::DefeatTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>, GameCore::DefeatTypes">);
// XP2 declaration 0x2958590
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>"> & kDefinitions, GameCore::DefeatTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>, GameCore::DefeatTypes">);
// XP2 declaration 0x2958610
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>"> & kDefinitions, GameCore::DefeatTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>, GameCore::DefeatTypes">);
// XP2 declaration 0x2958690
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">);
// XP2 declaration 0x29586f0
GameCore::VictoryTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">);
// XP2 declaration 0x2958750
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">);
// XP2 declaration 0x29587d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">);
// XP2 declaration 0x2958910
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>"> & kDefinitions, GameCore::UnitOperationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, GameCore::UnitOperationTypes">);
// XP2 declaration 0x2958990
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>"> & kDefinitions, GameCore::UnitOperationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, GameCore::UnitOperationTypes">);
// XP2 declaration 0x2958a10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>"> & kDefinitions, GameCore::GovernmentBonusTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>, GameCore::GovernmentBonusTypes">);
// XP2 declaration 0x2958ad0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>"> & kDefinitions, GameCore::GovernmentBonusTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>, GameCore::GovernmentBonusTypes">);
// XP2 declaration 0x2958b50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>"> & kDefinitions, GameCore::UnitCommandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::UnitCommandTypes">);
// XP2 declaration 0x2958bb0
GameCore::UnitCommandTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>"> & kDefinitions, GameCore::UnitCommandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::UnitCommandTypes">);
// XP2 declaration 0x2958c10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>"> & kDefinitions, GameCore::UnitCommandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::UnitCommandTypes">);
// XP2 declaration 0x2958c90
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>"> & kDefinitions, GameCore::UnitCommandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::UnitCommandTypes">);
// XP2 declaration 0x2958d10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>"> & kDefinitions, GameCore::GreatWorkSlotTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>, GameCore::GreatWorkSlotTypes">);
// XP2 declaration 0x2958d70
GameCore::GreatWorkSlotTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>"> & kDefinitions, GameCore::GreatWorkSlotTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>, GameCore::GreatWorkSlotTypes">);
// XP2 declaration 0x2958dd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>"> & kDefinitions, GameCore::GreatWorkSlotTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>, GameCore::GreatWorkSlotTypes">);
// XP2 declaration 0x2958eb0
GameCore::GreatWorkObjectTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>"> & kDefinitions, GameCore::GreatWorkObjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>, GameCore::GreatWorkObjectTypes">);
// XP2 declaration 0x2958f10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>"> & kDefinitions, GameCore::GreatWorkObjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>, GameCore::GreatWorkObjectTypes">);
// XP2 declaration 0x2958f90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>"> & kDefinitions, GameCore::QuestTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, GameCore::QuestTypes">);
// XP2 declaration 0x2959050
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>"> & kDefinitions, GameCore::QuestTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, GameCore::QuestTypes">);
// XP2 declaration 0x2959130
GameCore::WarTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>"> & kDefinitions, GameCore::WarTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>, GameCore::WarTypes">);
// XP2 declaration 0x2959190
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>"> & kDefinitions, GameCore::WarTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>, GameCore::WarTypes">);
// XP2 declaration 0x2959210
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>"> & kDefinitions, GameCore::TurnSegmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, GameCore::TurnSegmentTypes">);
// XP2 declaration 0x2959270
GameCore::TurnSegmentTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>"> & kDefinitions, GameCore::TurnSegmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, GameCore::TurnSegmentTypes">);
// XP2 declaration 0x29592d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>"> & kDefinitions, GameCore::TurnSegmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, GameCore::TurnSegmentTypes">);
// XP2 declaration 0x2959350
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>"> & kDefinitions, GameCore::TurnSegmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, GameCore::TurnSegmentTypes">);
// XP2 declaration 0x2959430
GameCore::GovernorTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>"> & kDefinitions, GameCore::GovernorTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::GovernorTypes">);
// XP2 declaration 0x2959490
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>"> & kDefinitions, GameCore::GovernorTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::GovernorTypes">);
// XP2 declaration 0x2959510
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>"> & kDefinitions, GameCore::GovernorTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::GovernorTypes">);
// XP2 declaration 0x2959590
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & kDefinitions, GameCore::GovernorPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::GovernorPromotionTypes">);
// XP2 declaration 0x29595f0
GameCore::GovernorPromotionTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & kDefinitions, GameCore::GovernorPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::GovernorPromotionTypes">);
// XP2 declaration 0x2959650
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & kDefinitions, GameCore::GovernorPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::GovernorPromotionTypes">);
// XP2 declaration 0x29596d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & kDefinitions, GameCore::GovernorPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, GameCore::GovernorPromotionTypes">);
// XP2 declaration 0x2959750
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & kDefinitions, GameCore::HappinessTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>, GameCore::HappinessTypes">);
// XP2 declaration 0x29597b0
GameCore::HappinessTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & kDefinitions, GameCore::HappinessTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>, GameCore::HappinessTypes">);
// XP2 declaration 0x2959810
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & kDefinitions, GameCore::HappinessTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>, GameCore::HappinessTypes">);
// XP2 declaration 0x2959890
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & kDefinitions, GameCore::HappinessTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>, GameCore::HappinessTypes">);
// XP2 declaration 0x2959910
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>"> & kDefinitions, GameCore::CommemorationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::CommemorationTypes">);
// XP2 declaration 0x2959970
GameCore::CommemorationTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>"> & kDefinitions, GameCore::CommemorationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::CommemorationTypes">);
// XP2 declaration 0x29599d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>"> & kDefinitions, GameCore::CommemorationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::CommemorationTypes">);
// XP2 declaration 0x2959a50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>"> & kDefinitions, GameCore::LoyaltyLevels eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>, GameCore::LoyaltyLevels">);
// XP2 declaration 0x2959ab0
GameCore::LoyaltyLevels GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>"> & kDefinitions, GameCore::LoyaltyLevels eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>, GameCore::LoyaltyLevels">);
// XP2 declaration 0x2959b10
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>"> & kDefinitions, GameCore::LoyaltyLevels eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>, GameCore::LoyaltyLevels">);
// XP2 declaration 0x2959b90
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>"> & kDefinitions, GameCore::LoyaltyLevels eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>, GameCore::LoyaltyLevels">);
// XP2 declaration 0x2959f90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">);
// XP2 declaration 0x2959ff0
GameCore::RandomEventTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">);
// XP2 declaration 0x295a050
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">);
// XP2 declaration 0x295a0d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">);
// XP2 declaration 0x295a150
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>"> & kDefinitions, GameCore::NamedDesertTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>, GameCore::NamedDesertTypes">);
// XP2 declaration 0x295a1b0
GameCore::NamedDesertTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>"> & kDefinitions, GameCore::NamedDesertTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>, GameCore::NamedDesertTypes">);
// XP2 declaration 0x295a210
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>"> & kDefinitions, GameCore::NamedDesertTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>, GameCore::NamedDesertTypes">);
// XP2 declaration 0x295a290
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>"> & kDefinitions, GameCore::NamedDesertTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>, GameCore::NamedDesertTypes">);
// XP2 declaration 0x295a310
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>"> & kDefinitions, GameCore::NamedMountainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>, GameCore::NamedMountainTypes">);
// XP2 declaration 0x295a370
GameCore::NamedMountainTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>"> & kDefinitions, GameCore::NamedMountainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>, GameCore::NamedMountainTypes">);
// XP2 declaration 0x295a3d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>"> & kDefinitions, GameCore::NamedMountainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>, GameCore::NamedMountainTypes">);
// XP2 declaration 0x295a450
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>"> & kDefinitions, GameCore::NamedMountainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>, GameCore::NamedMountainTypes">);
// XP2 declaration 0x295a4d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>"> & kDefinitions, GameCore::NamedRiverTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>, GameCore::NamedRiverTypes">);
// XP2 declaration 0x295a530
GameCore::NamedRiverTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>"> & kDefinitions, GameCore::NamedRiverTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>, GameCore::NamedRiverTypes">);
// XP2 declaration 0x295a590
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>"> & kDefinitions, GameCore::NamedRiverTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>, GameCore::NamedRiverTypes">);
// XP2 declaration 0x295a610
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>"> & kDefinitions, GameCore::NamedRiverTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>, GameCore::NamedRiverTypes">);
// XP2 declaration 0x295a690
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>"> & kDefinitions, GameCore::NamedVolcanoTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>, GameCore::NamedVolcanoTypes">);
// XP2 declaration 0x295a6f0
GameCore::NamedVolcanoTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>"> & kDefinitions, GameCore::NamedVolcanoTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>, GameCore::NamedVolcanoTypes">);
// XP2 declaration 0x295a750
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>"> & kDefinitions, GameCore::NamedVolcanoTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>, GameCore::NamedVolcanoTypes">);
// XP2 declaration 0x295a7d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>"> & kDefinitions, GameCore::NamedVolcanoTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>, GameCore::NamedVolcanoTypes">);
// XP2 declaration 0x295a850
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & kDefinitions, GameCore::RealismSettingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>, GameCore::RealismSettingTypes">);
// XP2 declaration 0x295a8b0
GameCore::RealismSettingTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & kDefinitions, GameCore::RealismSettingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>, GameCore::RealismSettingTypes">);
// XP2 declaration 0x295a910
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & kDefinitions, GameCore::RealismSettingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>, GameCore::RealismSettingTypes">);
// XP2 declaration 0x295a990
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & kDefinitions, GameCore::RealismSettingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>, GameCore::RealismSettingTypes">);
// XP2 declaration 0x295aa10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>"> & kDefinitions, GameCore::ResolutionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::ResolutionTypes">);
// XP2 declaration 0x295aad0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>"> & kDefinitions, GameCore::ResolutionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::ResolutionTypes">);
// XP2 declaration 0x295ab50
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>"> & kDefinitions, GameCore::ResolutionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::ResolutionTypes">);
// XP2 declaration 0x295abd0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>"> & kDefinitions, GameCore::DiscussionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::DiscussionTypes">);
// XP2 declaration 0x295ac30
GameCore::DiscussionTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>"> & kDefinitions, GameCore::DiscussionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::DiscussionTypes">);
// XP2 declaration 0x295ac90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>"> & kDefinitions, GameCore::DiscussionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::DiscussionTypes">);
// XP2 declaration 0x295ad10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>"> & kDefinitions, GameCore::DiscussionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::DiscussionTypes">);
// XP2 declaration 0x295ad90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>"> & kDefinitions, GameCore::RockBandResultTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>, GameCore::RockBandResultTypes">);
// XP2 declaration 0x295adf0
GameCore::RockBandResultTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>"> & kDefinitions, GameCore::RockBandResultTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>, GameCore::RockBandResultTypes">);
// XP2 declaration 0x295ae50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>"> & kDefinitions, GameCore::RockBandResultTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>, GameCore::RockBandResultTypes">);
// XP2 declaration 0x295aed0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>"> & kDefinitions, GameCore::RockBandResultTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>, GameCore::RockBandResultTypes">);
// XP2 declaration 0x295afb0
GameCore::GreatPersonClassTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>"> & kDefinitions, GameCore::GreatPersonClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x295b010
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>"> & kDefinitions, GameCore::GreatPersonClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x295b090
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>"> & kDefinitions, GameCore::GreatPersonClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x295b1d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & kDefinitions, GameCore::UnitPromotionClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::UnitPromotionClassTypes">);
// XP2 declaration 0x295b250
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & kDefinitions, GameCore::UnitPromotionClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::UnitPromotionClassTypes">);
// XP2 declaration 0x295b330
GameCore::MinorCivBonusTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>"> & kDefinitions, GameCore::MinorCivBonusTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, GameCore::MinorCivBonusTypes">);
// XP2 declaration 0x295b390
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>"> & kDefinitions, GameCore::MinorCivBonusTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, GameCore::MinorCivBonusTypes">);
// XP2 declaration 0x295b410
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>"> & kDefinitions, GameCore::MinorCivBonusTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, GameCore::MinorCivBonusTypes">);
// XP2 declaration 0x295b490
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>"> & kDefinitions, GameCore::DeforestationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>, GameCore::DeforestationTypes">);
// XP2 declaration 0x295b4f0
GameCore::DeforestationTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>"> & kDefinitions, GameCore::DeforestationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>, GameCore::DeforestationTypes">);
// XP2 declaration 0x295b550
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>"> & kDefinitions, GameCore::DeforestationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>, GameCore::DeforestationTypes">);
// XP2 declaration 0x295b5d0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>"> & kDefinitions, GameCore::DeforestationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>, GameCore::DeforestationTypes">);
// XP2 declaration 0x295b650
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>"> & kDefinitions, GameCore::DeforestationEffectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>, GameCore::DeforestationEffectTypes">);
// XP2 declaration 0x295b6b0
GameCore::DeforestationEffectTypes GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>"> & kDefinitions, GameCore::DeforestationEffectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>, GameCore::DeforestationEffectTypes">);
// XP2 declaration 0x295b710
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>"> & kDefinitions, GameCore::DeforestationEffectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>, GameCore::DeforestationEffectTypes">);
// XP2 declaration 0x295b790
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>"> & kDefinitions, GameCore::DeforestationEffectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>, GameCore::DeforestationEffectTypes">);
// XP2 declaration 0x295b810
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>"> & kDefinitions, GameCore::CoastalLowlandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>, GameCore::CoastalLowlandTypes">);
// XP2 declaration 0x295b8d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>"> & kDefinitions, GameCore::CoastalLowlandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>, GameCore::CoastalLowlandTypes">);
// XP2 declaration 0x295b950
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>"> & kDefinitions, GameCore::CoastalLowlandTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>, GameCore::CoastalLowlandTypes">);
} // namespace xp2::GameCore::Types
