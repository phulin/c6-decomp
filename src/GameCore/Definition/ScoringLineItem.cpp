#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "au/GameCore/Definition/ScoringLineItem.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}













































// Linux XP2 RVA 0x22172c0
void ScoringLineItem::SetLineItemType(const char * lineItemType) {
    if (lineItemType) m_LineItemType = lineItemType;
    else m_LineItemType.Empty();
    m_LineItemTypeHash = lineItemType ? GameCore::Utilities::MakeHash(lineItemType) : 0;
}



















































} // namespace GameCore::Definition
