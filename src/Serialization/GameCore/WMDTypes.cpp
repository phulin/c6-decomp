#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/WMDTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/WMDTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f650
OStream& operator<<(OStream& stream, const GameCore::WMDTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f680
IStream& operator>>(IStream& stream, GameCore::WMDTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::WMDTypes>(HashToIndex(hash, GameCore::Definitions::GetWMDDefinitions()));
    return stream;
}

} // namespace Serialization
