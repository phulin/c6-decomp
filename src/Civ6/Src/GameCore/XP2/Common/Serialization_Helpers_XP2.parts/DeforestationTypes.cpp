#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DeforestationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf76f0
OStream& operator<<(OStream& stream, const GameCore::DeforestationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDeforestationLevelDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7720
IStream& operator>>(IStream& stream, GameCore::DeforestationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DeforestationTypes>(HashToIndex(hash, GameCore::Definitions::GetDeforestationLevelDefinitions()));
    return stream;
}

} // namespace Serialization
