#include "GameCore/Game/Climate/OneOff.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/OneOff.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_OneOff = 28;

// Linux XP2 RVA 0x2966e00
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::OneOff& value) {
    stream << CurrentVersion_Game_Climate_OneOff;
    stream << value.m_eEventType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_szName;
    stream << value.m_vPlots;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2966d70
IStream& operator>>(IStream& stream, GameCore::Game::Climate::OneOff& value) {
    int version;
    stream >> version;
    stream >> value.m_eEventType;
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    stream >> value.m_szName;
    stream >> value.m_vPlots;
    return stream;
}

} // namespace Serialization
