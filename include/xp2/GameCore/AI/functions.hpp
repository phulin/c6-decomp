#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// XP2 declaration 0x1fc84a0
void InitializeIndices();
// XP2 declaration 0x1fc9480
bool IsActive();
// XP2 declaration 0x2037b10
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::DistrictTypes preferredChoice, xp2::Specialization<"GameCore::DistrictTypes">);
// XP2 declaration 0x2037c20
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::FeatureTypes preferredChoice, xp2::Specialization<"GameCore::FeatureTypes">);
// XP2 declaration 0x2037d30
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernmentTypes preferredChoice, xp2::Specialization<"GameCore::GovernmentTypes">);
// XP2 declaration 0x2037e40
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatPersonClassTypes preferredChoice, xp2::Specialization<"GameCore::GreatPersonClassTypes">);
// XP2 declaration 0x2037f50
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatWorkObjectTypes preferredChoice, xp2::Specialization<"GameCore::GreatWorkObjectTypes">);
// XP2 declaration 0x2038060
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::MinorCivBonusTypes preferredChoice, xp2::Specialization<"GameCore::MinorCivBonusTypes">);
// XP2 declaration 0x2038170
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PlayerTypes preferredChoice, xp2::Specialization<"GameCore::PlayerTypes">);
// XP2 declaration 0x2038280
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PolicyTypes preferredChoice, xp2::Specialization<"GameCore::PolicyTypes">);
// XP2 declaration 0x2038390
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ProjectTypes preferredChoice, xp2::Specialization<"GameCore::ProjectTypes">);
// XP2 declaration 0x20384a0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ReligionTypes preferredChoice, xp2::Specialization<"GameCore::ReligionTypes">);
// XP2 declaration 0x20385b0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ResourceTypes preferredChoice, xp2::Specialization<"GameCore::ResourceTypes">);
// XP2 declaration 0x20386c0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::YieldTypes preferredChoice, xp2::Specialization<"GameCore::YieldTypes">);
// XP2 declaration 0x20387d0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitPromotionClassTypes preferredChoice, xp2::Specialization<"GameCore::UnitPromotionClassTypes">);
// XP2 declaration 0x2038960
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::BuildingTypes preferredChoice, xp2::Specialization<"GameCore::BuildingTypes">);
// XP2 declaration 0x2038a70
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernorTypes preferredChoice, xp2::Specialization<"GameCore::GovernorTypes">);
// XP2 declaration 0x2038b80
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitOperationTypes preferredChoice, xp2::Specialization<"GameCore::UnitOperationTypes">);
// XP2 declaration 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg);
// XP2 declaration 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
} // namespace xp2::GameCore::AI
