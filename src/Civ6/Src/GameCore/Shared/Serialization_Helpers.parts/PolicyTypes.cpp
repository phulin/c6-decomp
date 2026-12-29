#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/PolicyTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f200
OStream& operator<<(OStream& stream, const GameCore::PolicyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetPolicyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f230
IStream& operator>>(IStream& stream, GameCore::PolicyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::PolicyTypes>(HashToIndex(hash, GameCore::Definitions::GetPolicyDefinitions()));
    return stream;
}

} // namespace Serialization
