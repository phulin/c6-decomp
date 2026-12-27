#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/LoyaltyLevel.cpp.h"



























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











} // namespace GameCore::Definition
