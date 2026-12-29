#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
