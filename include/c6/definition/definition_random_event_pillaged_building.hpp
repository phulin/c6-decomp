#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedBuilding : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a13910
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2a13920
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedBuilding
    // XP2 declaration 0x2245fd0
    RandomEvent_PillagedBuilding();
    // XP2 declaration 0x227f780
    // XP2 declaration 0x227f7b0
    virtual ~RandomEvent_PillagedBuilding();  // virtual slot 0
    // No separate body
    RandomEvent_PillagedBuilding(const GameCore::Definition::RandomEvent_PillagedBuilding &);
    // No separate body
    RandomEvent_PillagedBuilding(GameCore::Definition::RandomEvent_PillagedBuilding &&);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedBuilding & operator=(const GameCore::Definition::RandomEvent_PillagedBuilding &);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedBuilding & operator=(GameCore::Definition::RandomEvent_PillagedBuilding &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2246030
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa240
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x22097c0
    void SetBuildingType(const char * buildingType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231db40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BuildingType;  // offset 0x20
    String::Basic m_RandomEventType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_PillagedBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2209840
    static GameCore::Definition::RandomEvent_PillagedBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22098e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22098f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
