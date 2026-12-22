#include "GameCore/Game/TechNode.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2a2c0c0
OStream& operator<<(OStream& stream, const GameCore::Game::TechNode& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

} // namespace Serialization
