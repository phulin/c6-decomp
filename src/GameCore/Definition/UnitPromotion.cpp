#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/UnitPromotion.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitPromotion.cpp.h"















namespace GameCore::Definition {







// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) {
        m_PromotionClass = promotionClass;
        m_PromotionClassHash = GameCore::Utilities::MakeHash(promotionClass);
    } else {
        m_PromotionClass.Clear();
        m_PromotionClassHash = 0;
    }
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char * specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.Clear();
}


















} // namespace GameCore::Definition
