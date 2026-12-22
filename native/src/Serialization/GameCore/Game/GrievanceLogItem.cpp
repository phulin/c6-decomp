#include "GameCore/Game/GrievanceLogItem.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x29806c0
OStream& operator<<(OStream& stream, const GameCore::Game::GrievanceLogItem& value) {
    stream << CurrentVersion;
    stream << value.m_eTarget;
    stream << value.m_eInitiator;
    stream << value.m_iAmount;
    stream << value.m_iGameTurn;
    stream << value.m_szDescriptionKey;
    stream << value.m_szDescArgKey;
    return stream;
}

} // namespace Serialization
