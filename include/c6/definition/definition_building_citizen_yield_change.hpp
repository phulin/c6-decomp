#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_CitizenYieldChange : public IProperties {
public:
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf69a0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6990
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChange
    // XP2 declaration 0x2226f30
    Building_CitizenYieldChange();
    // XP2 declaration 0x22794f0
    // XP2 declaration 0x2279520
    virtual ~Building_CitizenYieldChange();  // virtual slot 0
    // No separate body
    Building_CitizenYieldChange(const GameCore::Definition::Building_CitizenYieldChange &);
    // No separate body
    Building_CitizenYieldChange(GameCore::Definition::Building_CitizenYieldChange &&);
    // No separate body
    GameCore::Definition::Building_CitizenYieldChange & operator=(const GameCore::Definition::Building_CitizenYieldChange &);
    // No separate body
    GameCore::Definition::Building_CitizenYieldChange & operator=(GameCore::Definition::Building_CitizenYieldChange &&);
    // XP2 declaration 0x2284700
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2226f90
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b14d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // No separate body
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21edb80
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2226fa0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21edbc0
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x22875c0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b000
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_BuildingTypeHash;  // offset 0x18
    String::Basic m_BuildingType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder
namespace GameCore::Definition {
class Building_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21edc00
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edcc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edcd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Building_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287580
    static const char * GetPropertySql();
    // XP2 declaration 0x22875b0
    static void AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
