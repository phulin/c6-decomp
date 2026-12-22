#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2646280
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerCorporation& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    stream << value.m_kLocation;
    stream << value.m_sName;
    return stream;
}

} // namespace Serialization
