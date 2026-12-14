#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class LoyaltyLevel : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201950
    void SetDescription(const char * description);
    // XP2 declaration 0x22019b0
    void SetLoyaltyLevelType(const char * loyaltyLevelType);
    // XP2 declaration 0x22019f0
    void SetName(const char * name);
    // XP2 declaration 0x223e130
    LoyaltyLevel();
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
    virtual ~LoyaltyLevel();
    // XP2 declaration 0x22e35c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e3af0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cd80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cdb0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_LoyaltyLevelTypeHash;  // 0x18
    int32_t m_LoyaltyMax;  // 0x1c
    int32_t m_LoyaltyMin;  // 0x20
    float m_GrowthChange;  // 0x24
    float m_IdentityChange;  // 0x28
    float m_YieldChange;  // 0x2c
    String::Basic m_LoyaltyLevelType;  // 0x30
    String::Basic m_Name;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x40
};

} // namespace xp2::GameCore::Definition
