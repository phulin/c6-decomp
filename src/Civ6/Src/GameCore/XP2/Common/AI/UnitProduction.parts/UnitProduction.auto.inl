#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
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
