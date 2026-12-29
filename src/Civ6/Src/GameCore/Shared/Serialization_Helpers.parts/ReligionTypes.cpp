#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/ReligionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f730
OStream& operator<<(OStream& stream, const GameCore::ReligionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetReligionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f760
IStream& operator>>(IStream& stream, GameCore::ReligionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ReligionTypes>(HashToIndex(hash, GameCore::Definitions::GetReligionDefinitions()));
    return stream;
}

} // namespace Serialization
