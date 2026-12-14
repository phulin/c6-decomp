#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::District::Reflection {

class Constants1 {
public:
    Constants1();
    Constants1(GameCore::District::Reflection::Constants1 &&);
    Constants1(const GameCore::District::Reflection::Constants1 &);

    Constants1& operator=(const Constants1&) = default;

    unsigned int m_id;  // 0x0
    Simulation::PlotCoord m_kLocation;  // 0x4
    GameCore::DistrictTypes m_eDistrictType;  // 0xc
    bool m_bIsCityCenter;  // 0x10
};

} // namespace GameCore::District::Reflection
