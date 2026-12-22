#include "GameCore/Game/CivicNode.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2976e00
OStream& operator<<(OStream& stream, const GameCore::Game::CivicNode& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

} // namespace Serialization
