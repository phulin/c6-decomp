#include "GameCore/Configuration/Player/SlotOrder.hpp"

namespace Simulation::Initialization {

bool SlotOrder::operator()(std::uint32_t a, std::uint32_t b) const {
    if ((a & 0xffff) != (b & 0xffff)) return (a & 0xffff) < (b & 0xffff);
    return a < b;
}

} // namespace Simulation::Initialization
