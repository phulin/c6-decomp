#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Quest : public IProperties {
public:
    std::string m_Name{};
    std::string m_Reward{};
    std::optional<std::string> m_InstanceName{};
    std::optional<std::string> m_InstanceReward{};

    // Linux XP2 RVA 0x2c97070
    [[nodiscard]] const char* GetInstanceName() const { return m_InstanceName ? m_InstanceName->c_str() : nullptr; }
    // Linux XP2 RVA 0x2c95780
    [[nodiscard]] const char* GetInstanceReward() const { return m_InstanceReward ? m_InstanceReward->c_str() : nullptr; }
    // Linux XP2 RVA 0x2c95760
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2c957b0
    [[nodiscard]] const char* GetReward() const { return m_Reward.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_QuestTypeHash{};

    // Linux XP2 RVA 0x295ce10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22f5e70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_QuestTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Quest
    // XP2 declaration 0x2244210
    Quest();
    // XP2 declaration 0x227f050
    // XP2 declaration 0x227f0c0
    virtual ~Quest();  // virtual slot 0
    // No separate body
    Quest(const GameCore::Definition::Quest &);
    // No separate body
    Quest(GameCore::Definition::Quest &&);
    // No separate body
    GameCore::Definition::Quest & operator=(const GameCore::Definition::Quest &);
    // No separate body
    GameCore::Definition::Quest & operator=(GameCore::Definition::Quest &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244330
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22f5940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d870
    const char * GetTypeName() const;
    // XP2 declaration 0x2c95770
    const char * GetDescription() const;
    // XP2 declaration 0x22079c0
    void SetDescription(const char * description);
    // No separate body
    const char * GetIconString() const;
    // XP2 declaration 0x22079e0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x2c970a0
    const char * GetInstanceDescription() const;
    // XP2 declaration 0x2207a00
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2207a60
    void SetInstanceName(const char * instanceName);
    // XP2 declaration 0x2207ac0
    void SetInstanceReward(const char * instanceReward);
    // XP2 declaration 0x2207b20
    void SetName(const char * name);
    // No separate body
    const char * GetQuestType() const;
    // No separate body
    uint32 GetQuestTypeHash() const;
    // XP2 declaration 0x2207b40
    void SetQuestType(const char * questType);
    // XP2 declaration 0x2207b80
    void SetReward(const char * reward);
    // XP2 declaration 0x231d840
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Description;  // offset 0x20
    String::Basic m_IconString;  // offset 0x28
    String::Basic m_QuestType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_InstanceDescription;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::QuestCollectionBuilder
namespace GameCore::Definition {
class QuestCollectionBuilder {
public:
    // XP2 declaration 0x2207ba0
    static GameCore::Definition::Quest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207d70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
