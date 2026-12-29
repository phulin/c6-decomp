#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Quest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Quest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Quest::GetTypeHash() const {
    return m_QuestTypeHash;
}
inline uint32 GameCore::Definition::Quest::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void Quest::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetQuestType(const char * questType) {
    if (questType) {
        m_QuestType = questType;
        m_QuestTypeHash = GameCore::Utilities::MakeHash(questType);
    } else {
        m_QuestType.Empty();
        m_QuestTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Quest::SetReward(const char * reward) {
    if (reward) m_Reward = reward;
    else m_Reward.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Quest::GetTypeName() const {
    return m_QuestType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Quest::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Quest::GetDescription() const {
    return m_Description.c_str();
}
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceReward() const { return m_InstanceReward.IsValid() ? m_InstanceReward.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Quest::GetReward() const { return m_Reward.c_str(); }
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceName() const { return m_InstanceName.IsValid() ? m_InstanceName.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceDescription() const {
    return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
