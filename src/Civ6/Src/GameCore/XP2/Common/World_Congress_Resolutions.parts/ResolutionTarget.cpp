#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Congress/ResolutionTarget.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c564f0
IStream& operator>>(IStream& stream, GameCore::Congress::ResolutionTarget& value) {
    int version;
    stream >> version;
    return value.Read(stream);
}

} // namespace Serialization
