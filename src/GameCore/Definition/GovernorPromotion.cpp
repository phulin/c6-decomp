#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GovernorPromotion.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernorPromotion.cpp.h"





















namespace GameCore::Definition {





// Linux XP2 RVA 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}









// Linux XP2 RVA 0x227c900
// Linux XP2 RVA 0x227c950
GovernorPromotion::~GovernorPromotion() = default;









} // namespace GameCore::Definition
