#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~UnitUpgrade();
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
