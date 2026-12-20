#include "Math/Scalar.hpp"
#include "Hex/Functions.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

namespace Hex {

// Linux XP2 RVA 0x2166be0
HEXVec_i RoundToInt(const HEXVec& pIn) {
    const Simulation::Regions::Cube input{pIn.x, pIn.y, pIn.z};
    Simulation::Regions::Cube rounded;
    Simulation::Regions::RoundArray({&rounded, 1}, {&input, 1});
    return {Math::float_to_int(rounded[0]), Math::float_to_int(rounded[1])};
}

} // namespace Hex

// Linux XP2 RVA 0x21679a0
HEXVec::HEXVec() : x(0), y(0), z(0), w(1) {}

// Linux XP2 RVA 0x2166bb0
HEXVec::HEXVec(float i, float j) : x(i), y(j), z(-i - j), w(1) {}

// Linux XP2 RVA 0x2167980
HEXVec::HEXVec(const HEXVec& other) : x(other.x), y(other.y), z(other.z), w(1) {}
