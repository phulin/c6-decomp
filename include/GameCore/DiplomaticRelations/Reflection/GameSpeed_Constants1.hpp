#pragma once

#include "XP2/Types.hpp"

namespace GameCore::DiplomaticRelations::Reflection {

struct GameSpeed_Constants1 {
    int m_iMin_War_or_Peace;  // 0x0
    int m_iDenounce;  // 0x4
};

static_assert(sizeof(GameSpeed_Constants1) == 8);

} // namespace GameCore::DiplomaticRelations::Reflection
