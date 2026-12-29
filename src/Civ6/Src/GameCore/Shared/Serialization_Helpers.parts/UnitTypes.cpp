#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ec50
OStream& operator<<(OStream& stream, const GameCore::UnitTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ec80
IStream& operator>>(IStream& stream, GameCore::UnitTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitDefinitions()));
    return stream;
}

} // namespace Serialization
