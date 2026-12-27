#include "GameCore/AllianceTypes.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/AllianceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6bd0
OStream& operator<<(OStream& stream, const GameCore::AllianceTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetAllianceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6c00
IStream& operator>>(IStream& stream, GameCore::AllianceTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AllianceTypes>(HashToIndex(hash, GameCore::Definitions::GetAllianceDefinitions()));
    return stream;
}

} // namespace Serialization
