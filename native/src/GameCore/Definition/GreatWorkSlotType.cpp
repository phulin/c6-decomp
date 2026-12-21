#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x205ae00
uint32 GameCore::Definition::GreatWorkSlotType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22392c0
void GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22969d0
int32 GameCore::Definition::GreatWorkSlotType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22db1e0
void GameCore::Definition::GreatWorkSlotType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22db710
uint32 GameCore::Definition::GreatWorkSlotType::GetTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c8e0
void GreatWorkSlotType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c910
const char * GreatWorkSlotType::GetTypeName() const {
    return m_GreatWorkSlotType.c_str();
}

// Linux XP2 RVA 0x2239280
GreatWorkSlotType::GreatWorkSlotType() = default;

// Linux XP2 RVA 0x227cf40
// Linux XP2 RVA 0x227cf70
GreatWorkSlotType::~GreatWorkSlotType() = default;

} // namespace GameCore::Definition
