#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::City::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2718050
class Constants1 {
public:
    unsigned int m_id;  // 0x0
    Simulation::PlotCoord m_kLocation = Simulation::PlotCoord::Default();  // 0x4
    GameCore::PlayerTypes m_eOriginalOwner;  // 0xc
    bool m_bOriginalCapital;  // 0x10
};

} // namespace GameCore::City::Reflection
