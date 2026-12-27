#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource_XP1.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char * tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.Clear();
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231b9e0
const char * DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}



} // namespace GameCore::Definition
