#include "GameCore/Rules/Districts/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Districts {

// Linux XP2 RVA 0x2be2c80
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2be2c90
void Instance::Write(Serialization::OStream&) {}

} // namespace GameCore::Rules::Districts
