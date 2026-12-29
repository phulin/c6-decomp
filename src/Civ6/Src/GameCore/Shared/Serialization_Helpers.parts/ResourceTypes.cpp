#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/ResourceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ee80
OStream& operator<<(OStream& stream, const GameCore::ResourceTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eeb0
IStream& operator>>(IStream& stream, GameCore::ResourceTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ResourceTypes>(HashToIndex(hash, GameCore::Definitions::GetResourceDefinitions()));
    return stream;
}

} // namespace Serialization
