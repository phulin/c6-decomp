#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Resource_Condition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2b74850
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2b74840
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Condition
    // XP2 declaration 0x226c4b0
    Resource_Condition();
    // XP2 declaration 0x227fd80
    // XP2 declaration 0x227fdb0
    virtual ~Resource_Condition();  // virtual slot 0
    // No separate body
    Resource_Condition(const GameCore::Definition::Resource_Condition &);
    // No separate body
    Resource_Condition(GameCore::Definition::Resource_Condition &&);
    // No separate body
    GameCore::Definition::Resource_Condition & operator=(const GameCore::Definition::Resource_Condition &);
    // No separate body
    GameCore::Definition::Resource_Condition & operator=(GameCore::Definition::Resource_Condition &&);
    // XP2 declaration 0x2320480
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c4f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fd4c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22fd9f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231de00
    const char * GetTypeName() const;
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2215980
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c500
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // No separate body
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x23204a0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231ddd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ResourceType;  // offset 0x20
    const GameCore::Definition::Resource * m_ResourceReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConditionCollectionBuilder
namespace GameCore::Definition {
class Resource_ConditionCollectionBuilder {
public:
    // XP2 declaration 0x22159c0
    static GameCore::Definition::Resource_Condition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215a60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215a70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_ConditionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320470
    static const char * GetPropertySql();
    // XP2 declaration 0x2320490
    static void AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
