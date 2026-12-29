#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Government_SlotCount::GetNumSlots() const {
    return m_NumSlots;
}
inline void GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Government_SlotCount::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}
inline int32 GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Government_SlotCount::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GovernmentSlot * Government_SlotCount::GetSlotReference() const { return m_SlotReference; }
}
namespace GameCore::Definition {
inline void Government_SlotCount::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
    } else {
        m_GovernmentSlotType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Government_SlotCount::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Government_SlotCount::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }
}
namespace GameCore::Definition {
inline void Government_SlotCount::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) { m_SlotReference = slotReference; }
}
namespace GameCore::Definition {
inline void Government_SlotCount::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
