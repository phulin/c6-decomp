#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DistrictTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ebe0
OStream& operator<<(OStream& stream, const GameCore::DistrictTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ec10
IStream& operator>>(IStream& stream, GameCore::DistrictTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DistrictTypes>(HashToIndex(hash, GameCore::Definitions::GetDistrictDefinitions()));
    return stream;
}

} // namespace Serialization
