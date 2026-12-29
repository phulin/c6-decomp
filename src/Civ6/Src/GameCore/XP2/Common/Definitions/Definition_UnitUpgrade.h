#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitUpgrade final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitHash;
    ::String::Basic m_Unit;
    ::String::Basic m_UpgradeUnit;
    const GameCore::Definition::Unit * m_UnitReference;
    const GameCore::Definition::Unit * m_UpgradeUnitReference;
public:
    // XP2 declaration 0x2276d40
    UnitUpgrade() = default;
    // XP2 declaration 0x2281a40
    // XP2 declaration 0x2281a70
    UnitUpgrade(const GameCore::Definition::UnitUpgrade &);
    UnitUpgrade(GameCore::Definition::UnitUpgrade &&);
    GameCore::Definition::UnitUpgrade & operator=(const GameCore::Definition::UnitUpgrade &);
    GameCore::Definition::UnitUpgrade & operator=(GameCore::Definition::UnitUpgrade &&);
    // XP2 declaration 0x2323c80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276da0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316d60
    void SetCollectionIndex(uint32 index);
    const char * GetUnit() const;
    uint32 GetUnitHash() const;
    // XP2 declaration 0x221e250
    void SetUnit(const char * unit);
    const char * GetUpgradeUnit() const;
    // XP2 declaration 0x221e290
    void SetUpgradeUnit(const char * upgradeUnit);
    // XP2 declaration 0x21d5610
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2325720
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x285fa30
    const GameCore::Definition::Unit * GetUpgradeUnitReference() const;
    // XP2 declaration 0x2325750
    void SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference);
    // XP2 declaration 0x231f230
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitUpgrade; }

namespace GameCore::Definition {

class UnitUpgradeCollectionBuilder {
public:
    // XP2 declaration 0x221e2b0
    static GameCore::Definition::UnitUpgrade * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e360
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitUpgrade::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitUpgrade::GetUnitReference() const { return m_UnitReference; }
}

namespace GameCore::Definition {
inline void UnitUpgrade::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void UnitUpgrade::SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference) { m_UpgradeUnitReference = upgradeUnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitUpgrade::GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22120b0
void ResolveReferences_UnitUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & unitUpgrade, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x22120c0
void ResolveReferences_UnitUpgradeUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & unitUpgrade, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
