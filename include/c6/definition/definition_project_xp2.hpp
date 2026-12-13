#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_XP2 : public IProperties {
public:
    std::optional<bool> m_FullyPoweredWhileActive{};

    // Linux XP2 RVA 0x28c0310
    [[nodiscard]] std::optional<bool> IsFullyPoweredWhileActive() const { return m_FullyPoweredWhileActive; }

    std::optional<std::int32_t> m_MaxSimultaneousInstances{};
    bool m_UnlocksFromEffect{};
    const Building* m_CreateBuildingReference{};
    const Building* m_RequiredBuildingReference{};

    // Linux XP2 RVA 0x21d61c0
    [[nodiscard]] const Building* GetCreateBuildingReference() const { return m_CreateBuildingReference; }
    // Linux XP2 RVA 0x285fd40
    [[nodiscard]] std::optional<std::int32_t> GetMaxSimultaneousInstances() const { return m_MaxSimultaneousInstances; }
    // Linux XP2 RVA 0x285fda0
    [[nodiscard]] const Building* GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }
    // Linux XP2 RVA 0x1fe2860
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ProjectTypeHash{};
    std::int32_t m_ReligiousPressureModifier{};
    std::int32_t m_RequiredPowerWhileActive{};

    // Linux XP2 RVA 0x28c5370
    [[nodiscard]] std::int32_t GetReligiousPressureModifier() const { return m_ReligiousPressureModifier; }
    // Linux XP2 RVA 0x28c0370
    [[nodiscard]] std::int32_t GetRequiredPowerWhileActive() const { return m_RequiredPowerWhileActive; }
    // Linux XP2 RVA 0x1fe84f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2
    // XP2 declaration 0x2243880
    Project_XP2();
    // XP2 declaration 0x227ee60
    // XP2 declaration 0x227eeb0
    virtual ~Project_XP2();  // virtual slot 0
    // No separate body
    Project_XP2(const GameCore::Definition::Project_XP2 &);
    // No separate body
    Project_XP2(GameCore::Definition::Project_XP2 &&);
    // No separate body
    GameCore::Definition::Project_XP2 & operator=(const GameCore::Definition::Project_XP2 &);
    // No separate body
    GameCore::Definition::Project_XP2 & operator=(GameCore::Definition::Project_XP2 &&);
    // XP2 declaration 0x229ba20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243930
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f32b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d6b0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d6190
    const char * GetCreateBuilding() const;
    // No separate body
    uint32 GetCreateBuildingHash() const;
    // XP2 declaration 0x2207020
    void SetCreateBuilding(const char * createBuilding);
    // XP2 declaration 0x2243940
    void SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive);
    // XP2 declaration 0x2243950
    void SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances);
    // No separate body
    const char * GetProjectType() const;
    // No separate body
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x22070a0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243960
    void SetReligiousPressureModifier(int32 religiousPressureModifier);
    // No separate body
    const char * GetRequiredBuilding() const;
    // No separate body
    uint32 GetRequiredBuildingHash() const;
    // XP2 declaration 0x22070e0
    void SetRequiredBuilding(const char * requiredBuilding);
    // XP2 declaration 0x2243970
    void SetRequiredPowerWhileActive(int32 requiredPowerWhileActive);
    // XP2 declaration 0x2243980
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x21d61d0
    const GameCore::Definition::Project_BuildingCostReferenceCollection & GetBuildingCostCollectionReference() const;
    // XP2 declaration 0x229bcf0
    void SetBuildingCostCollectionReference(GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
    // XP2 declaration 0x229bdb0
    void SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference);
    // XP2 declaration 0x21d60f0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetEmergencyScoreCollectionReference() const;
    // XP2 declaration 0x229bde0
    void SetEmergencyScoreCollectionReference(GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
    // XP2 declaration 0x229be10
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    // XP2 declaration 0x231d680
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CreateBuildingHash;  // offset 0x1c
    uint32 m_RequiredBuildingHash;  // offset 0x20
    String::Basic m_ProjectType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CreateBuilding;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiredBuilding;  // offset 0x50
    GameCore::Definition::Project_BuildingCostReferenceCollection m_BuildingCostCollectionReference;  // offset 0x68
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_EmergencyScoreCollectionReference;  // offset 0x88
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class Project_XP2BuildingCostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> > {
public:
    // XP2 declaration 0x229b9f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bab0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2CollectionBuilder
namespace GameCore::Definition {
class Project_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2207160
    static GameCore::Definition::Project_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22073a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22073b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Project_XP2CreateBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bd90
    static const char * GetPropertySql();
    // XP2 declaration 0x229bda0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x229bdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bdd0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Project_XP2RequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bdf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229be00
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference);
};
}
#endif // XP2 scaffold
