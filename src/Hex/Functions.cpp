#include "Hex/Functions.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

namespace Hex {

// Linux XP2 RVA 0x2166be0
HEXVec_i RoundToInt(const HEXVec& pIn) {
    const Simulation::Regions::Cube input{pIn.x, pIn.y, pIn.z};
    Simulation::Regions::Cube rounded;
    Simulation::Regions::RoundArray({&rounded, 1}, {&input, 1});
    return {int(rounded[0]), int(rounded[1])};
}

} // namespace Hex
