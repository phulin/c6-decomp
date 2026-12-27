#pragma once
#include "GameCore/AI/UnitProduction.hpp"
namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::begin() const {
    return m_offenseUnits.begin();
}
}
namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::end() const {
    return m_offenseUnits.end();
}
}
