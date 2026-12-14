#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Quest : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22079c0
    void SetDescription(const char * description);
    // XP2 declaration 0x22079e0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x2207a00
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2207a60
    void SetInstanceName(const char * instanceName);
    // XP2 declaration 0x2207ac0
    void SetInstanceReward(const char * instanceReward);
    // XP2 declaration 0x2207b20
    void SetName(const char * name);
    // XP2 declaration 0x2207b40
    void SetQuestType(const char * questType);
    // XP2 declaration 0x2207b80
    void SetReward(const char * reward);
    // XP2 declaration 0x2244210
    Quest();
    // XP2 declaration 0x2244330
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f050
    // XP2 declaration 0x227f0c0
    virtual ~Quest();
    // XP2 declaration 0x22f5940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d840
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d870
    const char * GetTypeName() const;
    // XP2 declaration 0x2c95770
    const char * GetDescription() const;
    // XP2 declaration 0x2c970a0
    const char * GetInstanceDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_QuestTypeHash;  // 0x18
    String::Basic m_Description;  // 0x20
    String::Basic m_IconString;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_QuestType;  // 0x38
    String::Basic m_Reward;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InstanceDescription;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InstanceName;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InstanceReward;  // 0x68
};

} // namespace xp2::GameCore::Definition
