#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldDistrictCopy : public IProperties {
public:
    const Yield* m_NewYieldTypeReference{};
    const Yield* m_OldYieldTypeReference{};

    // Linux XP2 RVA 0x2869a80
    [[nodiscard]] const Yield* GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
    // Linux XP2 RVA 0x2869a70
    [[nodiscard]] const Yield* GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopy
    // XP2 declaration 0x2227fa0
    Building_YieldDistrictCopy();
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    virtual ~Building_YieldDistrictCopy();  // virtual slot 0
    // No separate body
    Building_YieldDistrictCopy(const GameCore::Definition::Building_YieldDistrictCopy &);
    // No separate body
    Building_YieldDistrictCopy(GameCore::Definition::Building_YieldDistrictCopy &&);
    // No separate body
    GameCore::Definition::Building_YieldDistrictCopy & operator=(const GameCore::Definition::Building_YieldDistrictCopy &);
    // No separate body
    GameCore::Definition::Building_YieldDistrictCopy & operator=(GameCore::Definition::Building_YieldDistrictCopy &&);
    // XP2 declaration 0x2286db0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228020
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3720
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee8f0
    void SetBuildingType(const char * buildingType);
    // No separate body
    const char * GetNewYieldType() const;
    // XP2 declaration 0x21ee910
    void SetNewYieldType(const char * newYieldType);
    // No separate body
    const char * GetOldYieldType() const;
    // XP2 declaration 0x21ee930
    void SetOldYieldType(const char * oldYieldType);
    // No separate body
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287cc0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2287cf0
    void SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference);
    // XP2 declaration 0x2287d20
    void SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference);
    // XP2 declaration 0x231b0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x18
    String::Basic m_NewYieldType;  // offset 0x20
    String::Basic m_OldYieldType;  // offset 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Building_YieldDistrictCopyBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2287cb0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder
namespace GameCore::Definition {
class Building_YieldDistrictCopyCollectionBuilder {
public:
    // XP2 declaration 0x21ee950
    static GameCore::Definition::Building_YieldDistrictCopy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eea10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eea20
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder
namespace GameCore::Definition {
class Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287cd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ce0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * newYieldTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder
namespace GameCore::Definition {
class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2287d10
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference);
};
}
#endif // XP2 scaffold
