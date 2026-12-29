#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/ResourceConsumed.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_ResourceConsumed = 28;

// Linux XP2 RVA 0x2966f40
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::ResourceConsumed& value) {
    stream << CurrentVersion_Game_Climate_ResourceConsumed;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_eResource;
    stream << value.m_xAmount;
    stream << value.m_xLastTurnAmount;
    stream << value.m_xRawAmount;
    stream << value.m_xRawLastTurnAmount;
    return stream;
}

// Linux XP2 RVA 0x2966fb0
IStream& operator>>(IStream& stream, GameCore::Game::Climate::ResourceConsumed& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
    if (version >= 16) stream >> value.m_eResource;
    else EnumFromStream(stream, value.m_eResource);
    if (version >= 23) {
        stream >> value.m_xAmount;
    } else {
        int amount;
        stream >> amount;
        value.m_xAmount = amount;
    }
    if (version >= 23) {
        stream >> value.m_xLastTurnAmount;
    } else if (version < 19) {
        value.m_xLastTurnAmount = 0;
    } else {
        int lastAmount;
        stream >> lastAmount;
        value.m_xLastTurnAmount = lastAmount;
    }
    if (version >= 28) {
        stream >> value.m_xRawAmount;
        stream >> value.m_xRawLastTurnAmount;
    } else {
        value.m_xRawAmount = value.m_xAmount;
        value.m_xRawLastTurnAmount = value.m_xLastTurnAmount;
    }
    return stream;
}

} // namespace Serialization
