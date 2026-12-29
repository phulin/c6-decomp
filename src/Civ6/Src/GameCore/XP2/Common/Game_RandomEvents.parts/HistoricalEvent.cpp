#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/HistoricalEvent.cpp.h"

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

// Linux XP2 RVA 0x2a0dc70
IStream& operator>>(IStream& stream, GameCore::Game::HistoricalEvent& value) {
    int version;
    stream >> version;
    stream >> value.m_eRandomEvent;
    stream >> value.m_eRiver;
    stream >> value.m_eVolcano;
    stream >> value.m_eNaturalWonderVolcano;
    stream >> value.m_iStartPlot;
    stream >> value.m_iCurrentPlot;
    ReadVersioned(stream, value.m_eCurrentDirection, version, 3, GameCore::DirectionTypes::NO_DIRECTION);
    stream >> value.m_iStartTurn;
    stream >> value.m_iEndTurn;
    stream >> value.m_iTilesDamaged;
    stream >> value.m_iPopLost;
    stream >> value.m_iUnitsLost;
    stream >> value.m_iFertilityAdded;
    ReadVersioned(stream, value.m_szName, version, 2, "");
    ReadVersioned(stream, value.m_bSpread, version, 4, false);
    return stream;
}

} // namespace Serialization
