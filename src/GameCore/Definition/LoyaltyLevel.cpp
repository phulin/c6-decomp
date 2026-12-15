#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201950
void LoyaltyLevel::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x22019b0
void LoyaltyLevel::SetLoyaltyLevelType(const char* loyaltyLevelType) {
    m_LoyaltyLevelType = loyaltyLevelType ? loyaltyLevelType : "";
    m_LoyaltyLevelTypeHash = loyaltyLevelType ? GameCore::Utilities::MakeHash(loyaltyLevelType) : 0;
}

// Linux XP2 RVA 0x22019f0
void LoyaltyLevel::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223e130
LoyaltyLevel::LoyaltyLevel() = default;

// Linux XP2 RVA 0x227dcd0
// Linux XP2 RVA 0x227dd10
LoyaltyLevel::~LoyaltyLevel() = default;

// Linux XP2 RVA 0x231cd80
void LoyaltyLevel::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cdb0
const char* LoyaltyLevel::GetTypeName() const {
    return m_LoyaltyLevelType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223e1b0
    void LoyaltyLevel::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e35c0
    void LoyaltyLevel::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22e3af0
    [[nodiscard]] std::uint32_t LoyaltyLevel::GetTypeHash() const { return m_LoyaltyLevelTypeHash; }

    // Linux XP2 RVA 0x223e1c0
    void LoyaltyLevel::SetGrowthChange(float growthChange) { m_GrowthChange = growthChange; }

    // Linux XP2 RVA 0x223e1d0
    void LoyaltyLevel::SetIdentityChange(float identityChange) { m_IdentityChange = identityChange; }

    // Linux XP2 RVA 0x223e1e0
    void LoyaltyLevel::SetLoyaltyMax(std::int32_t loyaltyMax) { m_LoyaltyMax = loyaltyMax; }

    // Linux XP2 RVA 0x223e1f0
    void LoyaltyLevel::SetLoyaltyMin(std::int32_t loyaltyMin) { m_LoyaltyMin = loyaltyMin; }

    // Linux XP2 RVA 0x223e200
    void LoyaltyLevel::SetYieldChange(float yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x288c5b0
    [[nodiscard]] float LoyaltyLevel::GetGrowthChange() const { return m_GrowthChange; }

    // Linux XP2 RVA 0x289c240
    [[nodiscard]] const char* LoyaltyLevel::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x289c230
    [[nodiscard]] float LoyaltyLevel::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x2878f60
    [[nodiscard]] std::uint32_t LoyaltyLevel::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2878f40
    [[nodiscard]] std::int32_t LoyaltyLevel::GetLoyaltyMax() const { return m_LoyaltyMax; }

    // Linux XP2 RVA 0x2878f50
    [[nodiscard]] std::int32_t LoyaltyLevel::GetLoyaltyMin() const { return m_LoyaltyMin; }

}
