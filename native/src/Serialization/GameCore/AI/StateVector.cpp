#include "GameCore/AI/StateVector.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2094810
OStream& operator<<(OStream& stream, const GameCore::AI::StateVector& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_states;
    stream << value.m_isUpdated;
    return stream;
}

} // namespace Serialization
