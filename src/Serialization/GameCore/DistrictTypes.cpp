#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "Serialization/Array.inl"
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
