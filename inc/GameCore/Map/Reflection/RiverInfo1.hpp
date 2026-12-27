#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Reflection {

struct RiverInfo1 {
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_eRiverWFlowDirection;
    char m_eRiverNWFlowDirection;
    char m_eRiverNEFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    bool m_bWOfRiver;
    bool m_bNWOfRiver;
    bool m_bNEOfRiver;
    bool m_bEOfRiver;
    bool m_bSEOfRiver;
    bool m_bSWOfRiver;
};

} // namespace GameCore::Map::Reflection
