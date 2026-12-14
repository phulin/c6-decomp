#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

// XP2 declaration 0x1fc84a0
void InitializeIndices();
// XP2 declaration 0x1fc9480
bool IsActive();

template<class Choice> bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, Choice preferredChoice);
// XP2 declaration 0x2037b10
template<> bool TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::DistrictTypes preferredChoice);
// XP2 declaration 0x2037c20
template<> bool TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::FeatureTypes preferredChoice);
// XP2 declaration 0x2037d30
template<> bool TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernmentTypes preferredChoice);
// XP2 declaration 0x2037e40
template<> bool TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatPersonClassTypes preferredChoice);
// XP2 declaration 0x2037f50
template<> bool TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatWorkObjectTypes preferredChoice);
// XP2 declaration 0x2038060
template<> bool TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::MinorCivBonusTypes preferredChoice);
// XP2 declaration 0x2038170
template<> bool TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PlayerTypes preferredChoice);
// XP2 declaration 0x2038280
template<> bool TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PolicyTypes preferredChoice);
// XP2 declaration 0x2038390
template<> bool TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ProjectTypes preferredChoice);
// XP2 declaration 0x20384a0
template<> bool TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ReligionTypes preferredChoice);
// XP2 declaration 0x20385b0
template<> bool TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ResourceTypes preferredChoice);
// XP2 declaration 0x20386c0
template<> bool TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::YieldTypes preferredChoice);
// XP2 declaration 0x20387d0
template<> bool TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitPromotionClassTypes preferredChoice);
// XP2 declaration 0x2038960
template<> bool TryToSubmitChoiceAndOption<GameCore::BuildingTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::BuildingTypes preferredChoice);
// XP2 declaration 0x2038a70
template<> bool TryToSubmitChoiceAndOption<GameCore::GovernorTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernorTypes preferredChoice);
// XP2 declaration 0x2038b80
template<> bool TryToSubmitChoiceAndOption<GameCore::UnitOperationTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitOperationTypes preferredChoice);
// XP2 declaration 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg);
// XP2 declaration 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
} // namespace GameCore::AI
