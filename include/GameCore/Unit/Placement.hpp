#pragma once

#include "GameCore/PlotCoord.hpp"

namespace GameCore { enum class DirectionTypes : int; }

namespace GameCore::Unit {

class Placement {
public:
    struct Parameters {
        GameCore::PlotCoord m_kWhere;
        GameCore::DirectionTypes m_eFacingDirection;
    };
};

} // namespace GameCore::Unit
