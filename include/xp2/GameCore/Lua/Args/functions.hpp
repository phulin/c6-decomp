#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua::Args {

// XP2 declaration 0x276e560
void pushValue(xp2::Type<"lua_State"> * L, int t, xp2::Specialization<"int">);
// XP2 declaration 0x276e570
GameCore::PlayerTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::PlayerTypes">);
// XP2 declaration 0x276e6c0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::AI::DiplomaticThreat t, xp2::Specialization<"GameCore::AI::DiplomaticThreat">);
// XP2 declaration 0x276e740
void pushValue(xp2::Type<"lua_State"> * L, GameCore::AI::DiplomaticTrust t, xp2::Specialization<"GameCore::AI::DiplomaticTrust">);
// XP2 declaration 0x276e7c0
void pushValue(xp2::Type<"lua_State"> * L, const char * t, xp2::Specialization<"const char *">);
// XP2 declaration 0x276faa0
int toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"int">);
// XP2 declaration 0x276fb20
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BarbarianTribeTypes t, xp2::Specialization<"GameCore::BarbarianTribeTypes">);
// XP2 declaration 0x276fba0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BarbarianNameTypes t, xp2::Specialization<"GameCore::BarbarianNameTypes">);
// XP2 declaration 0x276fd10
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PlayerTypes t, xp2::Specialization<"GameCore::PlayerTypes">);
// XP2 declaration 0x276fe30
void pushValue(xp2::Type<"lua_State"> * L, bool t, xp2::Specialization<"bool">);
// XP2 declaration 0x276fe40
GameCore::UnitTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::UnitTypes">);
// XP2 declaration 0x2773a40
void pushValue(xp2::Type<"lua_State"> * L, unsigned int t, xp2::Specialization<"unsigned int">);
// XP2 declaration 0x27762a0
GameCore::BuildingTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x27763a0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkListIndex t, xp2::Specialization<"GameCore::GreatWorkListIndex">);
// XP2 declaration 0x2776430
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkSlotTypes t, xp2::Specialization<"GameCore::GreatWorkSlotTypes">);
// XP2 declaration 0x27764b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatWorkTypes t, xp2::Specialization<"GameCore::GreatWorkTypes">);
// XP2 declaration 0x27764c0
GameCore::GreatWorkListIndex toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatWorkListIndex">);
// XP2 declaration 0x27766a0
GameCore::YieldTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::YieldTypes">);
// XP2 declaration 0x2776730
bool toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"bool">);
// XP2 declaration 0x2779910
void pushValue(xp2::Type<"lua_State"> * L, const GameCore::FixedPoint t, xp2::Specialization<"FixedPointT<8> ">);
// XP2 declaration 0x2779a00
void pushValue(xp2::Type<"lua_State"> * L, const GameCore::IdentityConversionOutcome t, xp2::Specialization<"const GameCore::IdentityConversionOutcome">);
// XP2 declaration 0x2779a70
void pushValue(xp2::Type<"lua_State"> * L, const int t, xp2::Specialization<"const int">);
// XP2 declaration 0x2779b30
void pushValue(xp2::Type<"lua_State"> * L, GameCore::LoyaltyLevels t, xp2::Specialization<"GameCore::LoyaltyLevels">);
// XP2 declaration 0x277aa50
GameCore::DistrictTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DistrictTypes">);
// XP2 declaration 0x277bc00
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HappinessTypes t, xp2::Specialization<"GameCore::HappinessTypes">);
// XP2 declaration 0x277f670
void pushValue(xp2::Type<"lua_State"> * L, GameCore::ReligionTypes t, xp2::Specialization<"GameCore::ReligionTypes">);
// XP2 declaration 0x277f6d0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BeliefTypes t, xp2::Specialization<"GameCore::BeliefTypes">);
// XP2 declaration 0x277f7d0
GameCore::ReligionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ReligionTypes">);
// XP2 declaration 0x2782150
void pushValue(xp2::Type<"lua_State"> * L, GameCore::DistrictTypes t, xp2::Specialization<"GameCore::DistrictTypes">);
// XP2 declaration 0x27821e0
GameCore::DefenseTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DefenseTypes">);
// XP2 declaration 0x278ae90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TurnPhaseTypes t, xp2::Specialization<"GameCore::TurnPhaseTypes">);
// XP2 declaration 0x278af20
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TurnSegmentTypes t, xp2::Specialization<"GameCore::TurnSegmentTypes">);
// XP2 declaration 0x278c500
GameCore::ResourceTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ResourceTypes">);
// XP2 declaration 0x278ea30
void pushValue(xp2::Type<"lua_State"> * L, GameCore::EraTypes t, xp2::Specialization<"GameCore::EraTypes">);
// XP2 declaration 0x278f910
GameCore::GreatPersonIndividualTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">);
// XP2 declaration 0x2792b70
void pushValue(xp2::Type<"lua_State"> * L, GameCore::MomentTypes t, xp2::Specialization<"GameCore::MomentTypes">);
// XP2 declaration 0x2796880
GameCore::BeliefTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BeliefTypes">);
// XP2 declaration 0x2797620
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GovernorTypes t, xp2::Specialization<"GameCore::GovernorTypes">);
// XP2 declaration 0x27a11a0
void pushValue(xp2::Type<"lua_State"> * L, const xp2::Type<"std::__1::string"> t, xp2::Specialization<"std::__1::basic_string<char> ">);
// XP2 declaration 0x27a1360
GameCore::GovernmentTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GovernmentTypes">);
// XP2 declaration 0x27a13e0
GameCore::CivicTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::CivicTypes">);
// XP2 declaration 0x27a1620
GameCore::TechTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::TechTypes">);
// XP2 declaration 0x27a1680
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivicTypes t, xp2::Specialization<"GameCore::CivicTypes">);
// XP2 declaration 0x27a1760
GameCore::GovernmentBonusTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GovernmentBonusTypes">);
// XP2 declaration 0x27a18a0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::BuildingTypes t, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x27a32b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::DiplomaticVisibilityTypes t, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes">);
// XP2 declaration 0x27a3340
GameCore::DiplomaticVisibilitySources toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DiplomaticVisibilitySources">);
// XP2 declaration 0x27a3490
void pushValue(xp2::Type<"lua_State"> * L, GameCore::TechTypes t, xp2::Specialization<"GameCore::TechTypes">);
// XP2 declaration 0x27a4a90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HashID t, xp2::Specialization<"GameCore::HashID">);
// XP2 declaration 0x27a4b30
GameCore::HashID toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::HashID">);
// XP2 declaration 0x27a4e60
GameCore::GreatPersonClassTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x27a8080
GameCore::ProjectTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::ProjectTypes">);
// XP2 declaration 0x27ab330
GameCore::QuestTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::QuestTypes">);
// XP2 declaration 0x27af0b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::UnitTypes t, xp2::Specialization<"GameCore::UnitTypes">);
// XP2 declaration 0x27af540
void pushValue(xp2::Type<"lua_State"> * L, GameCore::MilitaryFormationTypes t, xp2::Specialization<"GameCore::MilitaryFormationTypes">);
// XP2 declaration 0x27af5b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::FormationClassTypes t, xp2::Specialization<"GameCore::FormationClassTypes">);
// XP2 declaration 0x27af650
void pushValue(xp2::Type<"lua_State"> * L, GameCore::UnitOperationTypes t, xp2::Specialization<"GameCore::UnitOperationTypes">);
// XP2 declaration 0x27b1150
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatPersonIndividualTypes t, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">);
// XP2 declaration 0x27b11b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::GreatPersonClassTypes t, xp2::Specialization<"GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x2c9fe10
GameCore::AI::Operation::OPERATION_POINTS toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::AI::Operation::OPERATION_POINTS">);
// XP2 declaration 0x2ca00d0
const char * toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"const char *">);
// XP2 declaration 0x2ca01f0
unsigned int toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"unsigned int">);
// XP2 declaration 0x2ca0a80
GameCore::BarbarianTribeTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BarbarianTribeTypes">);
// XP2 declaration 0x2ca0b20
GameCore::BarbarianNameTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BarbarianNameTypes">);
// XP2 declaration 0x2caaef0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Diplomacy::Deal::Item::Types t, xp2::Specialization<"GameCore::Diplomacy::Deal::Item::Types">);
// XP2 declaration 0x2cc9f30
GameCore::DirectionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DirectionTypes">);
// XP2 declaration 0x2cc9f90
void pushValue(xp2::Type<"lua_State"> * L, GameCore::FlowDirectionTypes t, xp2::Specialization<"GameCore::FlowDirectionTypes">);
// XP2 declaration 0x2cca060
void pushValue(xp2::Type<"lua_State"> * L, GameCore::RouteTypes t, xp2::Specialization<"GameCore::RouteTypes">);
// XP2 declaration 0x2cca0c0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::ImprovementTypes t, xp2::Specialization<"GameCore::ImprovementTypes">);
// XP2 declaration 0x2cd0480
void pushValue(xp2::Type<"lua_State"> * L, GameCore::EndTurnBlockingTypes t, xp2::Specialization<"GameCore::EndTurnBlockingTypes">);
// XP2 declaration 0x2cd0500
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Group::Types t, xp2::Specialization<"GameCore::Notifications::Group::Types">);
// XP2 declaration 0x2cd05d0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Severity::Types t, xp2::Specialization<"GameCore::Notifications::Severity::Types">);
// XP2 declaration 0x2cd0630
void pushValue(xp2::Type<"lua_State"> * L, GameCore::Notifications::Types t, xp2::Specialization<"GameCore::Notifications::Types">);
// XP2 declaration 0x2cd7300
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivilizationTypes t, xp2::Specialization<"GameCore::CivilizationTypes">);
// XP2 declaration 0x2cd7430
void pushValue(xp2::Type<"lua_State"> * L, GameCore::CivilizationLevelTypes t, xp2::Specialization<"GameCore::CivilizationLevelTypes">);
// XP2 declaration 0x2cd7490
void pushValue(xp2::Type<"lua_State"> * L, GameCore::LeaderTypes t, xp2::Specialization<"GameCore::LeaderTypes">);
// XP2 declaration 0x2cd74f0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::HandicapTypes t, xp2::Specialization<"GameCore::HandicapTypes">);
// XP2 declaration 0x2cd7550
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PlayerColorTypes t, xp2::Specialization<"GameCore::PlayerColorTypes">);
// XP2 declaration 0x2cd75b0
void pushValue(xp2::Type<"lua_State"> * L, GameCore::SlotStatus t, xp2::Specialization<"GameCore::SlotStatus">);
// XP2 declaration 0x2cd8010
GameCore::FixedPoint toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"FixedPointT<8> ">);
// XP2 declaration 0x2cd8210
GameCore::BoostSource toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::BoostSource">);
// XP2 declaration 0x2cd82f0
GameCore::PolicyTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x2cd8370
void pushValue(xp2::Type<"lua_State"> * L, GameCore::PolicyTypes t, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x2cd9390
GameCore::WarTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::WarTypes">);
// XP2 declaration 0x2cd94f0
GameCore::AllianceTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::AllianceTypes">);
// XP2 declaration 0x2cd9640
GameCore::DiplomaticVisibilityTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes">);
// XP2 declaration 0x2ce45a0
GameCore::UnitPromotionTypes toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::UnitPromotionTypes">);
// XP2 declaration 0x2ce6360
void pushValue(xp2::Type<"lua_State"> * L, GameCore::YieldTypes t, xp2::Specialization<"GameCore::YieldTypes">);
// XP2 declaration 0x2ce6520
void pushValue(xp2::Type<"lua_State"> * L, GameCore::RelicSource t, xp2::Specialization<"GameCore::RelicSource">);
// XP2 declaration 0x2ce6590
GameCore::RelicSource toValue(xp2::Type<"lua_State"> * L, int idx, xp2::Specialization<"GameCore::RelicSource">);
} // namespace xp2::GameCore::Lua::Args
