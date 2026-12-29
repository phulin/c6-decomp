#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/Storm.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_Storm = 28;

// Linux XP2 RVA 0x2966b00
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Storm& value) {
    stream << CurrentVersion_Game_Climate_Storm;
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

// Linux XP2 RVA 0x2966ba0
IStream& operator>>(IStream& stream, GameCore::Game::Climate::Storm& value) {
    int version;
    stream >> version;
    if (version >= 16) stream >> value.m_eStormType;
    else EnumFromStream(stream, value.m_eStormType);
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_bActive;
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    ReadVersioned(stream, value.m_iCurrentPlot, version, 7, -1);
    ReadVersioned(stream, value.m_eCurrentDirection, version, 14, static_cast<GameCore::DirectionTypes>(-1));
    stream >> value.m_aTurnEndPlots;
    ReadVersioned(stream, value.m_aPlotsAffected, version, 6, value.m_aPlotsAffected);
    ReadVersioned(stream, value.m_szName, version, 10, "");
    return stream;
}

} // namespace Serialization
