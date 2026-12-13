#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Resource_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d6860
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d6850
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChange
    // XP2 declaration 0x226cf90
    Resource_YieldChange();
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    virtual ~Resource_YieldChange();  // virtual slot 0
    // No separate body
    Resource_YieldChange(const GameCore::Definition::Resource_YieldChange &);
    // No separate body
    Resource_YieldChange(GameCore::Definition::Resource_YieldChange &&);
    // No separate body
    GameCore::Definition::Resource_YieldChange & operator=(const GameCore::Definition::Resource_YieldChange &);
    // No separate body
    GameCore::Definition::Resource_YieldChange & operator=(GameCore::Definition::Resource_YieldChange &&);
    // XP2 declaration 0x2320190
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cff0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff6f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2216720
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226d000
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2216740
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x23205d0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231dfb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ResourceType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Resource_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2216760
    static GameCore::Definition::Resource_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216830
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23205c0
    static void AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
