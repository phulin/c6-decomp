#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldPerEra : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c3a0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c3c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x289c3b0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldPerEra
    // XP2 declaration 0x2228330
    Building_YieldPerEra();
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    virtual ~Building_YieldPerEra();  // virtual slot 0
    // No separate body
    Building_YieldPerEra(const GameCore::Definition::Building_YieldPerEra &);
    // No separate body
    Building_YieldPerEra(GameCore::Definition::Building_YieldPerEra &&);
    // No separate body
    GameCore::Definition::Building_YieldPerEra & operator=(const GameCore::Definition::Building_YieldPerEra &);
    // No separate body
    GameCore::Definition::Building_YieldPerEra & operator=(GameCore::Definition::Building_YieldPerEra &&);
    // XP2 declaration 0x2287130
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228390
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3a20
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21eea60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x22283a0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21eeaa0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x231b110
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldPerEraCollectionBuilder
namespace GameCore::Definition {
class Building_YieldPerEraCollectionBuilder {
public:
    // XP2 declaration 0x21eeae0
    static GameCore::Definition::Building_YieldPerEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eeba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eebb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
