#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition
