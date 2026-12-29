#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
