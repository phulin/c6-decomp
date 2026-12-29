#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/Drought.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_Drought = 28;

// Linux XP2 RVA 0x2966ce0
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Drought& value) {
    stream << CurrentVersion_Game_Climate_Drought;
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

// Linux XP2 RVA 0x2966e70
IStream& operator>>(IStream& stream, GameCore::Game::Climate::Drought& value) {
    int version;
    stream >> version;
    if (version >= 16) stream >> value.m_eDroughtType;
    else EnumFromStream(stream, value.m_eDroughtType);
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_bActive;
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    stream >> value.m_iEndTurn;
    stream >> value.m_iCurrentPlot;
    stream >> value.m_aTurnEndPlots;
    stream >> value.m_szName;
    return stream;
}

} // namespace Serialization
