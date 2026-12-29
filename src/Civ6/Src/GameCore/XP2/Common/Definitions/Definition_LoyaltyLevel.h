#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class LoyaltyLevel; }

namespace GameCore::Definition {

class LoyaltyLevelCollectionBuilder {
public:
    // XP2 declaration 0x2201a10
    static GameCore::Definition::LoyaltyLevel * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201b80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::LoyaltyLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::LoyaltyLevel::SetGrowthChange(float growthChange) {
    this->m_GrowthChange = growthChange;
}
inline void GameCore::Definition::LoyaltyLevel::SetIdentityChange(float identityChange) {
    this->m_IdentityChange = identityChange;
}
inline void GameCore::Definition::LoyaltyLevel::SetLoyaltyMax(int32 loyaltyMax) {
    this->m_LoyaltyMax = loyaltyMax;
}
inline void GameCore::Definition::LoyaltyLevel::SetLoyaltyMin(int32 loyaltyMin) {
    this->m_LoyaltyMin = loyaltyMin;
}
inline void GameCore::Definition::LoyaltyLevel::SetYieldChange(float yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline void GameCore::Definition::LoyaltyLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::LoyaltyLevel::GetTypeHash() const {
    return m_LoyaltyLevelTypeHash;
}
inline int32 GameCore::Definition::LoyaltyLevel::GetLoyaltyMax() const {
    return m_LoyaltyMax;
}
inline int32 GameCore::Definition::LoyaltyLevel::GetLoyaltyMin() const {
    return m_LoyaltyMin;
}
inline uint32 GameCore::Definition::LoyaltyLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline float GameCore::Definition::LoyaltyLevel::GetGrowthChange() const {
    return m_GrowthChange;
}
inline float GameCore::Definition::LoyaltyLevel::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void LoyaltyLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * LoyaltyLevel::GetTypeName() const {
    return m_LoyaltyLevelType.c_str();
}
}
namespace GameCore::Definition {
inline const char * LoyaltyLevel::GetName() const { return m_Name.c_str(); }
}
