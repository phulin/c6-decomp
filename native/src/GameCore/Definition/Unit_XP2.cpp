#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21c11c0
int32 GameCore::Definition::Unit_XP2::GetResourceMaintenanceAmount() const {
    return m_ResourceMaintenanceAmount;
}

// Linux XP2 RVA 0x21c15e0
uint32 GameCore::Definition::Unit_XP2::GetTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x21d64b0
int32 GameCore::Definition::Unit_XP2::GetTourismBomb() const {
    return m_TourismBomb;
}

// Linux XP2 RVA 0x21d64c0
bool GameCore::Definition::Unit_XP2::IsTourismBombPossible() const {
    return m_TourismBombPossible;
}

// Linux XP2 RVA 0x21d6890
int32 GameCore::Definition::Unit_XP2::GetResourceCost() const {
    return m_ResourceCost;
}

// Linux XP2 RVA 0x2277480
void GameCore::Definition::Unit_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277490
void GameCore::Definition::Unit_XP2::SetIsCanCauseDisasters(bool canCauseDisasters) {
    this->m_CanCauseDisasters = canCauseDisasters;
}

// Linux XP2 RVA 0x22774a0
void GameCore::Definition::Unit_XP2::SetIsCanEarnExperience(bool canEarnExperience) {
    this->m_CanEarnExperience = canEarnExperience;
}

// Linux XP2 RVA 0x22774b0
void GameCore::Definition::Unit_XP2::SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation) {
    this->m_CanFormMilitaryFormation = canFormMilitaryFormation;
}

// Linux XP2 RVA 0x22774c0
void GameCore::Definition::Unit_XP2::SetIsCanSacrificeUnits(bool canSacrificeUnits) {
    this->m_CanSacrificeUnits = canSacrificeUnits;
}

// Linux XP2 RVA 0x22774d0
void GameCore::Definition::Unit_XP2::SetIsMajorCivOnly(bool majorCivOnly) {
    this->m_MajorCivOnly = majorCivOnly;
}

// Linux XP2 RVA 0x22774e0
void GameCore::Definition::Unit_XP2::SetResourceCost(int32 resourceCost) {
    this->m_ResourceCost = resourceCost;
}

// Linux XP2 RVA 0x22774f0
void GameCore::Definition::Unit_XP2::SetResourceMaintenanceAmount(int32 resourceMaintenanceAmount) {
    this->m_ResourceMaintenanceAmount = resourceMaintenanceAmount;
}

// Linux XP2 RVA 0x2277500
void GameCore::Definition::Unit_XP2::SetTourismBomb(int32 tourismBomb) {
    this->m_TourismBomb = tourismBomb;
}

// Linux XP2 RVA 0x2277510
void GameCore::Definition::Unit_XP2::SetIsTourismBombPossible(bool tourismBombPossible) {
    this->m_TourismBombPossible = tourismBombPossible;
}

// Linux XP2 RVA 0x2311540
void GameCore::Definition::Unit_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23257e0
int32 GameCore::Definition::Unit_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x26da270
bool GameCore::Definition::Unit_XP2::IsCanCauseDisasters() const {
    return m_CanCauseDisasters;
}

// Linux XP2 RVA 0x2832740
bool GameCore::Definition::Unit_XP2::IsMajorCivOnly() const {
    return m_MajorCivOnly;
}

// Linux XP2 RVA 0x285fab0
bool GameCore::Definition::Unit_XP2::IsCanFormMilitaryFormation() const {
    return m_CanFormMilitaryFormation;
}

// Linux XP2 RVA 0x2bab2d0
uint32 GameCore::Definition::Unit_XP2::GetResourceMaintenanceTypeHash() const {
    return m_ResourceMaintenanceTypeHash;
}

// Linux XP2 RVA 0x2c19260
bool GameCore::Definition::Unit_XP2::IsCanEarnExperience() const {
    return m_CanEarnExperience;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c11b0
const GameCore::Definition::Resource * Unit_XP2::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char * resourceMaintenanceType) {
    if (resourceMaintenanceType) m_ResourceMaintenanceType = resourceMaintenanceType;
    else m_ResourceMaintenanceType.Clear();
    m_ResourceMaintenanceTypeHash = resourceMaintenanceType ? GameCore::Utilities::MakeHash(resourceMaintenanceType) : 0;
}

// Linux XP2 RVA 0x221e9e0
void Unit_XP2::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ee10
void Unit_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ee40
const char * Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}

// Linux XP2 RVA 0x2325800
void Unit_XP2::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x2bab2a0
const char * Unit_XP2::GetResourceMaintenanceType() const { return m_ResourceMaintenanceType.IsValid() ? m_ResourceMaintenanceType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2277420
Unit_XP2::Unit_XP2() = default;

// Linux XP2 RVA 0x2281be0
// Linux XP2 RVA 0x2281c10
Unit_XP2::~Unit_XP2() = default;

} // namespace GameCore::Definition
