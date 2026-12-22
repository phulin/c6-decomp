#include "GameCore/Game/Archaeology.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x295eae0
OStream& operator<<(OStream& stream, const GameCore::Game::Archaeology& value) {
    stream << CurrentVersion;
    stream << value.m_vkArchaeologyList;
    stream << value.m_bLandSitesGenerated;
    stream << value.m_bSeaSitesGenerated;
    return stream;
}

} // namespace Serialization
