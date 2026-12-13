#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Yield : public IProperties {
public:
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_YieldType{};

    // Linux XP2 RVA 0x2bcd380
    [[nodiscard]] const char* GetIconString() const { return m_IconString.c_str(); }
    // Linux XP2 RVA 0x21e3ab0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20e2bf0
    [[nodiscard]] const char* GetTypeName() const { return m_YieldType.c_str(); }
    // Linux XP2 RVA 0x1fe47c0
    [[nodiscard]] const char* GetYieldType() const { return m_YieldType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};

    // Linux XP2 RVA 0x1fe51e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff73b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_YieldTypeHash; }
    // Linux XP2 RVA 0x24295a0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Yield
    // XP2 declaration 0x2277a70
    Yield();
    // XP2 declaration 0x2281e60
    // XP2 declaration 0x2281ec0
    virtual ~Yield();  // virtual slot 0
    // No separate body
    Yield(const GameCore::Definition::Yield &);
    // No separate body
    Yield(GameCore::Definition::Yield &&);
    // No separate body
    GameCore::Definition::Yield & operator=(const GameCore::Definition::Yield &);
    // No separate body
    GameCore::Definition::Yield & operator=(GameCore::Definition::Yield &&);
    // XP2 declaration 0x2110120
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277b20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x231a190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x206f3a0
    float GetDefaultValue() const;
    // XP2 declaration 0x2277b30
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x221f7d0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x221f7f0
    void SetName(const char * name);
    // No separate body
    float GetOccupiedCityChange() const;
    // XP2 declaration 0x2277b40
    void SetOccupiedCityChange(float occupiedCityChange);
    // XP2 declaration 0x221f810
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Feature_YieldChangeReferenceCollection & GetFeatureChange_Refs() const;
    // XP2 declaration 0x2325830
    void SetFeatureChange_Refs(GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
    // No separate body
    const GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection & GetImprovementChange_Refs() const;
    // XP2 declaration 0x2325860
    void SetImprovementChange_Refs(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
    // No separate body
    const GameCore::Definition::Resource_YieldChangeReferenceCollection & GetResourceChange_Refs() const;
    // XP2 declaration 0x2325890
    void SetResourceChange_Refs(GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
    // No separate body
    const GameCore::Definition::Terrain_YieldChangeReferenceCollection & GetTerrainChange_Refs() const;
    // XP2 declaration 0x2325b70
    void SetTerrainChange_Refs(GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
    // XP2 declaration 0x231f490
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    float m_DefaultValue;  // offset 0x1c
    float m_OccupiedCityChange;  // offset 0x20
    GameCore::Definition::Feature_YieldChangeReferenceCollection m_FeatureChange_Refs;  // offset 0x40
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_ImprovementChange_Refs;  // offset 0x58
    GameCore::Definition::Resource_YieldChangeReferenceCollection m_ResourceChange_Refs;  // offset 0x70
    GameCore::Definition::Terrain_YieldChangeReferenceCollection m_TerrainChange_Refs;  // offset 0x88
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::YieldCollectionBuilder
namespace GameCore::Definition {
class YieldCollectionBuilder {
public:
    // XP2 declaration 0x221f850
    static GameCore::Definition::Yield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f970
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder
namespace GameCore::Definition {
class YieldFeatureChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> > {
public:
    // XP2 declaration 0x2325810
    static const char * GetPropertySql();
    // XP2 declaration 0x2325820
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder
namespace GameCore::Definition {
class YieldImprovementChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2325840
    static const char * GetPropertySql();
    // XP2 declaration 0x2325850
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldResourceChange_RefsPropertyBuilder
namespace GameCore::Definition {
class YieldResourceChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
public:
    // XP2 declaration 0x2325870
    static const char * GetPropertySql();
    // XP2 declaration 0x2325880
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder
namespace GameCore::Definition {
class YieldTerrainChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> > {
public:
    // XP2 declaration 0x23258a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325930
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};
}
#endif // XP2 scaffold
