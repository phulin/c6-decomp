#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ResourceIndustry : public IProperties {
public:
    std::optional<std::string> m_ResourceEffectTExt{};

    // Linux XP2 RVA 0x2d987a0
    [[nodiscard]] const char* GetResourceEffectTExt() const { return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2300770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceIndustry
    // XP2 declaration 0x226c420
    ResourceIndustry();
    // XP2 declaration 0x227fd20
    // XP2 declaration 0x227fd60
    virtual ~ResourceIndustry();  // virtual slot 0
    // No separate body
    ResourceIndustry(const GameCore::Definition::ResourceIndustry &);
    // No separate body
    ResourceIndustry(GameCore::Definition::ResourceIndustry &&);
    // No separate body
    GameCore::Definition::ResourceIndustry & operator=(const GameCore::Definition::ResourceIndustry &);
    // No separate body
    GameCore::Definition::ResourceIndustry & operator=(GameCore::Definition::ResourceIndustry &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c4a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2300240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e070
    const char * GetTypeName() const;
    // No separate body
    const char * GetResourceEffect() const;
    // XP2 declaration 0x2215760
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x22157c0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // No separate body
    const char * GetResourceType() const;
    // No separate body
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215820
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231e040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ResourceType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceEffect;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceIndustryCollectionBuilder
namespace GameCore::Definition {
class ResourceIndustryCollectionBuilder {
public:
    // XP2 declaration 0x2215860
    static GameCore::Definition::ResourceIndustry * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215970
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
