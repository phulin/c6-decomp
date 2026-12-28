#include "String/BasicT.inl"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/GrievanceLogItem.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_GrievanceLogItem = 16;

// Linux XP2 RVA 0x29806c0
OStream& operator<<(OStream& stream, const GameCore::Game::GrievanceLogItem& value) {
    stream << CurrentVersion_Game_GrievanceLogItem;
    stream << value.m_eTarget;
    stream << value.m_eInitiator;
    stream << value.m_iAmount;
    stream << value.m_iGameTurn;
    stream << value.m_szDescriptionKey;
    stream << value.m_szDescArgKey;
    return stream;
}

// Linux XP2 RVA 0x2980730
IStream& operator>>(IStream& stream, GameCore::Game::GrievanceLogItem& value) {
    int version;
    stream >> version;
    stream >> value.m_eTarget;
    stream >> value.m_eInitiator;
    stream >> value.m_iAmount;
    stream >> value.m_iGameTurn;
    stream >> value.m_szDescriptionKey;
    ReadVersioned(stream, value.m_szDescArgKey, version, 16, "");
    return stream;
}

} // namespace Serialization
