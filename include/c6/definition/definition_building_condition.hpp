#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BuildingCondition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2a5d250
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_BuildingTypeHash{};

    // Linux XP2 RVA 0x2a5d240
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCondition
    // XP2 declaration 0x2226870
    BuildingCondition();
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    virtual ~BuildingCondition();  // virtual slot 0
    // No separate body
    BuildingCondition(const GameCore::Definition::BuildingCondition &);
    // No separate body
    BuildingCondition(GameCore::Definition::BuildingCondition &&);
    // No separate body
    GameCore::Definition::BuildingCondition & operator=(const GameCore::Definition::BuildingCondition &);
    // No separate body
    GameCore::Definition::BuildingCondition & operator=(GameCore::Definition::BuildingCondition &&);
    // XP2 declaration 0x2287440
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22268b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3d40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b4270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b150
    const char * GetTypeName() const;
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ed6f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // No separate body
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287460
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingConditionBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287410
    static const char * GetPropertySql();
    // XP2 declaration 0x2287450
    static void AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingConditionCollectionBuilder
namespace GameCore::Definition {
class BuildingConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ed730
    static GameCore::Definition::BuildingCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed7e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
