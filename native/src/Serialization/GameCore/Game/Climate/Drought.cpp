#include "GameCore/Game/Climate/Drought.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 28;

// Linux XP2 RVA 0x2966ce0
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Drought& value) {
    stream << CurrentVersion;
    stream << value.m_eDroughtType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bActive;
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_iEndTurn;
    stream << value.m_iCurrentPlot;
    stream << value.m_aTurnEndPlots;
    stream << value.m_szName;
    return stream;
}

} // namespace Serialization
