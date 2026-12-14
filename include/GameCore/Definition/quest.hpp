#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

};
}
