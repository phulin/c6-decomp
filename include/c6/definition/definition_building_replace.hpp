#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BuildingReplace : public IProperties {
public:
    const Building* m_BaseBuildingReference{};
    const Building* m_ReplacementBuildingReference{};

    // Linux XP2 RVA 0x26ac200
    [[nodiscard]] const Building* GetBaseBuildingReference() const { return m_BaseBuildingReference; }
    // Linux XP2 RVA 0x26ac1e0
    [[nodiscard]] const Building* GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueBuildingTypeHash{};

    // Linux XP2 RVA 0x2939400
    [[nodiscard]] std::uint32_t GetCivUniqueBuildingTypeHash() const { return m_CivUniqueBuildingTypeHash; }
    // Linux XP2 RVA 0x2a5be20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplace
    // XP2 declaration 0x2226c40
    BuildingReplace();
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    virtual ~BuildingReplace();  // virtual slot 0
    // No separate body
    BuildingReplace(const GameCore::Definition::BuildingReplace &);
    // No separate body
    BuildingReplace(GameCore::Definition::BuildingReplace &&);
    // No separate body
    GameCore::Definition::BuildingReplace & operator=(const GameCore::Definition::BuildingReplace &);
    // No separate body
    GameCore::Definition::BuildingReplace & operator=(GameCore::Definition::BuildingReplace &&);
    // XP2 declaration 0x2285940
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2226ca0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22b4850
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivUniqueBuildingType() const;
    // XP2 declaration 0x21ed920
    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    // No separate body
    const char * GetReplacesBuildingType() const;
    // XP2 declaration 0x21ed960
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x2287540
    void SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference);
    // XP2 declaration 0x2287570
    void SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference);
    // XP2 declaration 0x231b170
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_CivUniqueBuildingType;  // offset 0x20
    String::Basic m_ReplacesBuildingType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingReplaceBaseBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287500
    static const char * GetPropertySql();
    // XP2 declaration 0x2287530
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceCollectionBuilder
namespace GameCore::Definition {
class BuildingReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21ed980
    static GameCore::Definition::BuildingReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eda20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eda30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingReplaceReplacementBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287550
    static const char * GetPropertySql();
    // XP2 declaration 0x2287560
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference);
};
}
#endif // XP2 scaffold
