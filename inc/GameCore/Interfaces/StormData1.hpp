#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"

namespace GameCore::Interfaces {

struct StormData1 {
    GameCore::RandomEventTypes m_eStormType;
    GameCore::DirectionTypes m_eCurrentDirection;
};

} // namespace GameCore::Interfaces
