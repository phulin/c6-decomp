#pragma once
#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"
namespace GameCore::Diplomacy::AI {
inline AiStateInformation::AiStateInformation()
    : iStatementReasonHash(AiReasonTypes::Type::NO_REASON), iModifierHash(~0u),
      eModifierTarget(PlayerTypes::NO_PLAYER) {}
}
