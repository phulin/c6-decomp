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
