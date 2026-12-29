#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWork_ValidSubType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}
inline uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatWorkSlotType * GreatWork_ValidSubType::GetSlotReference() const { return m_SlotReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatWorkObjectType * GreatWork_ValidSubType::GetObjectReference() const { return m_ObjectReference; }
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference) { m_ObjectReference = objectReference; }
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference) { m_SlotReference = slotReference; }
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
