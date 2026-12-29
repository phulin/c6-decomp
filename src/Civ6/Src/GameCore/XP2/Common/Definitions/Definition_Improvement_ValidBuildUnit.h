#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_ValidBuildUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_UnitType;
    bool m_ConsumesCharge : 1;
    bool m_ValidRepairOnly : 1;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x223c950
    Improvement_ValidBuildUnit() = default;
    // XP2 declaration 0x227d870
    // XP2 declaration 0x227d8a0
    Improvement_ValidBuildUnit(const GameCore::Definition::Improvement_ValidBuildUnit &);
    Improvement_ValidBuildUnit(GameCore::Definition::Improvement_ValidBuildUnit &&);
    GameCore::Definition::Improvement_ValidBuildUnit & operator=(const GameCore::Definition::Improvement_ValidBuildUnit &);
    GameCore::Definition::Improvement_ValidBuildUnit & operator=(GameCore::Definition::Improvement_ValidBuildUnit &&);
    // XP2 declaration 0x2297f70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223c9b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dfff0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d5ed0
    bool IsConsumesCharge() const;
    // XP2 declaration 0x223c9c0
    void SetIsConsumesCharge(bool consumesCharge);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200780
    void SetImprovementType(const char * improvementType);
    const char * GetUnitType() const;
    // XP2 declaration 0x22007a0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2daa6f0
    bool IsValidRepairOnly() const;
    // XP2 declaration 0x223c9d0
    void SetIsValidRepairOnly(bool validRepairOnly);
    // XP2 declaration 0x21d6910
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2298d80
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231cb50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidBuildUnit; }

namespace GameCore::Definition {

class Improvement_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x22007c0
    static GameCore::Definition::Improvement_ValidBuildUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22008a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22008b0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d6910
inline const GameCore::Definition::Unit * Improvement_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline bool GameCore::Definition::Improvement_ValidBuildUnit::IsConsumesCharge() const {
    return m_ConsumesCharge;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) {
    this->m_ConsumesCharge = consumesCharge;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) {
    this->m_ValidRepairOnly = validRepairOnly;
}
inline int32 GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Improvement_ValidBuildUnit::IsValidRepairOnly() const {
    return m_ValidRepairOnly;
}

namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidBuildUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22008c0
void ResolveReferences_Improvement_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidBuildUnitCollection & improvement_ValidBuildUnit, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
