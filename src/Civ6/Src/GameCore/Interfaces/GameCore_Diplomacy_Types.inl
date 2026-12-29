#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
namespace GameCore::Diplomacy::AI {
inline AiStateInformation::AiStateInformation()
    : iStatementReasonHash(AiReasonTypes::Type::NO_REASON), iModifierHash(~0u),
      eModifierTarget(PlayerTypes::NO_PLAYER) {}
}
