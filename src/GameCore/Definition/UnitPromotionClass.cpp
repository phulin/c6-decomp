#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitPromotionClass.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char * promotionClassType) {
    if (promotionClassType) {
        m_PromotionClassType = promotionClassType;
        m_PromotionClassTypeHash = GameCore::Utilities::MakeHash(promotionClassType);
    } else {
        m_PromotionClassType.Empty();
        m_PromotionClassTypeHash = 0;
    }
}







// Linux XP2 RVA 0x22818b0
// Linux XP2 RVA 0x22818f0
UnitPromotionClass::~UnitPromotionClass() = default;





} // namespace GameCore::Definition
