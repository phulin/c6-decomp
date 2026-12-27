#pragma once

#include "Libraries.hpp"

#include "GameCore/Diplomacy/AI/AiReasonTypes/Type.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Diplomacy::AI {

struct AiStateInformation {
    GameCore::Diplomacy::AI::AiReasonTypes::Type iStatementReasonHash;
    uint iModifierHash;
    GameCore::PlayerTypes eModifierTarget;
    // XP2 declaration 0x208ea80
    AiStateInformation();
};

} // namespace GameCore::Diplomacy::AI
