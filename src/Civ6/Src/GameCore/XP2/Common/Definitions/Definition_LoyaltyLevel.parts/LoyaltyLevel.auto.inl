#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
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
inline void LoyaltyLevel::SetLoyaltyLevelType(const char * loyaltyLevelType) {
    if (loyaltyLevelType) {
        m_LoyaltyLevelType = loyaltyLevelType;
        m_LoyaltyLevelTypeHash = GameCore::Utilities::MakeHash(loyaltyLevelType);
    } else {
        m_LoyaltyLevelType.Empty();
        m_LoyaltyLevelTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void LoyaltyLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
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
namespace GameCore::Definition {
}
