#include "GameCore/Definition/unit_promotion_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dd70
void UnitPromotionPrereq::SetPrereqUnitPromotion(const char* prereqUnitPromotion) {
    m_PrereqUnitPromotion = prereqUnitPromotion ? prereqUnitPromotion : "";
}

// Linux XP2 RVA 0x221dd90
void UnitPromotionPrereq::SetUnitPromotion(const char* unitPromotion) {
    m_UnitPromotion = unitPromotion ? unitPromotion : "";
}

// Linux XP2 RVA 0x22767c0
UnitPromotionPrereq::UnitPromotionPrereq() = default;

// Linux XP2 RVA 0x2281940
// Linux XP2 RVA 0x2281970
UnitPromotionPrereq::~UnitPromotionPrereq() = default;

// Linux XP2 RVA 0x231f170
void UnitPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
