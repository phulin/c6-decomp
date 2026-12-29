#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CivicTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eb70
OStream& operator<<(OStream& stream, const GameCore::CivicTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCivicDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eba0
IStream& operator>>(IStream& stream, GameCore::CivicTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CivicTypes>(HashToIndex(hash, GameCore::Definitions::GetCivicDefinitions()));
    return stream;
}

} // namespace Serialization
