#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Quests/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Quests_Manager = 2;

// Linux XP2 RVA 0x26a6c00
OStream& operator<<(OStream& saveTo, const GameCore::Quests::Manager& readFrom) {
    saveTo << CurrentVersion_Quests_Manager;
    saveTo << readFrom.m_iNumQuestsEverAssigned;
    saveTo << readFrom.m_vCurrentQuestData;
    saveTo << readFrom.m_vCompletedQuestData;

    for (const auto& currentData : readFrom.m_vCurrentQuestData.get()) {
        if (currentData.m_eType != GameCore::QuestTypes(-1)) {
            readFrom.m_vpQuestLogic[static_cast<int>(currentData.m_eType)]->WriteParameterData(
                saveTo, currentData);
        }
    }
    for (const auto& completedData : readFrom.m_vCompletedQuestData.get()) {
        if (completedData.m_eType != GameCore::QuestTypes(-1)) {
            readFrom.m_vpQuestLogic[static_cast<int>(completedData.m_eType)]->WriteParameterData(
                saveTo, completedData);
        }
    }
    return saveTo;
}

// Linux XP2 RVA 0x26a6d20
IStream& operator>>(IStream& loadFrom, GameCore::Quests::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_iNumQuestsEverAssigned;
    loadFrom >> writeTo.m_vCurrentQuestData;
    loadFrom >> writeTo.m_vCompletedQuestData;

    if (iVersion >= CurrentVersion_Quests_Manager) {
        for (auto& currentData : writeTo.m_vCurrentQuestData.edit()) {
            if (currentData.m_eType != GameCore::QuestTypes(-1)) {
                writeTo.m_vpQuestLogic[static_cast<int>(currentData.m_eType)]->ReadParameterData(
                    loadFrom, currentData);
            }
        }
        for (auto& completedData : writeTo.m_vCompletedQuestData.edit()) {
            if (completedData.m_eType != GameCore::QuestTypes(-1)) {
                writeTo.m_vpQuestLogic[static_cast<int>(completedData.m_eType)]->ReadParameterData(
                    loadFrom, completedData);
            }
        }
    }
    return loadFrom;
}

} // namespace Serialization
