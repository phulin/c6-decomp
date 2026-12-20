#include "GameCore/Rules/Units/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf4010
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2bf4020
void Instance::Write(Serialization::OStream&) {}

} // namespace GameCore::Rules::Units
