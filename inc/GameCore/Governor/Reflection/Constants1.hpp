#pragma once

#include "Libraries.hpp"

#include "GameCore/GovernorTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Governor::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::GovernorTypes m_eTypeIndex;
    GameCore::PlayerTypes m_eOriginalOwner;
};

} // namespace GameCore::Governor::Reflection
