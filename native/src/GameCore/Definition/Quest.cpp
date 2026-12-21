#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Quest.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244330
void GameCore::Definition::Quest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f5940
void GameCore::Definition::Quest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f5e70
uint32 GameCore::Definition::Quest::GetTypeHash() const {
    return m_QuestTypeHash;
}

// Linux XP2 RVA 0x295ce10
uint32 GameCore::Definition::Quest::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22079c0
void Quest::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x22079e0
void Quest::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x2207a00
void Quest::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2207a60
void Quest::SetInstanceName(const char * instanceName) {
    if (instanceName) m_InstanceName = instanceName;
    else m_InstanceName.Clear();
}

// Linux XP2 RVA 0x2207ac0
void Quest::SetInstanceReward(const char * instanceReward) {
    if (instanceReward) m_InstanceReward = instanceReward;
    else m_InstanceReward.Clear();
}

// Linux XP2 RVA 0x2207b20
void Quest::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2207b40
void Quest::SetQuestType(const char * questType) {
    if (questType) {
        m_QuestType = questType;
        m_QuestTypeHash = GameCore::Utilities::MakeHash(questType);
    } else {
        m_QuestType.Empty();
        m_QuestTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2207b80
void Quest::SetReward(const char * reward) {
    if (reward) m_Reward = reward;
    else m_Reward.Empty();
}

// Linux XP2 RVA 0x231d840
void Quest::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d870
const char * Quest::GetTypeName() const {
    return m_QuestType.c_str();
}

// Linux XP2 RVA 0x2c95760
const char * Quest::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2c95770
const char * Quest::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2c95780
const char * Quest::GetInstanceReward() const { return m_InstanceReward.IsValid() ? m_InstanceReward.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2c957b0
const char * Quest::GetReward() const { return m_Reward.c_str(); }

// Linux XP2 RVA 0x2c97070
const char * Quest::GetInstanceName() const { return m_InstanceName.IsValid() ? m_InstanceName.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2c970a0
const char * Quest::GetInstanceDescription() const {
    return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2244210
Quest::Quest() = default;

// Linux XP2 RVA 0x227f050
// Linux XP2 RVA 0x227f0c0
Quest::~Quest() = default;

} // namespace GameCore::Definition
