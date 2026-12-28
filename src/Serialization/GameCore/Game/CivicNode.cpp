#include "GameCore/Game/CivicNode.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/CivicNode.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_CivicNode = 6;

// Linux XP2 RVA 0x2976e00
OStream& operator<<(OStream& stream, const GameCore::Game::CivicNode& value) {
    stream << CurrentVersion_Game_CivicNode;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2976e60
IStream& operator>>(IStream& stream, GameCore::Game::CivicNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_bActive;
    ReadVersioned(stream, value.m_xCost, version, 6, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

} // namespace Serialization
