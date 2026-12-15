#include "Serialization/ArrayStream.hpp"

namespace Simulation::MessageStream {

// Linux XP2 RVA 0x2d50830
bool WriteArray(std::ostream& out, std::span<const std::uint32_t> src) {
    return Detail::write_array(out, src);
}

// Linux XP2 RVA 0x2d503e0
std::uint32_t ReadArray(std::istream& in, std::span<std::uint32_t> dest) {
    return Detail::read_array(in, dest);
}

// Linux XP2 RVA 0x2d50880
bool WriteArray(std::ostream& out, std::span<const std::int32_t> src) {
    return Detail::write_array(out, src);
}

// Linux XP2 RVA 0x2d504c0
std::uint32_t ReadArray(std::istream& in, std::span<std::int32_t> dest) {
    return Detail::read_array(in, dest);
}

// Linux XP2 RVA 0x2d508d0
bool WriteArray(std::ostream& out, std::span<const std::uint16_t> src) {
    return Detail::write_array(out, src);
}

// Linux XP2 RVA 0x2d505a0
std::uint32_t ReadArray(std::istream& in, std::span<std::uint16_t> dest) {
    return Detail::read_array(in, dest);
}

// Linux XP2 RVA 0x2d50920
bool WriteArray(std::ostream& out, std::span<const std::int16_t> src) {
    return Detail::write_array(out, src);
}

// Linux XP2 RVA 0x2d50680
std::uint32_t ReadArray(std::istream& in, std::span<std::int16_t> dest) {
    return Detail::read_array(in, dest);
}

// Linux XP2 RVA 0x2d50970
bool WriteArray(std::ostream& out, std::span<const bool> src) {
    return Detail::write_array(out, src);
}

// Linux XP2 RVA 0x2d50760
std::uint32_t ReadArray(std::istream& in, std::span<bool> dest) {
    return Detail::read_array(in, dest);
}

} // namespace Simulation::MessageStream
