#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Unit_XP2::GetTypeHash() const {
    return m_UnitTypeHash;
}
inline int32 GameCore::Definition::Unit_XP2::GetTourismBomb() const {
    return m_TourismBomb;
}
inline bool GameCore::Definition::Unit_XP2::IsTourismBombPossible() const {
    return m_TourismBombPossible;
}
inline int32 GameCore::Definition::Unit_XP2::GetResourceCost() const {
    return m_ResourceCost;
}
inline void GameCore::Definition::Unit_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_XP2::SetIsCanCauseDisasters(bool canCauseDisasters) {
    this->m_CanCauseDisasters = canCauseDisasters;
}
inline void GameCore::Definition::Unit_XP2::SetIsCanEarnExperience(bool canEarnExperience) {
    this->m_CanEarnExperience = canEarnExperience;
}
inline void GameCore::Definition::Unit_XP2::SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation) {
    this->m_CanFormMilitaryFormation = canFormMilitaryFormation;
}
inline void GameCore::Definition::Unit_XP2::SetIsCanSacrificeUnits(bool canSacrificeUnits) {
    this->m_CanSacrificeUnits = canSacrificeUnits;
}
inline void GameCore::Definition::Unit_XP2::SetIsMajorCivOnly(bool majorCivOnly) {
    this->m_MajorCivOnly = majorCivOnly;
}
inline void GameCore::Definition::Unit_XP2::SetResourceCost(int32 resourceCost) {
    this->m_ResourceCost = resourceCost;
}
inline void GameCore::Definition::Unit_XP2::SetResourceMaintenanceAmount(int32 resourceMaintenanceAmount) {
    this->m_ResourceMaintenanceAmount = resourceMaintenanceAmount;
}
inline void GameCore::Definition::Unit_XP2::SetTourismBomb(int32 tourismBomb) {
    this->m_TourismBomb = tourismBomb;
}
inline void GameCore::Definition::Unit_XP2::SetIsTourismBombPossible(bool tourismBombPossible) {
    this->m_TourismBombPossible = tourismBombPossible;
}
inline void GameCore::Definition::Unit_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Unit_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::Unit_XP2::IsMajorCivOnly() const {
    return m_MajorCivOnly;
}
inline bool GameCore::Definition::Unit_XP2::IsCanFormMilitaryFormation() const {
    return m_CanFormMilitaryFormation;
}
inline uint32 GameCore::Definition::Unit_XP2::GetResourceMaintenanceTypeHash() const {
    return m_ResourceMaintenanceTypeHash;
}
namespace GameCore::Definition {
inline void Unit_XP2::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Unit_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Unit_XP2::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline const char * Unit_XP2::GetResourceMaintenanceType() const { return m_ResourceMaintenanceType.IsValid() ? m_ResourceMaintenanceType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
