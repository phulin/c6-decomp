#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GameSummary.cpp.h"

namespace Serialization {

static const int CurrentVersion_GameSummary = 4;

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Instance& value) {
    stream << CurrentVersion_GameSummary;
    stream << value.m_OldRepository;
    stream << value.m_Repository;
    return stream;
}

// Linux XP2 RVA 0x2a1f660
IStream& operator>>(IStream& stream, GameCore::GameSummary::Instance& value) {
    unsigned version;
    stream >> version;
    stream >> value.m_OldRepository;
    if (version >= 4) stream >> value.m_Repository;
    value.InternalUpdateDataSetReferences(false);
    return stream;
}

} // namespace Serialization
