#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/District/AdjacencyBonusMirror.cpp.h"

namespace Serialization {

static const int CurrentVersion_District_AdjacencyBonusMirror = 15;

// Linux XP2 RVA 0x291cc10
OStream& operator<<(OStream& stream, const GameCore::District::AdjacencyBonusMirror& value) {
    stream << CurrentVersion_District_AdjacencyBonusMirror;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToMirror), GameCore::Definitions::GetYieldDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToGrant), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iMirrorCount;
    return stream;
}

// Linux XP2 RVA 0x291cc70
IStream& operator>>(IStream& stream, GameCore::District::AdjacencyBonusMirror& value) {
    int version;
    stream >> version;
    value.m_eYieldToMirror = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    value.m_eYieldToGrant = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iMirrorCount;
    return stream;
}

} // namespace Serialization
