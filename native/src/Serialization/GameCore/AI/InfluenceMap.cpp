#include "GameCore/AI/InfluenceMap.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2140e00
OStream& operator<<(OStream& stream, const GameCore::AI::InfluenceMap& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_influence;
    stream << value.m_religiousInfluence;
    return stream;
}

} // namespace Serialization
