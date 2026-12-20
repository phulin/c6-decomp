#include "GameCore/Rules/Economic/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e30
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2be2e40
void Instance::Write(Serialization::OStream&) {}

} // namespace GameCore::Rules::Economic
