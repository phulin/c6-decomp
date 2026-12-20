#pragma once

#include "GameCore/PlotCoord.hpp"

namespace GameCore { enum class DirectionTypes : int; }

namespace GameCore::Unit {

struct Instance;

class Placement {
public:
    enum PLACEMENT_RESULT { INVALID_LOCATION = 0, VALID_LOCATION = 1, VALID_ALTERNATE_LOCATION = 2 };
    enum PLACEMENT_OPTIONS {
        PLACEMENT_NO_OPTIONS = 0, PLACEMENT_VALIDATE_LOCATION = 1, PLACEMENT_ADJACENT_IS_MOVE = 2,
        PLACEMENT_MOVEMENT_IS_JUMP = 4, PLACEMENT_MOVEMENT_IS_CHILD = 8
    };

    static PLACEMENT_RESULT Set(Instance*, const PlotCoord&, unsigned int options, unsigned int validation);

    struct Parameters {
        GameCore::PlotCoord m_kWhere;
        GameCore::DirectionTypes m_eFacingDirection;
    };
};

} // namespace GameCore::Unit
