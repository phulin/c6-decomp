#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_YieldConversion : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x285f780
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_PercentOfProductionRate{};

    // Linux XP2 RVA 0x285f790
    [[nodiscard]] std::int32_t GetPercentOfProductionRate() const { return m_PercentOfProductionRate; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversion
    // XP2 declaration 0x2243df0
    Project_YieldConversion();
    // XP2 declaration 0x227ef00
    // XP2 declaration 0x227ef30
    virtual ~Project_YieldConversion();  // virtual slot 0
    // No separate body
    Project_YieldConversion(const GameCore::Definition::Project_YieldConversion &);
    // No separate body
    Project_YieldConversion(GameCore::Definition::Project_YieldConversion &&);
    // No separate body
    GameCore::Definition::Project_YieldConversion & operator=(const GameCore::Definition::Project_YieldConversion &);
    // No separate body
    GameCore::Definition::Project_YieldConversion & operator=(GameCore::Definition::Project_YieldConversion &&);
    // XP2 declaration 0x229b4f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243e50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f3ab0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2243e60
    void SetPercentOfProductionRate(int32 percentOfProductionRate);
    // No separate body
    const char * GetProjectType() const;
    // XP2 declaration 0x2207400
    void SetProjectType(const char * projectType);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2207420
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229be60
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x229be90
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231d6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ProjectType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionCollectionBuilder
namespace GameCore::Definition {
class Project_YieldConversionCollectionBuilder {
public:
    // XP2 declaration 0x2207440
    static GameCore::Definition::Project_YieldConversion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207510
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder
namespace GameCore::Definition {
class Project_YieldConversionProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229be20
    static const char * GetPropertySql();
    // XP2 declaration 0x229be50
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Project_YieldConversionYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229be70
    static const char * GetPropertySql();
    // XP2 declaration 0x229be80
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
