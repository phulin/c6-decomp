#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Fractal {

struct VoronoiSeed {
    int m_iHexspaceX;
    int m_iHexspaceY;
    int m_iWeakness;
    int m_eBiasDirection;
    int m_iDirectionalBiasStrength;
};

} // namespace GameCore::Fractal
