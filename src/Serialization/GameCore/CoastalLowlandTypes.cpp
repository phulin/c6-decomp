#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/CoastalLowlandTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7300
OStream& operator<<(OStream& stream, const GameCore::CoastalLowlandTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCoastalLowlandDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7330
IStream& operator>>(IStream& stream, GameCore::CoastalLowlandTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CoastalLowlandTypes>(HashToIndex(hash, GameCore::Definitions::GetCoastalLowlandDefinitions()));
    return stream;
}

} // namespace Serialization
