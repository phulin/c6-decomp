#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::BeliefClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::BeliefClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BeliefClass::SetAdoptionOrder(int32 adoptionOrder) {
    this->m_AdoptionOrder = adoptionOrder;
}
inline void GameCore::Definition::BeliefClass::SetMaxInReligion(int32 maxInReligion) {
    this->m_MaxInReligion = maxInReligion;
}
inline int32 GameCore::Definition::BeliefClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BeliefClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BeliefClass::GetTypeHash() const {
    return m_BeliefClassTypeHash;
}
inline int32 GameCore::Definition::BeliefClass::GetMaxInReligion() const {
    return m_MaxInReligion;
}
namespace GameCore::Definition {
inline void BeliefClass::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BeliefClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BeliefClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
