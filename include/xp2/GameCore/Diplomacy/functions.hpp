#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy {

// XP2 declaration 0x2914120
bool FindLeaderTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, const char * pszLeaderKey, GameCore::Diplomacy::MoodTypes::Type eMood);
// XP2 declaration 0x2914440
bool FindLeaderReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, const char * pszLeaderKey, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
} // namespace xp2::GameCore::Diplomacy
