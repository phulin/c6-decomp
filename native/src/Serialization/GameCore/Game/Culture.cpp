#include "GameCore/Game/Culture.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2977030
OStream& operator<<(OStream& stream, const GameCore::Game::Culture& value) {
    stream << CurrentVersion;
    stream << value.m_vCivicNodes;
    stream << value.m_vActiveCivics;
    stream << value.m_kGreatWorks;
    return stream;
}

} // namespace Serialization
