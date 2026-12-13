#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_BuildingCost : public IProperties {
public:
    const Building* m_ConsumedBuildingReference{};

    // Linux XP2 RVA 0x21d6200
    [[nodiscard]] const Building* GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x285fd90
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const { return m_ProjectTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCost
    // XP2 declaration 0x2242fe0
    Project_BuildingCost();
    // XP2 declaration 0x227eca0
    // XP2 declaration 0x227ecd0
    virtual ~Project_BuildingCost();  // virtual slot 0
    // No separate body
    Project_BuildingCost(const GameCore::Definition::Project_BuildingCost &);
    // No separate body
    Project_BuildingCost(GameCore::Definition::Project_BuildingCost &&);
    // No separate body
    GameCore::Definition::Project_BuildingCost & operator=(const GameCore::Definition::Project_BuildingCost &);
    // No separate body
    GameCore::Definition::Project_BuildingCost & operator=(GameCore::Definition::Project_BuildingCost &&);
    // XP2 declaration 0x229b880
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243040
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1940
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetConsumedBuildingType() const;
    // No separate body
    uint32 GetConsumedBuildingTypeHash() const;
    // XP2 declaration 0x2206840
    void SetConsumedBuildingType(const char * consumedBuildingType);
    // No separate body
    const char * GetProjectType() const;
    // XP2 declaration 0x2206880
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x229b8a0
    void SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference);
    // No separate body
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b8d0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d590
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ConsumedBuildingTypeHash;  // offset 0x18
    String::Basic m_ConsumedBuildingType;  // offset 0x20
    String::Basic m_ProjectType;  // offset 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostCollectionBuilder
namespace GameCore::Definition {
class Project_BuildingCostCollectionBuilder {
public:
    // XP2 declaration 0x22068c0
    static GameCore::Definition::Project_BuildingCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206970
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Project_BuildingCostConsumedBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b850
    static const char * GetPropertySql();
    // XP2 declaration 0x229b890
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder
namespace GameCore::Definition {
class Project_BuildingCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b8c0
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference);
};
}
#endif // XP2 scaffold
