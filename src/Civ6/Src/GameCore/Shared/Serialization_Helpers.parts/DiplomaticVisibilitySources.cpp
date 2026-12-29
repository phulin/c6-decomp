#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DiplomaticVisibilitySources.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f8f0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticVisibilitySources& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f920
IStream& operator>>(IStream& stream, GameCore::DiplomaticVisibilitySources& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DiplomaticVisibilitySources>(HashToIndex(hash, GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions()));
    return stream;
}

} // namespace Serialization
