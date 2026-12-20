#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a36ab0
OStream& operator<<(OStream& stream, const GameCore::Governor::GrievenceScoreModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_iScore;
    stream << value.m_iTurns;
    return stream;
}

// Linux XP2 RVA 0x2a36af0
IStream& operator>>(IStream& stream, GameCore::Governor::GrievenceScoreModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_iScore;
    stream >> value.m_iTurns;
    return stream;
}

} // namespace Serialization
