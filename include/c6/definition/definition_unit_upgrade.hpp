#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitUpgrade : public IProperties {
public:
    const Unit* m_UpgradeUnitReference{};

    // Linux XP2 RVA 0x285fa30
    [[nodiscard]] const Unit* GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgrade
    // XP2 declaration 0x2276d40
    UnitUpgrade();
    // XP2 declaration 0x2281a40
    // XP2 declaration 0x2281a70
    virtual ~UnitUpgrade();  // virtual slot 0
    // No separate body
    UnitUpgrade(const GameCore::Definition::UnitUpgrade &);
    // No separate body
    UnitUpgrade(GameCore::Definition::UnitUpgrade &&);
    // No separate body
    GameCore::Definition::UnitUpgrade & operator=(const GameCore::Definition::UnitUpgrade &);
    // No separate body
    GameCore::Definition::UnitUpgrade & operator=(GameCore::Definition::UnitUpgrade &&);
    // XP2 declaration 0x2323c80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276da0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316d60
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetUnit() const;
    // No separate body
    uint32 GetUnitHash() const;
    // XP2 declaration 0x221e250
    void SetUnit(const char * unit);
    // No separate body
    const char * GetUpgradeUnit() const;
    // XP2 declaration 0x221e290
    void SetUpgradeUnit(const char * upgradeUnit);
    // XP2 declaration 0x21d5610
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2325720
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x2325750
    void SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference);
    // XP2 declaration 0x231f230
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_UnitHash;  // offset 0x18
    String::Basic m_Unit;  // offset 0x20
    String::Basic m_UpgradeUnit;  // offset 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeCollectionBuilder
namespace GameCore::Definition {
class UnitUpgradeCollectionBuilder {
public:
    // XP2 declaration 0x221e2b0
    static GameCore::Definition::UnitUpgrade * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e360
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325700
    static const char * GetPropertySql();
    // XP2 declaration 0x2325710
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitUpgradeUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325730
    static const char * GetPropertySql();
    // XP2 declaration 0x2325740
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference);
};
}
#endif // XP2 scaffold
