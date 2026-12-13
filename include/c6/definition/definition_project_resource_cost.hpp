#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_ResourceCost : public IProperties {
public:
    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x285f6b0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCost
    // XP2 declaration 0x2243590
    Project_ResourceCost();
    // XP2 declaration 0x227edb0
    // XP2 declaration 0x227ede0
    virtual ~Project_ResourceCost();  // virtual slot 0
    // No separate body
    Project_ResourceCost(const GameCore::Definition::Project_ResourceCost &);
    // No separate body
    Project_ResourceCost(GameCore::Definition::Project_ResourceCost &&);
    // No separate body
    GameCore::Definition::Project_ResourceCost & operator=(const GameCore::Definition::Project_ResourceCost &);
    // No separate body
    GameCore::Definition::Project_ResourceCost & operator=(GameCore::Definition::Project_ResourceCost &&);
    // XP2 declaration 0x229b990
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22435f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f2770
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetProjectType() const;
    // XP2 declaration 0x2206dc0
    void SetProjectType(const char * projectType);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2206de0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243600
    void SetStartProductionCost(int32 startProductionCost);
    // XP2 declaration 0x285f690  stock definition
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b9b0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x285f6a0  stock definition
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x229b9e0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231d610
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ProjectType;  // offset 0x20
    String::Basic m_ResourceType;  // offset 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // offset 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostCollectionBuilder
namespace GameCore::Definition {
class Project_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2206e00
    static GameCore::Definition::Project_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206ec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206ed0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder
namespace GameCore::Definition {
class Project_ResourceCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b960
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9a0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Project_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9d0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
