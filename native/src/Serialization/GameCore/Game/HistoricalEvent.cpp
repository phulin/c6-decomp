#include "GameCore/Game/HistoricalEvent.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int HistoricalEvent_CurrentVersion = 4;

// Linux XP2 RVA 0x2a0db90
OStream& operator<<(OStream& stream, const GameCore::Game::HistoricalEvent& value) {
    stream << HistoricalEvent_CurrentVersion;
    stream << value.m_eRandomEvent;
    stream << value.m_eRiver;
    stream << value.m_eVolcano;
    stream << value.m_eNaturalWonderVolcano;
    stream << value.m_iStartPlot;
    stream << value.m_iCurrentPlot;
    stream << value.m_eCurrentDirection;
    stream << value.m_iStartTurn;
    stream << value.m_iEndTurn;
    stream << value.m_iTilesDamaged;
    stream << value.m_iPopLost;
    stream << value.m_iUnitsLost;
    stream << value.m_iFertilityAdded;
    stream << value.m_szName;
    stream << value.m_bSpread;
    return stream;
}

} // namespace Serialization
