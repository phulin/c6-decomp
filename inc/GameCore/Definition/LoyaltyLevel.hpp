#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class LoyaltyLevel final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_LoyaltyLevelTypeHash;
    int32 m_LoyaltyMax;
    int32 m_LoyaltyMin;
    float m_GrowthChange;
    float m_IdentityChange;
    float m_YieldChange;
    ::String::Basic m_LoyaltyLevelType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
public:
    // XP2 declaration 0x223e130
    LoyaltyLevel() = default;
    // XP2 declaration 0x227dcd0
    // XP2 declaration 0x227dd10
    virtual ~LoyaltyLevel();
    LoyaltyLevel(const GameCore::Definition::LoyaltyLevel &);
    LoyaltyLevel(GameCore::Definition::LoyaltyLevel &&);
    GameCore::Definition::LoyaltyLevel & operator=(const GameCore::Definition::LoyaltyLevel &);
    GameCore::Definition::LoyaltyLevel & operator=(GameCore::Definition::LoyaltyLevel &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e1b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2878f60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e35c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e3af0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cdb0
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2201950
    void SetDescription(const char * description);
    // XP2 declaration 0x288c5b0
    float GetGrowthChange() const;
    // XP2 declaration 0x223e1c0
    void SetGrowthChange(float growthChange);
    float GetIdentityChange() const;
    // XP2 declaration 0x223e1d0
    void SetIdentityChange(float identityChange);
    const char * GetLoyaltyLevelType() const;
    uint32 GetLoyaltyLevelTypeHash() const;
    // XP2 declaration 0x22019b0
    void SetLoyaltyLevelType(const char * loyaltyLevelType);
    // XP2 declaration 0x2878f40
    int32 GetLoyaltyMax() const;
    // XP2 declaration 0x223e1e0
    void SetLoyaltyMax(int32 loyaltyMax);
    // XP2 declaration 0x2878f50
    int32 GetLoyaltyMin() const;
    // XP2 declaration 0x223e1f0
    void SetLoyaltyMin(int32 loyaltyMin);
    // XP2 declaration 0x289c240
    const char * GetName() const;
    // XP2 declaration 0x22019f0
    void SetName(const char * name);
    // XP2 declaration 0x289c230
    float GetYieldChange() const;
    // XP2 declaration 0x223e200
    void SetYieldChange(float yieldChange);
    // XP2 declaration 0x231cd80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
