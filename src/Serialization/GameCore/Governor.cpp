#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Governor.cpp.h"

namespace Serialization {

static const int CurrentGrievenceScoreModifierListVersion = 1;

// Linux XP2 RVA 0x2a36ab0
OStream& operator<<(OStream& stream, const GameCore::Governor::GrievenceScoreModifier& value) {
    stream << CurrentGrievenceScoreModifierListVersion;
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
