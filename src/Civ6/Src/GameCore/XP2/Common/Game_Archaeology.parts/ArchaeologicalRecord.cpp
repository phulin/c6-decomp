#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/ArchaeologicalRecord.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_ArchaeologicalRecord = 2;

// Linux XP2 RVA 0x295ea00
OStream& operator<<(OStream& stream, const GameCore::Game::ArchaeologicalRecord& value) {
    stream << CurrentVersion_Game_ArchaeologicalRecord;
    EnumToStream(stream, value.m_eType);
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_eActingPlayerEra;
    stream << value.m_eTargetPlayerID;
    stream << value.m_eTargetPlayerEra;
    return stream;
}

// Linux XP2 RVA 0x295ea70
IStream& operator>>(IStream& stream, GameCore::Game::ArchaeologicalRecord& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_eType);
    stream >> value.m_kActionPlot;
    stream >> value.m_eActingPlayerID;
    stream >> value.m_eActingPlayerEra;
    stream >> value.m_eTargetPlayerID;
    stream >> value.m_eTargetPlayerEra;
    return stream;
}

} // namespace Serialization
