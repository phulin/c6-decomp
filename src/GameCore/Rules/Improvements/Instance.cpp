#include "GameCore/Rules/Improvements/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea920
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2bea930
void Instance::Write(Serialization::OStream&) {}

} // namespace GameCore::Rules::Improvements
