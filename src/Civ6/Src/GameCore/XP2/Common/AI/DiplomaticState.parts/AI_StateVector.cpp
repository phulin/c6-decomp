#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/StateVector.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2094810
OStream& operator<<(OStream& stream, const GameCore::AI::StateVector& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_states;
    stream << value.m_isUpdated;
    return stream;
}

// Linux XP2 RVA 0x2094860
IStream& operator>>(IStream& stream, GameCore::AI::StateVector& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_states;
    ReadVersioned(stream, value.m_isUpdated, version, 2, false);
    return stream;
}

} // namespace Serialization
