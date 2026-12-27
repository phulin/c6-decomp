#pragma once
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribeForce::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
    } else {
        m_AttackForceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribeForce::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline BarbarianTribeForce::~BarbarianTribeForce() = default;
}
