#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Resource_Harvest : public IProperties {
public:
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x26d1530
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};

    // Linux XP2 RVA 0x21d6800
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2bcd370
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Harvest
    // XP2 declaration 0x226c960
    Resource_Harvest();
    // XP2 declaration 0x227fe40
    // XP2 declaration 0x227fe80
    virtual ~Resource_Harvest();  // virtual slot 0
    // No separate body
    Resource_Harvest(const GameCore::Definition::Resource_Harvest &);
    // No separate body
    Resource_Harvest(GameCore::Definition::Resource_Harvest &&);
    // No separate body
    GameCore::Definition::Resource_Harvest & operator=(const GameCore::Definition::Resource_Harvest &);
    // No separate body
    GameCore::Definition::Resource_Harvest & operator=(GameCore::Definition::Resource_Harvest &&);
    // XP2 declaration 0x231f910
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c9e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fe7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x226c9f0
    void SetAmount(int32 amount);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2215dc0
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2215e20
    void SetResourceType(const char * resourceType);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2215e40
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2320540
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d6810
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2320570
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231dec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ResourceType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_HarvestCollectionBuilder
namespace GameCore::Definition {
class Resource_HarvestCollectionBuilder {
public:
    // XP2 declaration 0x2215e80
    static GameCore::Definition::Resource_Harvest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215f90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_HarvestPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320520
    static const char * GetPropertySql();
    // XP2 declaration 0x2320530
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_HarvestYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320550
    static const char * GetPropertySql();
    // XP2 declaration 0x2320560
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
