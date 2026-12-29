#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/WMDTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f650
OStream& operator<<(OStream& stream, const GameCore::WMDTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f680
IStream& operator>>(IStream& stream, GameCore::WMDTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::WMDTypes>(HashToIndex(hash, GameCore::Definitions::GetWMDDefinitions()));
    return stream;
}

} // namespace Serialization
