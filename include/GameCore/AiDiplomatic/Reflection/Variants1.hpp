#pragma once

#include "xp2/types.hpp"

namespace GameCore::AiDiplomatic::Reflection {

struct Variants1 {
    int m_iDiplomaticStateIndex[64];  // 0x0
    int m_iDiplomaticScore[64];  // 0x100
    GameCore::AI::DiplomaticThreat m_iKnownThreat[64];  // 0x200
    GameCore::AI::DiplomaticTrust m_iKnownTrust[64];  // 0x300
};

static_assert(sizeof(Variants1) == 1024);

} // namespace GameCore::AiDiplomatic::Reflection
