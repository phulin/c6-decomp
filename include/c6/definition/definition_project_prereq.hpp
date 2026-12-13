#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ProjectPrereq : public IProperties {
public:
    const Project* m_PrereqProjectReference{};

    // Linux XP2 RVA 0x1fe2920
    [[nodiscard]] const Project* GetPrereqProjectReference() const { return m_PrereqProjectReference; }

    std::int32_t m_MinimumPlayerInstances{};

    // Linux XP2 RVA 0x285fd60
    [[nodiscard]] std::int32_t GetMinimumPlayerInstances() const { return m_MinimumPlayerInstances; }

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereq
    // XP2 declaration 0x2242d60
    ProjectPrereq();
    // XP2 declaration 0x227ec50
    // XP2 declaration 0x227ec80
    virtual ~ProjectPrereq();  // virtual slot 0
    // No separate body
    ProjectPrereq(const GameCore::Definition::ProjectPrereq &);
    // No separate body
    ProjectPrereq(GameCore::Definition::ProjectPrereq &&);
    // No separate body
    GameCore::Definition::ProjectPrereq & operator=(const GameCore::Definition::ProjectPrereq &);
    // No separate body
    GameCore::Definition::ProjectPrereq & operator=(GameCore::Definition::ProjectPrereq &&);
    // XP2 declaration 0x229aca0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2242dc0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f3db0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2242dd0
    void SetMinimumPlayerInstances(int32 minimumPlayerInstances);
    // No separate body
    const char * GetPrereqProjectType() const;
    // XP2 declaration 0x2206700
    void SetPrereqProjectType(const char * prereqProjectType);
    // No separate body
    const char * GetProjectType() const;
    // XP2 declaration 0x2206720
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x229b810
    void SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference);
    // XP2 declaration 0x21d5fe0
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b840
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d6d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_PrereqProjectType;  // offset 0x20
    String::Basic m_ProjectType;  // offset 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqCollectionBuilder
namespace GameCore::Definition {
class ProjectPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2206740
    static GameCore::Definition::ProjectPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206810
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b7d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b800
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b820
    static const char * GetPropertySql();
    // XP2 declaration 0x229b830
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * projectReference);
};
}
#endif // XP2 scaffold
