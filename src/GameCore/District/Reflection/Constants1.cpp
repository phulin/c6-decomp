#include "GameCore/District/Reflection/Constants1.hpp"

namespace GameCore::District::Reflection {

// Linux XP2 RVA 0x2726770
Constants1::Constants1()
    : m_kLocation(Simulation::PlotCoord::Default()) {}

// Linux XP2 RVA 0x2726b60
Constants1::Constants1(Constants1&&) = default;

// Linux XP2 RVA 0x27274f0
Constants1::Constants1(const Constants1&) = default;

} // namespace GameCore::District::Reflection
