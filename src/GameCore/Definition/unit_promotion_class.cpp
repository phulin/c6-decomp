#include "GameCore/Definition/unit_promotion_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dc40
void UnitPromotionClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char* promotionClassType) {
    m_PromotionClassType = promotionClassType ? promotionClassType : "";
    m_PromotionClassTypeHash = promotionClassType ? c6::initialization::MakeHash(promotionClassType) : 0;
}

// Linux XP2 RVA 0x22764e0
UnitPromotionClass::UnitPromotionClass() = default;

// Linux XP2 RVA 0x22818b0
// Linux XP2 RVA 0x22818f0
UnitPromotionClass::~UnitPromotionClass() = default;

// Linux XP2 RVA 0x231f120
void UnitPromotionClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e360
const char* UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
