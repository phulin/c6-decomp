#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Quest : public IProperties {
public:
    std::string m_Description{};
    std::string m_IconString{};
    std::optional<std::string> m_InstanceDescription{};
    std::string m_QuestType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2244330
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f5940
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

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

    void SetDescription(const char * description);
    void SetIconString(const char * iconString);
    void SetInstanceDescription(const char * instanceDescription);
    void SetInstanceName(const char * instanceName);
    void SetInstanceReward(const char * instanceReward);
    void SetName(const char * name);
    void SetQuestType(const char * questType);
    void SetReward(const char * reward);
    // XP2 declaration 0x2244210
    static void Construct();
    // XP2 declaration 0x227f050
    // XP2 declaration 0x227f0c0
    void Destruct();
    // XP2 declaration 0x231d840
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
    const char * GetInstanceDescription() const;
};
}
