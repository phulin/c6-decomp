#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::LoyaltyLevel
    // XP2 declaration 0x223e130
    LoyaltyLevel();
    // XP2 declaration 0x227dcd0
    // XP2 declaration 0x227dd10
    virtual ~LoyaltyLevel();  // virtual slot 0
    // No separate body
    LoyaltyLevel(const GameCore::Definition::LoyaltyLevel &);
    // No separate body
    LoyaltyLevel(GameCore::Definition::LoyaltyLevel &&);
    // No separate body
    GameCore::Definition::LoyaltyLevel & operator=(const GameCore::Definition::LoyaltyLevel &);
    // No separate body
    GameCore::Definition::LoyaltyLevel & operator=(GameCore::Definition::LoyaltyLevel &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e1b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e35c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e3af0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cdb0
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2201950
    void SetDescription(const char * description);
    // XP2 declaration 0x223e1c0
    void SetGrowthChange(float growthChange);
    // No separate body
    float GetIdentityChange() const;
    // XP2 declaration 0x223e1d0
    void SetIdentityChange(float identityChange);
    // No separate body
    const char * GetLoyaltyLevelType() const;
    // No separate body
    uint32 GetLoyaltyLevelTypeHash() const;
    // XP2 declaration 0x22019b0
    void SetLoyaltyLevelType(const char * loyaltyLevelType);
    // XP2 declaration 0x223e1e0
    void SetLoyaltyMax(int32 loyaltyMax);
    // XP2 declaration 0x223e1f0
    void SetLoyaltyMin(int32 loyaltyMin);
    // XP2 declaration 0x22019f0
    void SetName(const char * name);
    // XP2 declaration 0x223e200
    void SetYieldChange(float yieldChange);
    // XP2 declaration 0x231cd80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_LoyaltyLevelTypeHash;  // offset 0x18
    float m_IdentityChange;  // offset 0x28
    String::Basic m_LoyaltyLevelType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::LoyaltyLevelCollectionBuilder
namespace GameCore::Definition {
class LoyaltyLevelCollectionBuilder {
public:
    // XP2 declaration 0x2201a10
    static GameCore::Definition::LoyaltyLevel * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201b80
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
