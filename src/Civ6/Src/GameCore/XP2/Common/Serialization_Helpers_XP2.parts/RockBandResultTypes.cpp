#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/RockBandResultTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7680
OStream& operator<<(OStream& stream, const GameCore::RockBandResultTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions());
    return stream;
}

// Linux XP2 RVA 0x2bf76b0
IStream& operator>>(IStream& stream, GameCore::RockBandResultTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RockBandResultTypes>(HashToIndex(hash, GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions()));
    return stream;
}

} // namespace Serialization
