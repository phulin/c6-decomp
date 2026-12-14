#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d940
void UnitPromotion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221d960
void UnitPromotion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char* promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.reset();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char* specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.reset();
}

// Linux XP2 RVA 0x221da60
void UnitPromotion::SetUnitPromotionType(const char* unitPromotionType) {
    m_UnitPromotionType = unitPromotionType ? unitPromotionType : "";
    m_UnitPromotionTypeHash = unitPromotionType ? GameCore::Utilities::MakeHash(unitPromotionType) : 0;
}

// Linux XP2 RVA 0x22761c0
UnitPromotion::UnitPromotion() = default;

// Linux XP2 RVA 0x22817f0
// Linux XP2 RVA 0x2281850
UnitPromotion::~UnitPromotion() = default;

// Linux XP2 RVA 0x231f0c0
void UnitPromotion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295bde0
const char* UnitPromotion::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
