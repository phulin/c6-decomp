#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class StartingBoostedTechnology : public IProperties {
public:
    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2b2c580
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnology
    // XP2 declaration 0x226f350
    StartingBoostedTechnology();
    // XP2 declaration 0x2280680
    // XP2 declaration 0x22806b0
    virtual ~StartingBoostedTechnology();  // virtual slot 0
    // No separate body
    StartingBoostedTechnology(const GameCore::Definition::StartingBoostedTechnology &);
    // No separate body
    StartingBoostedTechnology(GameCore::Definition::StartingBoostedTechnology &&);
    // No separate body
    GameCore::Definition::StartingBoostedTechnology & operator=(const GameCore::Definition::StartingBoostedTechnology &);
    // No separate body
    GameCore::Definition::StartingBoostedTechnology & operator=(GameCore::Definition::StartingBoostedTechnology &&);
    // XP2 declaration 0x22921f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f3b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307930
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x2218640
    void SetEra(const char * era);
    // No separate body
    const char * GetTechnology() const;
    // XP2 declaration 0x2218660
    void SetTechnology(const char * technology);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321170
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x23211a0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Era;  // offset 0x18
    String::Basic m_Technology;  // offset 0x20
    const GameCore::Definition::Era * m_EraReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyCollectionBuilder
namespace GameCore::Definition {
class StartingBoostedTechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2218680
    static GameCore::Definition::StartingBoostedTechnology * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218730
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBoostedTechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321150
    static const char * GetPropertySql();
    // XP2 declaration 0x2321160
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBoostedTechnologyTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321180
    static const char * GetPropertySql();
    // XP2 declaration 0x2321190
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference);
};
}
#endif // XP2 scaffold
