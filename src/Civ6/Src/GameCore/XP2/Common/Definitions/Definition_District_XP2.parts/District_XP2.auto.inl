#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::District_XP2::GetTypeHash() const {
    return m_DistrictTypeHash;
}
inline void GameCore::Definition::District_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_XP2::SetAttackRange(int32 attackRange) {
    this->m_AttackRange = attackRange;
}
inline void GameCore::Definition::District_XP2::SetIsCanal(bool canal) {
    this->m_Canal = canal;
}
inline void GameCore::Definition::District_XP2::SetIsOnePerRiver(bool onePerRiver) {
    this->m_OnePerRiver = onePerRiver;
}
inline void GameCore::Definition::District_XP2::SetIsPreventsDrought(bool preventsDrought) {
    this->m_PreventsDrought = preventsDrought;
}
inline void GameCore::Definition::District_XP2::SetIsPreventsFloods(bool preventsFloods) {
    this->m_PreventsFloods = preventsFloods;
}
inline void GameCore::Definition::District_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::District_XP2::IsOnePerRiver() const {
    return m_OnePerRiver;
}
inline bool GameCore::Definition::District_XP2::IsPreventsDrought() const {
    return m_PreventsDrought;
}
inline uint32 GameCore::Definition::District_XP2::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}
inline int32 GameCore::Definition::District_XP2::GetAttackRange() const {
    return m_AttackRange;
}
namespace GameCore::Definition {
inline void District_XP2::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void District_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
