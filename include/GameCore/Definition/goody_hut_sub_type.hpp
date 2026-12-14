#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21fa260
    void SetDescription(const char * description);
    // XP2 declaration 0x21fa2c0
    void SetGoodyHut(const char * goodyHut);
    // XP2 declaration 0x21fa2e0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x21fa300
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235a70
    static void Construct();
    // XP2 declaration 0x2235b00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235b10
    void SetIsExperience(bool experience);
    // XP2 declaration 0x2235b20
    void SetHeal(int32_t heal);
    // XP2 declaration 0x2235b30
    void SetIsMinOneCity(bool minOneCity);
    // XP2 declaration 0x2235b40
    void SetIsRelic(bool relic);
    // XP2 declaration 0x2235b50
    void SetIsRequiresUnit(bool requiresUnit);
    // XP2 declaration 0x2235b60
    void SetIsTrader(bool trader);
    // XP2 declaration 0x2235b70
    void SetTurn(int32_t turn);
    // XP2 declaration 0x2235b80
    void SetIsUpgradeUnit(bool upgradeUnit);
    // XP2 declaration 0x2235b90
    void SetWeight(int32_t weight);
    // XP2 declaration 0x227c3b0
    // XP2 declaration 0x227c3f0
    void Destruct();
    // XP2 declaration 0x22946c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22cfc40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c200
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c230
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07dd0
    const char * GetDescription() const;
};
}
