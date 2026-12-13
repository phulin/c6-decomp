#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Unit_BuildingPrereq : public IProperties {
public:
    const Building* m_PrereqBuildingReference{};

    // Linux XP2 RVA 0x2869280
    [[nodiscard]] const Building* GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

    std::int32_t m_NumSupported{};

    // Linux XP2 RVA 0x2869270
    [[nodiscard]] std::int32_t GetNumSupported() const { return m_NumSupported; }

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereq
    // XP2 declaration 0x2276fb0
    Unit_BuildingPrereq();
    // XP2 declaration 0x2281a90
    // XP2 declaration 0x2281ac0
    virtual ~Unit_BuildingPrereq();  // virtual slot 0
    // No separate body
    Unit_BuildingPrereq(const GameCore::Definition::Unit_BuildingPrereq &);
    // No separate body
    Unit_BuildingPrereq(GameCore::Definition::Unit_BuildingPrereq &&);
    // No separate body
    GameCore::Definition::Unit_BuildingPrereq & operator=(const GameCore::Definition::Unit_BuildingPrereq &);
    // No separate body
    GameCore::Definition::Unit_BuildingPrereq & operator=(GameCore::Definition::Unit_BuildingPrereq &&);
    // XP2 declaration 0x2325770
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277010
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230fed0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2277020
    void SetNumSupported(int32 numSupported);
    // No separate body
    const char * GetPrereqBuilding() const;
    // XP2 declaration 0x221e370
    void SetPrereqBuilding(const char * prereqBuilding);
    // No separate body
    const char * GetUnit() const;
    // XP2 declaration 0x221e390
    void SetUnit(const char * unit);
    // XP2 declaration 0x2325790
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // No separate body
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x23257c0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231ecf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_PrereqBuilding;  // offset 0x20
    String::Basic m_Unit;  // offset 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqCollectionBuilder
namespace GameCore::Definition {
class Unit_BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221e3b0
    static GameCore::Definition::Unit_BuildingPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e480
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325760
    static const char * GetPropertySql();
    // XP2 declaration 0x2325780
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder
namespace GameCore::Definition {
class Unit_BuildingPrereqUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257b0
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold
