#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/BuildingTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ed30
OStream& operator<<(OStream& stream, const GameCore::BuildingTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetBuildingDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ed60
IStream& operator>>(IStream& stream, GameCore::BuildingTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::BuildingTypes>(HashToIndex(hash, GameCore::Definitions::GetBuildingDefinitions()));
    return stream;
}

} // namespace Serialization
