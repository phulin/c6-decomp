#include "GameCore/Game/Climate/Storm.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 28;

// Linux XP2 RVA 0x2966b00
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Storm& value) {
    stream << CurrentVersion;
    stream << value.m_eStormType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bActive;
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_iCurrentPlot;
    stream << value.m_eCurrentDirection;
    stream << value.m_aTurnEndPlots;
    stream << value.m_aPlotsAffected;
    stream << value.m_szName;
    return stream;
}

} // namespace Serialization
