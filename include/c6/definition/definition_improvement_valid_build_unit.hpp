#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidBuildUnit : public IProperties {
public:
    bool m_ConsumesCharge{};
    bool m_ValidRepairOnly{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x21d6910
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x21d5ed0
    [[nodiscard]] bool IsConsumesCharge() const { return m_ConsumesCharge; }
    // Linux XP2 RVA 0x2daa6f0
    [[nodiscard]] bool IsValidRepairOnly() const { return m_ValidRepairOnly; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnit
    // XP2 declaration 0x223c950
    Improvement_ValidBuildUnit();
    // XP2 declaration 0x227d870
    // XP2 declaration 0x227d8a0
    virtual ~Improvement_ValidBuildUnit();  // virtual slot 0
    // No separate body
    Improvement_ValidBuildUnit(const GameCore::Definition::Improvement_ValidBuildUnit &);
    // No separate body
    Improvement_ValidBuildUnit(GameCore::Definition::Improvement_ValidBuildUnit &&);
    // No separate body
    GameCore::Definition::Improvement_ValidBuildUnit & operator=(const GameCore::Definition::Improvement_ValidBuildUnit &);
    // No separate body
    GameCore::Definition::Improvement_ValidBuildUnit & operator=(GameCore::Definition::Improvement_ValidBuildUnit &&);
    // XP2 declaration 0x2297f70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c9b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dfff0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x223c9c0
    void SetIsConsumesCharge(bool consumesCharge);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200780
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x22007a0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x223c9d0
    void SetIsValidRepairOnly(bool validRepairOnly);
    // XP2 declaration 0x2298d80
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231cb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x18
    String::Basic m_UnitType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x22007c0
    static GameCore::Definition::Improvement_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22008a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22008b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d70
    static void AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold
