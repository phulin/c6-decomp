#include "GameCore/Game/Archaeology.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Archaeology.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Archaeology = 2;

// Linux XP2 RVA 0x295eae0
OStream& operator<<(OStream& stream, const GameCore::Game::Archaeology& value) {
    stream << CurrentVersion_Game_Archaeology;
    stream << value.m_vkArchaeologyList;
    stream << value.m_bLandSitesGenerated;
    stream << value.m_bSeaSitesGenerated;
    return stream;
}

// Linux XP2 RVA 0x295eb40
IStream& operator>>(IStream& stream, GameCore::Game::Archaeology& value) {
    int version;
    stream >> version;
    stream >> value.m_vkArchaeologyList;
    ReadVersioned(stream, value.m_bLandSitesGenerated, version, 2, false);
    ReadVersioned(stream, value.m_bSeaSitesGenerated, version, 2, false);
    return stream;
}

} // namespace Serialization
