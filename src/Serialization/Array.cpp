#include "Serialization/Array.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2c9afe0
std::ostream& Write(std::ostream& out, const FixedPointT<8>& value) {
    return Simulation::MessageStream::Write(out, value.GetRaw());
}

// Linux XP2 RVA 0x2c9b010
std::istream& Read(std::istream& in, FixedPointT<8>& value) {
    std::int32_t raw;
    Simulation::MessageStream::Read(in, raw);
    value.SetRaw(raw);
    return in;
}

} // namespace Serialization
