#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class LoyaltyLevel : public IProperties {
public:
    float m_GrowthChange{};
    float m_YieldChange{};
    std::string m_Name{};

    // Linux XP2 RVA 0x288c5b0
    [[nodiscard]] float GetGrowthChange() const { return m_GrowthChange; }
    // Linux XP2 RVA 0x289c240
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x289c230
    [[nodiscard]] float GetYieldChange() const { return m_YieldChange; }

    std::uint32_t m_CollectionIndex{};
    std::int32_t m_LoyaltyMax{};
    std::int32_t m_LoyaltyMin{};

    // Linux XP2 RVA 0x2878f60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2878f40
    [[nodiscard]] std::int32_t GetLoyaltyMax() const { return m_LoyaltyMax; }
    // Linux XP2 RVA 0x2878f50
    [[nodiscard]] std::int32_t GetLoyaltyMin() const { return m_LoyaltyMin; }

public:
    // XP2 declaration 0x2201950
    void SetDescription(const char * description);
    // XP2 declaration 0x22019b0
    void SetLoyaltyLevelType(const char * loyaltyLevelType);
    // XP2 declaration 0x22019f0
    void SetName(const char * name);
    // XP2 declaration 0x223e130
    static void Construct();
    // XP2 declaration 0x223e1b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e1c0
    void SetGrowthChange(float growthChange);
    // XP2 declaration 0x223e1d0
    void SetIdentityChange(float identityChange);
    // XP2 declaration 0x223e1e0
    void SetLoyaltyMax(int32_t loyaltyMax);
    // XP2 declaration 0x223e1f0
    void SetLoyaltyMin(int32_t loyaltyMin);
    // XP2 declaration 0x223e200
    void SetYieldChange(float yieldChange);
    // XP2 declaration 0x227dcd0
    // XP2 declaration 0x227dd10
    void Destruct();
    // XP2 declaration 0x22e35c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e3af0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cd80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cdb0
    const char * GetTypeName() const;
};
}
