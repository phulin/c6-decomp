#include "GameCore/Definition/ScoringLineItem.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e2b0
void ScoringLineItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

} // namespace GameCore::Definition
