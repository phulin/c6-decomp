#include "FAutoVariableCopy.inl"
#include "GameCore/AI/InfluenceMap.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/InfluenceMap.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2140e00
OStream& operator<<(OStream& stream, const GameCore::AI::InfluenceMap& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_influence;
    stream << value.m_religiousInfluence;
    return stream;
}

// Linux XP2 RVA 0x2140e50
IStream& operator>>(IStream& stream, GameCore::AI::InfluenceMap& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_influence;
    ReadVersioned(stream, value.m_religiousInfluence, version, 2, value.m_religiousInfluence);
    return stream;
}

} // namespace Serialization
