#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/FeatureTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f120
OStream& operator<<(OStream& stream, const GameCore::FeatureTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetFeatureDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f150
IStream& operator>>(IStream& stream, GameCore::FeatureTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::FeatureTypes>(HashToIndex(hash, GameCore::Definitions::GetFeatureDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GovernmentTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f190
OStream& operator<<(OStream& stream, const GameCore::GovernmentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGovernmentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f1c0
IStream& operator>>(IStream& stream, GameCore::GovernmentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GovernmentTypes>(HashToIndex(hash, GameCore::Definitions::GetGovernmentDefinitions()));
    return stream;
}

} // namespace Serialization
