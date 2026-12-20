#include "GameCore/Rules/Yields/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a60
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2bf5a70
void Instance::Write(Serialization::OStream&) {}

} // namespace GameCore::Rules::Yields
