#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Governor::Reflection {

struct Constants1 {
    unsigned int m_id;
    GovernorTypes m_eTypeIndex;
    PlayerTypes m_eOriginalOwner;
};

static_assert(sizeof(Constants1) == 12);

} // namespace GameCore::Governor::Reflection
