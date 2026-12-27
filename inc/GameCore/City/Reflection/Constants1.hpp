#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::City::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::PlotCoord m_kLocation;
    GameCore::PlayerTypes m_eOriginalOwner;
    bool m_bOriginalCapital;
    bool operator==(const GameCore::City::Reflection::Constants1 &) const;
};

} // namespace GameCore::City::Reflection
