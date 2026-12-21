#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239430
void GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296930
int32 GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22da0b0
void GameCore::Definition::GreatWork_ValidSubType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x297abd0
uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

// Linux XP2 RVA 0x297abe0
uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x205adf0
const GameCore::Definition::GreatWorkSlotType * GreatWork_ValidSubType::GetSlotReference() const { return m_SlotReference; }

// Linux XP2 RVA 0x205ae10
const GameCore::Definition::GreatWorkObjectType * GreatWork_ValidSubType::GetObjectReference() const { return m_ObjectReference; }

// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2296950
void GreatWork_ValidSubType::SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference) { m_ObjectReference = objectReference; }

// Linux XP2 RVA 0x22969e0
void GreatWork_ValidSubType::SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference) { m_SlotReference = slotReference; }

// Linux XP2 RVA 0x231c840
void GreatWork_ValidSubType::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22393d0
GreatWork_ValidSubType::GreatWork_ValidSubType() = default;

// Linux XP2 RVA 0x227d040
// Linux XP2 RVA 0x227d070
GreatWork_ValidSubType::~GreatWork_ValidSubType() = default;

} // namespace GameCore::Definition
