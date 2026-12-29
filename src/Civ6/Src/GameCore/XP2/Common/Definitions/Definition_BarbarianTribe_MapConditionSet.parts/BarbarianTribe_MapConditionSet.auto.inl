#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetPriority(int32 priority) {
    this->m_Priority = priority;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const {
    return m_Priority;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char * mapConditionSetType) {
    if (mapConditionSetType) {
        m_MapConditionSetType = mapConditionSetType;
        m_MapConditionSetTypeHash = GameCore::Utilities::MakeHash(mapConditionSetType);
    } else {
        m_MapConditionSetType.Empty();
        m_MapConditionSetTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetTest(const char * test) {
    if (test) {
        m_Test = test;
        m_TestHash = GameCore::Utilities::MakeHash(test);
    } else {
        m_Test.Empty();
        m_TestHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
