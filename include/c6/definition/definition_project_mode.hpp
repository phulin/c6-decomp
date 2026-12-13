#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Project_MODE : public IProperties {
public:
    std::uint32_t m_ProjectTypeHash{};
    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x285fe30
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }
    // Linux XP2 RVA 0x22f2490
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Project_MODE
    // XP2 declaration 0x2243500
    Project_MODE();
    // XP2 declaration 0x227ed50
    // XP2 declaration 0x227ed90
    virtual ~Project_MODE();  // virtual slot 0
    // No separate body
    Project_MODE(const GameCore::Definition::Project_MODE &);
    // No separate body
    Project_MODE(GameCore::Definition::Project_MODE &&);
    // No separate body
    GameCore::Definition::Project_MODE & operator=(const GameCore::Definition::Project_MODE &);
    // No separate body
    GameCore::Definition::Project_MODE & operator=(GameCore::Definition::Project_MODE &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243580
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1f60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d600
    const char * GetTypeName() const;
    // No separate body
    const char * GetPrereqImprovement() const;
    // No separate body
    uint32 GetPrereqImprovementHash() const;
    // XP2 declaration 0x2206b60
    void SetPrereqImprovement(const char * prereqImprovement);
    // No separate body
    const char * GetProjectType() const;
    // No separate body
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206be0
    void SetProjectType(const char * projectType);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2206c20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231d5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_PrereqImprovementHash;  // offset 0x1c
    String::Basic m_ProjectType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqImprovement;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceType;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Project_MODECollectionBuilder
namespace GameCore::Definition {
class Project_MODECollectionBuilder {
public:
    // XP2 declaration 0x2206ca0
    static GameCore::Definition::Project_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206db0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
