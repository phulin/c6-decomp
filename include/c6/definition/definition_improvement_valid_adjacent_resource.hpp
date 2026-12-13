#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidAdjacentResource : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e430
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResource
    // XP2 declaration 0x223c470
    Improvement_ValidAdjacentResource();
    // XP2 declaration 0x227d7d0
    // XP2 declaration 0x227d800
    virtual ~Improvement_ValidAdjacentResource();  // virtual slot 0
    // No separate body
    Improvement_ValidAdjacentResource(const GameCore::Definition::Improvement_ValidAdjacentResource &);
    // No separate body
    Improvement_ValidAdjacentResource(GameCore::Definition::Improvement_ValidAdjacentResource &&);
    // No separate body
    GameCore::Definition::Improvement_ValidAdjacentResource & operator=(const GameCore::Definition::Improvement_ValidAdjacentResource &);
    // No separate body
    GameCore::Definition::Improvement_ValidAdjacentResource & operator=(GameCore::Definition::Improvement_ValidAdjacentResource &&);
    // XP2 declaration 0x2297870
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c4d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22df9f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200540
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2200560
    void SetResourceType(const char * resourceType);
    // No separate body
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298c80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // No separate body
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2298cb0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231cb30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ImprovementType;  // offset 0x18
    String::Basic m_ResourceType;  // offset 0x20
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x28
    const GameCore::Definition::Resource * m_ResourceReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200580
    static GameCore::Definition::Improvement_ValidAdjacentResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200630
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c70
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ca0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
