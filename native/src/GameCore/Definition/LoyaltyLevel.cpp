#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223e1b0
void GameCore::Definition::LoyaltyLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223e1c0
void GameCore::Definition::LoyaltyLevel::SetGrowthChange(float growthChange) {
    this->m_GrowthChange = growthChange;
}

// Linux XP2 RVA 0x223e1d0
void GameCore::Definition::LoyaltyLevel::SetIdentityChange(float identityChange) {
    this->m_IdentityChange = identityChange;
}

// Linux XP2 RVA 0x223e1e0
void GameCore::Definition::LoyaltyLevel::SetLoyaltyMax(int32 loyaltyMax) {
    this->m_LoyaltyMax = loyaltyMax;
}

// Linux XP2 RVA 0x223e1f0
void GameCore::Definition::LoyaltyLevel::SetLoyaltyMin(int32 loyaltyMin) {
    this->m_LoyaltyMin = loyaltyMin;
}

// Linux XP2 RVA 0x223e200
void GameCore::Definition::LoyaltyLevel::SetYieldChange(float yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x22e35c0
void GameCore::Definition::LoyaltyLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e3af0
uint32 GameCore::Definition::LoyaltyLevel::GetTypeHash() const {
    return m_LoyaltyLevelTypeHash;
}

// Linux XP2 RVA 0x2878f40
int32 GameCore::Definition::LoyaltyLevel::GetLoyaltyMax() const {
    return m_LoyaltyMax;
}

// Linux XP2 RVA 0x2878f50
int32 GameCore::Definition::LoyaltyLevel::GetLoyaltyMin() const {
    return m_LoyaltyMin;
}

// Linux XP2 RVA 0x2878f60
uint32 GameCore::Definition::LoyaltyLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x288c5b0
float GameCore::Definition::LoyaltyLevel::GetGrowthChange() const {
    return m_GrowthChange;
}

// Linux XP2 RVA 0x289c230
float GameCore::Definition::LoyaltyLevel::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201950
void LoyaltyLevel::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x22019b0
void LoyaltyLevel::SetLoyaltyLevelType(const char * loyaltyLevelType) {
    if (loyaltyLevelType) {
        m_LoyaltyLevelType = loyaltyLevelType;
        m_LoyaltyLevelTypeHash = GameCore::Utilities::MakeHash(loyaltyLevelType);
    } else {
        m_LoyaltyLevelType.Empty();
        m_LoyaltyLevelTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22019f0
void LoyaltyLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231cd80
void LoyaltyLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cdb0
const char * LoyaltyLevel::GetTypeName() const {
    return m_LoyaltyLevelType.c_str();
}

// Linux XP2 RVA 0x289c240
const char * LoyaltyLevel::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x223e130
LoyaltyLevel::LoyaltyLevel() = default;

// Linux XP2 RVA 0x227dcd0
// Linux XP2 RVA 0x227dd10
LoyaltyLevel::~LoyaltyLevel() = default;

} // namespace GameCore::Definition
