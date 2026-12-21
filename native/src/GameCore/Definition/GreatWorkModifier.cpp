#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2238f80
void GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22da6b0
void GameCore::Definition::GreatWorkModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd960
void GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
    } else {
        m_GreatWorkType.Empty();
    }
}

// Linux XP2 RVA 0x21fd980
void GreatWorkModifier::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}

// Linux XP2 RVA 0x231c880
void GreatWorkModifier::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2238f20
GreatWorkModifier::GreatWorkModifier() = default;

// Linux XP2 RVA 0x227ce80
// Linux XP2 RVA 0x227ceb0
GreatWorkModifier::~GreatWorkModifier() = default;

} // namespace GameCore::Definition
