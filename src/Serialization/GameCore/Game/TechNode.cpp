#include "GameCore/Game/TechNode.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/TechNode.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_TechNode = 3;

// Linux XP2 RVA 0x2a2c0c0
OStream& operator<<(OStream& stream, const GameCore::Game::TechNode& value) {
    stream << CurrentVersion_Game_TechNode;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2a2c120
IStream& operator>>(IStream& stream, GameCore::Game::TechNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    ReadVersioned(stream, value.m_bActive, version, 2, true);
    ReadVersioned(stream, value.m_xCost, version, 3, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

} // namespace Serialization
