#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "uint.hpp"

namespace GameCore::Unit::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::UnitTypes m_eTypeIndex;
    GameCore::PlayerTypes m_eOriginalOwner;
};

} // namespace GameCore::Unit::Reflection
