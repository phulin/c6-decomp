#pragma once

#include "Libraries.hpp"

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::District::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::PlotCoord m_kLocation;
    GameCore::DistrictTypes m_eDistrictType;
    bool m_bIsCityCenter;
    bool operator==(const GameCore::District::Reflection::Constants1 &) const;
};

} // namespace GameCore::District::Reflection
