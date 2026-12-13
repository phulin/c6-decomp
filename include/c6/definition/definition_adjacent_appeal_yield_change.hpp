#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Adjacent_AppealYieldChange : public IProperties {
public:
    bool m_Unimproved{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6b10
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2bf6b20
    [[nodiscard]] bool IsUnimproved() const { return m_Unimproved; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_MaximumValue{};
    std::int32_t m_MinimumValue{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6b30
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2bf6b50
    [[nodiscard]] std::int32_t GetMaximumValue() const { return m_MaximumValue; }
    // Linux XP2 RVA 0x2bf6b40
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }
    // Linux XP2 RVA 0x2bf6b60
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacent_AppealYieldChange
    // XP2 declaration 0x22205b0
    Adjacent_AppealYieldChange();
    // XP2 declaration 0x22780f0
    // XP2 declaration 0x2278130
    virtual ~Adjacent_AppealYieldChange();  // virtual slot 0
    // No separate body
    Adjacent_AppealYieldChange(const GameCore::Definition::Adjacent_AppealYieldChange &);
    // No separate body
    Adjacent_AppealYieldChange(GameCore::Definition::Adjacent_AppealYieldChange &&);
    // No separate body
    GameCore::Definition::Adjacent_AppealYieldChange & operator=(const GameCore::Definition::Adjacent_AppealYieldChange &);
    // No separate body
    GameCore::Definition::Adjacent_AppealYieldChange & operator=(GameCore::Definition::Adjacent_AppealYieldChange &&);
    // XP2 declaration 0x2282240
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2220640
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a6b10
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21e7d50
    void SetBuildingType(const char * buildingType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21e7d90
    void SetDescription(const char * description);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21e7db0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2220650
    void SetMaximumValue(int32 maximumValue);
    // XP2 declaration 0x2220660
    void SetMinimumValue(int32 minimumValue);
    // XP2 declaration 0x2220670
    void SetIsUnimproved(bool unimproved);
    // XP2 declaration 0x2220680
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21e7dd0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2282260
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231a980
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x28
    String::Basic m_Description;  // offset 0x30
    String::Basic m_DistrictType;  // offset 0x38
    String::Basic m_YieldType;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder
namespace GameCore::Definition {
class Adjacent_AppealYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7df0
    static GameCore::Definition::Adjacent_AppealYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e7f50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e7f60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacent_AppealYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282210
    static const char * GetPropertySql();
    // XP2 declaration 0x2282250
    static void AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * adjacent_AppealYieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
