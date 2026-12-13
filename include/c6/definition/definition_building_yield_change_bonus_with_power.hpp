#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldChangeBonusWithPower : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x289c320
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c310
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c330
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPower
    // XP2 declaration 0x2227e20
    Building_YieldChangeBonusWithPower();
    // XP2 declaration 0x2279770
    // XP2 declaration 0x22797a0
    virtual ~Building_YieldChangeBonusWithPower();  // virtual slot 0
    // No separate body
    Building_YieldChangeBonusWithPower(const GameCore::Definition::Building_YieldChangeBonusWithPower &);
    // No separate body
    Building_YieldChangeBonusWithPower(GameCore::Definition::Building_YieldChangeBonusWithPower &&);
    // No separate body
    GameCore::Definition::Building_YieldChangeBonusWithPower & operator=(const GameCore::Definition::Building_YieldChangeBonusWithPower &);
    // No separate body
    GameCore::Definition::Building_YieldChangeBonusWithPower & operator=(GameCore::Definition::Building_YieldChangeBonusWithPower &&);
    // XP2 declaration 0x2287c50
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2227e80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3420
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee7a0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227e90
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21ee7e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2287c70
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder
namespace GameCore::Definition {
class Building_YieldChangeBonusWithPowerCollectionBuilder {
public:
    // XP2 declaration 0x21ee800
    static GameCore::Definition::Building_YieldChangeBonusWithPower * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee8c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee8d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c60
    static void AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
