#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitOperationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f880
OStream& operator<<(OStream& stream, const GameCore::UnitOperationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitOperationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f8b0
IStream& operator>>(IStream& stream, GameCore::UnitOperationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitOperationTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitOperationDefinitions()));
    return stream;
}

} // namespace Serialization
