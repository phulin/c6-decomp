#include "GameCore/Definition/diplomatic_visibility_source_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char* tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.reset();
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char* visibilitySourceType) {
    m_VisibilitySourceType = visibilitySourceType ? visibilitySourceType : "";
    m_VisibilitySourceTypeHash = visibilitySourceType ? c6::initialization::MakeHash(visibilitySourceType) : 0;
}

// Linux XP2 RVA 0x222e000
DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1() = default;

// Linux XP2 RVA 0x227ab60
// Linux XP2 RVA 0x227ab90
DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() = default;

// Linux XP2 RVA 0x231b9b0
void DiplomaticVisibilitySource_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b9e0
const char* DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

} // namespace GameCore::Definition
