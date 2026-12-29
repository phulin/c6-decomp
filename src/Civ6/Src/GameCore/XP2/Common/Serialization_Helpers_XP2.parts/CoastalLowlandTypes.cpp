#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
