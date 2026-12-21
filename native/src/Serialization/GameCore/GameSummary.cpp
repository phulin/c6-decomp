#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_OldRepository;
    stream << value.m_Repository;
    return stream;
}

} // namespace Serialization
