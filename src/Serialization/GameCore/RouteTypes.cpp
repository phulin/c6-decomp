#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/RouteTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/RouteTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f5e0
OStream& operator<<(OStream& stream, const GameCore::RouteTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetRouteDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f610
IStream& operator>>(IStream& stream, GameCore::RouteTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RouteTypes>(HashToIndex(hash, GameCore::Definitions::GetRouteDefinitions()));
    return stream;
}

} // namespace Serialization
