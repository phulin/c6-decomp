#include "String/BasicT.inl"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d5ba0
int32 GameCore::Definition::Government_SlotCount::GetNumSlots() const {
    return m_NumSlots;
}

// Linux XP2 RVA 0x22365d0
void GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22365e0
void GameCore::Definition::Government_SlotCount::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}

// Linux XP2 RVA 0x2294a60
int32 GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d1cc0
void GameCore::Definition::Government_SlotCount::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5bb0
const GameCore::Definition::GovernmentSlot * Government_SlotCount::GetSlotReference() const { return m_SlotReference; }

// Linux XP2 RVA 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
    } else {
        m_GovernmentSlotType.Empty();
    }
}

// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2294e60
void Government_SlotCount::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }

// Linux XP2 RVA 0x2294ef0
void Government_SlotCount::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) { m_SlotReference = slotReference; }

// Linux XP2 RVA 0x231c340
void Government_SlotCount::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2236570
Government_SlotCount::Government_SlotCount() = default;

// Linux XP2 RVA 0x227c6a0
// Linux XP2 RVA 0x227c6d0
Government_SlotCount::~Government_SlotCount() = default;

} // namespace GameCore::Definition
