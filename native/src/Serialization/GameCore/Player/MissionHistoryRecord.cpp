#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x2af01f0
OStream& operator<<(OStream& stream, const GameCore::Player::MissionHistoryRecord& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
