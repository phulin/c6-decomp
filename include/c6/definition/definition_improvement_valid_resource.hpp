#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidResource : public IProperties {
public:
    bool m_MustRemoveFeature{};
    const Improvement* m_ImprovementReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2194ca0
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x21d5f50
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }
    // Linux XP2 RVA 0x21d5f60
    [[nodiscard]] bool IsMustRemoveFeature() const { return m_MustRemoveFeature; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResource
    // XP2 declaration 0x223ce80
    Improvement_ValidResource();
    // XP2 declaration 0x227d920
    // XP2 declaration 0x227d950
    virtual ~Improvement_ValidResource();  // virtual slot 0
    // No separate body
    Improvement_ValidResource(const GameCore::Definition::Improvement_ValidResource &);
    // No separate body
    Improvement_ValidResource(GameCore::Definition::Improvement_ValidResource &&);
    // No separate body
    GameCore::Definition::Improvement_ValidResource & operator=(const GameCore::Definition::Improvement_ValidResource &);
    // No separate body
    GameCore::Definition::Improvement_ValidResource & operator=(GameCore::Definition::Improvement_ValidResource &&);
    // XP2 declaration 0x2298320
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223cee0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e05f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200b40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223cef0
    void SetIsMustRemoveFeature(bool mustRemoveFeature);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2200b60
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2298e90
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298ec0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231cb70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x18
    String::Basic m_ResourceType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200b80
    static GameCore::Definition::Improvement_ValidResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200c40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200c50
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e50
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e80
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298eb0
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
