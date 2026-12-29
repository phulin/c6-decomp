#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/TechTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eef0
OStream& operator<<(OStream& stream, const GameCore::TechTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTechnologyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ef20
IStream& operator>>(IStream& stream, GameCore::TechTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TechTypes>(HashToIndex(hash, GameCore::Definitions::GetTechnologyDefinitions()));
    return stream;
}

} // namespace Serialization
