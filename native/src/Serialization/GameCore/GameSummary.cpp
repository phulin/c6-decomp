#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Instance& value) {
    const int version = 4;
    stream << version;
    stream << value.m_OldRepository;
    stream << value.m_Repository;
    return stream;
}

} // namespace Serialization
