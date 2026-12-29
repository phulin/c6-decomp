#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CivilizationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f960
OStream& operator<<(OStream& stream, const GameCore::CivilizationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCivilizationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f990
IStream& operator>>(IStream& stream, GameCore::CivilizationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CivilizationTypes>(HashToIndex(hash, GameCore::Definitions::GetCivilizationDefinitions()));
    return stream;
}

} // namespace Serialization
