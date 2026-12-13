#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitRetreat_XP1 : public IProperties {
public:
    std::optional<std::string> m_BuildingType{};
    std::optional<std::string> m_ImprovementType{};

    // Linux XP2 RVA 0x28e1360
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType ? m_BuildingType->c_str() : nullptr; }
    // Linux XP2 RVA 0x28e13c0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType ? m_ImprovementType->c_str() : nullptr; }

    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x28e13b0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x28e1410
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x28e05a0
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitRetreat_XP1
    // XP2 declaration 0x2276ca0
    UnitRetreat_XP1();
    // XP2 declaration 0x22819e0
    // XP2 declaration 0x2281a20
    virtual ~UnitRetreat_XP1();  // virtual slot 0
    // No separate body
    UnitRetreat_XP1(const GameCore::Definition::UnitRetreat_XP1 &);
    // No separate body
    UnitRetreat_XP1(GameCore::Definition::UnitRetreat_XP1 &&);
    // No separate body
    GameCore::Definition::UnitRetreat_XP1 & operator=(const GameCore::Definition::UnitRetreat_XP1 &);
    // No separate body
    GameCore::Definition::UnitRetreat_XP1 & operator=(GameCore::Definition::UnitRetreat_XP1 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276d30
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316a60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x221df90
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x221e010
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetUnitRetreatType() const;
    // No separate body
    uint32 GetUnitRetreatTypeHash() const;
    // XP2 declaration 0x221e090
    void SetUnitRetreatType(const char * unitRetreatType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x221e0d0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231f200
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_UnitRetreatTypeHash;  // offset 0x18
    String::Basic m_UnitRetreatType;  // offset 0x28
    String::Basic m_UnitType;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitRetreat_XP1CollectionBuilder
namespace GameCore::Definition {
class UnitRetreat_XP1CollectionBuilder {
public:
    // XP2 declaration 0x221e110
    static GameCore::Definition::UnitRetreat_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e240
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
