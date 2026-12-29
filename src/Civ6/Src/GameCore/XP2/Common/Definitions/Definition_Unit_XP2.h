#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Unit_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitTypeHash;
    uint32 m_ResourceMaintenanceTypeHash;
    int32 m_ResourceCost;
    int32 m_ResourceMaintenanceAmount;
    int32 m_TourismBomb;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceMaintenanceType;
    bool m_CanCauseDisasters : 1;
    bool m_CanEarnExperience : 1;
    bool m_CanFormMilitaryFormation : 1;
    bool m_CanSacrificeUnits : 1;
    bool m_MajorCivOnly : 1;
    bool m_TourismBombPossible : 1;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x2277420
    Unit_XP2() = default;
    // XP2 declaration 0x2281be0
    // XP2 declaration 0x2281c10
    Unit_XP2(const GameCore::Definition::Unit_XP2 &);
    Unit_XP2(GameCore::Definition::Unit_XP2 &&);
    GameCore::Definition::Unit_XP2 & operator=(const GameCore::Definition::Unit_XP2 &);
    GameCore::Definition::Unit_XP2 & operator=(GameCore::Definition::Unit_XP2 &&);
    // XP2 declaration 0x23257e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2277480
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2311540
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21c15e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ee40
    const char * GetTypeName() const;
    // XP2 declaration 0x26da270
    bool IsCanCauseDisasters() const;
    // XP2 declaration 0x2277490
    void SetIsCanCauseDisasters(bool canCauseDisasters);
    // XP2 declaration 0x2c19260
    bool IsCanEarnExperience() const { return m_CanEarnExperience; }
    // XP2 declaration 0x22774a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x285fab0
    bool IsCanFormMilitaryFormation() const;
    // XP2 declaration 0x22774b0
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation);
    bool IsCanSacrificeUnits() const;
    // XP2 declaration 0x22774c0
    void SetIsCanSacrificeUnits(bool canSacrificeUnits);
    // XP2 declaration 0x2832740
    bool IsMajorCivOnly() const;
    // XP2 declaration 0x22774d0
    void SetIsMajorCivOnly(bool majorCivOnly);
    // XP2 declaration 0x21d6890
    int32 GetResourceCost() const;
    // XP2 declaration 0x22774e0
    void SetResourceCost(int32 resourceCost);
    // XP2 declaration 0x21c11c0
    int32 GetResourceMaintenanceAmount() const;
    // XP2 declaration 0x22774f0
    void SetResourceMaintenanceAmount(int32 resourceMaintenanceAmount);
    // XP2 declaration 0x2bab2a0
    const char * GetResourceMaintenanceType() const;
    // XP2 declaration 0x2bab2d0
    uint32 GetResourceMaintenanceTypeHash() const;
    // XP2 declaration 0x221e960
    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    // XP2 declaration 0x21d64b0
    int32 GetTourismBomb() const;
    // XP2 declaration 0x2277500
    void SetTourismBomb(int32 tourismBomb);
    // XP2 declaration 0x21d64c0
    bool IsTourismBombPossible() const;
    // XP2 declaration 0x2277510
    void SetIsTourismBombPossible(bool tourismBombPossible);
    const char * GetUnitType() const;
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e9e0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x21c11b0
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2325800
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231ee10
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_XP2; }

namespace GameCore::Definition {

class Unit_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221ea20
    static GameCore::Definition::Unit_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ebf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221ec00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

// Linux XP2 RVA 0x26da270
inline bool Unit_XP2::IsCanCauseDisasters() const {
    return m_CanCauseDisasters;
}

// Linux XP2 RVA 0x21c11b0
inline const GameCore::Definition::Resource * Unit_XP2::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x21c11c0
inline int32 Unit_XP2::GetResourceMaintenanceAmount() const {
    return m_ResourceMaintenanceAmount;
}

// Linux XP2 RVA 0x231ee40
inline const char * Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211fa0
void ResolveReferences_Unit_XP2ResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_XP2Collection & unit_XP2, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
