#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x20dd9b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x20dd9c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChange
    // XP2 declaration 0x2227ca0
    Building_YieldChange();
    // XP2 declaration 0x2279720
    // XP2 declaration 0x2279750
    virtual ~Building_YieldChange();  // virtual slot 0
    // No separate body
    Building_YieldChange(const GameCore::Definition::Building_YieldChange &);
    // No separate body
    Building_YieldChange(GameCore::Definition::Building_YieldChange &&);
    // No separate body
    GameCore::Definition::Building_YieldChange & operator=(const GameCore::Definition::Building_YieldChange &);
    // No separate body
    GameCore::Definition::Building_YieldChange & operator=(GameCore::Definition::Building_YieldChange &&);
    // XP2 declaration 0x2286a30
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2227d00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3120
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // No separate body
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee650
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227d10
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21ee690
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2287c10
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b0c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_BuildingTypeHash;  // offset 0x18
    String::Basic m_BuildingType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Building_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ee6b0
    static GameCore::Definition::Building_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee780
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Building_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287bd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c00
    static void AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
