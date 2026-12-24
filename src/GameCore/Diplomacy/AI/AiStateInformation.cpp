#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"

namespace GameCore::Diplomacy::AI {

// Linux XP2 RVA 0x208ea80
AiStateInformation::AiStateInformation()
    : iStatementReasonHash(AiReasonTypes::Type::NO_REASON), iModifierHash(~0u),
      eModifierTarget(PlayerTypes::NO_PLAYER) {}

} // namespace GameCore::Diplomacy::AI
