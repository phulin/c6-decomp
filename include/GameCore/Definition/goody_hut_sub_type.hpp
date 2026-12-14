#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GoodyHutSubType : public IProperties {
public:
    std::string m_GoodyHut{};
    std::string m_SubTypeGoodyHut{};
    bool m_MinOneCity{};
    bool m_UpgradeUnit{};
    bool m_Experience{};
    bool m_Relic{};
    bool m_Trader{};
    bool m_RequiresUnit{};

    // Linux XP2 RVA 0x29eb680
    [[nodiscard]] const char* GetGoodyHut() const { return m_GoodyHut.c_str(); }
    // Linux XP2 RVA 0x242f9a0
    [[nodiscard]] const char* GetSubTypeGoodyHut() const { return m_SubTypeGoodyHut.c_str(); }
    // Linux XP2 RVA 0x2b07ba0
    [[nodiscard]] bool IsExperience() const { return m_Experience; }
    // Linux XP2 RVA 0x2b07b80
    [[nodiscard]] bool IsMinOneCity() const { return m_MinOneCity; }
    // Linux XP2 RVA 0x2b07bc0
    [[nodiscard]] bool IsRelic() const { return m_Relic; }
    // Linux XP2 RVA 0x2b07c80
    [[nodiscard]] bool IsRequiresUnit() const { return m_RequiresUnit; }
    // Linux XP2 RVA 0x2b07bd0
    [[nodiscard]] bool IsTrader() const { return m_Trader; }
    // Linux XP2 RVA 0x2b07b90
    [[nodiscard]] bool IsUpgradeUnit() const { return m_UpgradeUnit; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_SubTypeGoodyHutHash{};
    std::int32_t m_Heal{};
    std::int32_t m_Turn{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2b07c90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2b07bb0
    [[nodiscard]] std::int32_t GetHeal() const { return m_Heal; }
    // Linux XP2 RVA 0x2b07c50
    [[nodiscard]] std::uint32_t GetSubTypeGoodyHutHash() const { return m_SubTypeGoodyHutHash; }
    // Linux XP2 RVA 0x2b07b70
    [[nodiscard]] std::int32_t GetTurn() const { return m_Turn; }
    // Linux XP2 RVA 0x22d0170
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }
    // Linux XP2 RVA 0x2b07a70
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

};
}
