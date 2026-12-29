#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Quests/QuestData.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Quests/QuestData.cpp.h"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2c9a940
OStream& operator<<(OStream& stream, const GameCore::Quests::QuestData& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eState);
    stream << value.m_eClient;
    stream << value.m_eActor;
    stream << value.m_eType;
    stream << value.m_iID;
    stream << value.m_iTurnStarted;
    stream << value.m_iTurnCompleted;
    return stream;
}

// Linux XP2 RVA 0x2c9a9c0
IStream& operator>>(IStream& stream, GameCore::Quests::QuestData& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_eState);
    stream >> value.m_eClient;
    stream >> value.m_eActor;
    stream >> value.m_eType;
    stream >> value.m_iID;
    stream >> value.m_iTurnStarted;
    stream >> value.m_iTurnCompleted;
    if (version < 2) {
        stream >> value.m_iPrimaryParameter;
        stream >> value.m_iSecondaryParameter;
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData()
    : m_eState(QuestStates::INACTIVE), m_eClient(PlayerTypes::NO_PLAYER),
      m_eActor(PlayerTypes::NO_PLAYER), m_eType(QuestTypes::NO_QUEST), m_iID(-1),
      m_iTurnStarted(-1), m_iTurnCompleted(-1), m_iPrimaryParameter(-1), m_iSecondaryParameter(-1) {}

} // namespace GameCore::Quests

// Linux XP2 RVA 0x2c9ab10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Quests::QuestData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
