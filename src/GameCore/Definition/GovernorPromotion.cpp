#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2104380
const char* GovernorPromotion::GetGovernorPromotionType() const {
    return m_GovernorPromotionType.c_str();
}

// Linux XP2 RVA 0x21fb940
void GovernorPromotion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
    m_GovernorPromotionTypeHash = governorPromotionType ? GameCore::Utilities::MakeHash(governorPromotionType) : 0;
}

// Linux XP2 RVA 0x21fb9a0
void GovernorPromotion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2236cd0
GovernorPromotion::GovernorPromotion() = default;

// Linux XP2 RVA 0x227c900
// Linux XP2 RVA 0x227c950
GovernorPromotion::~GovernorPromotion() = default;

// Linux XP2 RVA 0x231c5d0
void GovernorPromotion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295d3e0
const char* GovernorPromotion::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
