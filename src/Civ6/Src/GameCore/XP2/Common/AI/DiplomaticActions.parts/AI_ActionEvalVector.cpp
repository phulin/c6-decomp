#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/ActionEvalVector.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20841f0
OStream& operator<<(OStream& stream, const GameCore::AI::ActionEvalVector& value) {
    const int version = 2;
    stream << version;
    stream << value.m_actions;
    stream << value.m_isUpdated;
    return stream;
}

// Linux XP2 RVA 0x2084240
IStream& operator>>(IStream& stream, GameCore::AI::ActionEvalVector& value) {
    int version;
    stream >> version;
    stream >> value.m_actions;
    ReadVersioned(stream, value.m_isUpdated, version, 2, false);
    return stream;
}

} // namespace Serialization
