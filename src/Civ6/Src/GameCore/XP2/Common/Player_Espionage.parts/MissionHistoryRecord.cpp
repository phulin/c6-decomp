#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/MissionHistoryRecord.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_MissionHistoryRecord = 17;

// Linux XP2 RVA 0x2af01f0
OStream& operator<<(OStream& stream, const GameCore::Player::MissionHistoryRecord& value) {
    stream << CurrentVersion_Player_MissionHistoryRecord;
    stream << value.m_iNameIndex;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eOperation), GameCore::Definitions::GetUnitOperationDefinitions());
    stream << value.m_uiTargetCityID;
    stream << value.m_eTargetPlayer;
    stream << value.m_iTargetPlotIndex;
    stream << value.m_iCompletionTurn;
    EnumToStream(stream, value.m_eInitialResult);
    EnumToStream(stream, value.m_eEscapeResult);
    stream << value.m_iLevelAfterMission;
    stream << value.m_iLootInfo;
    return stream;
}

// Linux XP2 RVA 0x2af02a0
IStream& operator>>(IStream& stream, GameCore::Player::MissionHistoryRecord& value) {
    int version;
    stream >> version;
    stream >> value.m_iNameIndex;
    value.m_eOperation = static_cast<GameCore::UnitOperationTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitOperationDefinitions(), version, 9, -1));
    stream >> value.m_uiTargetCityID;
    stream >> value.m_eTargetPlayer;
    ReadVersioned(stream, value.m_iTargetPlotIndex, version, 15, -1);
    stream >> value.m_iCompletionTurn;
    EnumFromStream(stream, value.m_eInitialResult);
    EnumFromStream(stream, value.m_eEscapeResult);
    stream >> value.m_iLevelAfterMission;
    ReadVersioned(stream, value.m_iLootInfo, version, 11, -1);
    return stream;
}

} // namespace Serialization
